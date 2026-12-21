FROM ubuntu:25.10

ENV DEBIAN_FRONTEND=noninteractive

ARG USERNAME=ubuntu
ARG EMSDK_VERSION=latest
ARG NDK_VERSION=r29
ARG GRADLE_VERSION=9.4.1

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates curl git usbutils zip unzip xz-utils tar \
    build-essential gcc g++ make ninja-build pkg-config \
    bison autoconf autoconf-archive automake libtool \
    python3 python3-pip python3-venv \
    gnome-desktop-testing \
    libasound2-dev libpulse-dev libaudio-dev libjack-dev libsndio-dev \
    libfribidi-dev libthai-dev libdbus-1-dev libibus-1.0-dev \
    libudev-dev libusb-1.0-0-dev \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev \
    libxi-dev libxss-dev libxtst-dev libxkbcommon-dev \
    libwayland-dev libwayland-bin libwayland-cursor0 libwayland-egl1 \
    libwayland-client0 libwayland-server0 wayland-protocols \
    libdrm-dev libgbm-dev libgl1-mesa-dev libgles2-mesa-dev libegl1-mesa-dev \
    libgl1-mesa-dri libglx-mesa0 libegl1 mesa-vulkan-drivers mesa-utils \
    openjdk-17-jdk libpulse0 libgl1 libnss3 libxcomposite1 libxcursor1 libxi6 libxtst6 \
    && rm -rf /var/lib/apt/lists/*

# CMake 3.30.9
RUN curl -fsSL \
    https://github.com/Kitware/CMake/releases/download/v3.30.9/cmake-3.30.9-linux-x86_64.tar.gz \
    | tar -xz --strip-components=1 -C /usr/local

RUN curl -fsSL https://apt.llvm.org/llvm-snapshot.gpg.key \
        -o /usr/share/keyrings/llvm-apt-key.asc \
    && . /etc/os-release \
    && echo "deb [signed-by=/usr/share/keyrings/llvm-apt-key.asc] http://apt.llvm.org/${UBUNTU_CODENAME}/ llvm-toolchain-${UBUNTU_CODENAME}-22 main" \
        > /etc/apt/sources.list.d/llvm-22.list \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        clang-22 clang-format-22 clang-tidy-22 clangd-22 lld-22 \
    && for t in clang clang++ clang-format clang-tidy clangd; do \
        update-alternatives --install /usr/bin/$t $t /usr/bin/$t-22 100; \
    done \
    && rm -rf /var/lib/apt/lists/*

ENV EMSDK=/opt/emsdk
ENV EMSCRIPTEN_ROOT=/opt/emsdk/upstream/emscripten

RUN git clone --depth 1 https://github.com/emscripten-core/emsdk.git ${EMSDK} \
    && ${EMSDK}/emsdk install ${EMSDK_VERSION} \
    && ${EMSDK}/emsdk activate ${EMSDK_VERSION} \
    && rm -rf ${EMSDK}/downloads/* \
    && chown -R ${USERNAME}:${USERNAME} ${EMSDK}

# Android SDK + NDK
ENV JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64
ENV ANDROID_HOME=/opt/android/sdk
ENV ANDROID_SDK_ROOT=/opt/android/sdk
ENV ANDROID_NDK_HOME=/opt/android/ndk/android-ndk-${NDK_VERSION}
ENV PATH=${ANDROID_HOME}/cmdline-tools/latest/bin:${ANDROID_HOME}/platform-tools:${PATH}

RUN mkdir -p ${ANDROID_HOME}/cmdline-tools /opt/android/ndk \
    && curl -fsSLo /tmp/commandlinetools.zip \
        https://dl.google.com/android/repository/commandlinetools-linux-14742923_latest.zip \
    && unzip -q /tmp/commandlinetools.zip -d /tmp/android-tools \
    && mv /tmp/android-tools/cmdline-tools ${ANDROID_HOME}/cmdline-tools/latest \
    && yes | sdkmanager --licenses \
    && sdkmanager "platforms;android-36" "build-tools;36.0.0" "platform-tools" \
    && curl -fsSLo /tmp/ndk.zip \
        https://dl.google.com/android/repository/android-ndk-${NDK_VERSION}-linux.zip \
    && unzip -q /tmp/ndk.zip -d /opt/android/ndk \
    && rm -rf /tmp/android-tools /tmp/commandlinetools.zip /tmp/ndk.zip /root/.android \
    && chown -R ${USERNAME}:${USERNAME} /opt/android

RUN curl -fsSLo /tmp/gradle.zip \
        https://services.gradle.org/distributions/gradle-${GRADLE_VERSION}-bin.zip \
    && unzip -q /tmp/gradle.zip -d /opt \
    && ln -s /opt/gradle-${GRADLE_VERSION}/bin/gradle /usr/local/bin/gradle \
    && rm /tmp/gradle.zip


RUN mkdir -p /home/${USERNAME}/.cache/vcpkg /home/${USERNAME}/.cache/emscripten /home/${USERNAME}/.android \
    && keytool -genkeypair -v \
        -keystore /home/${USERNAME}/.android/debug.keystore \
        -storepass android \
        -alias androiddebugkey \
        -keypass android \
        -keyalg RSA \
        -keysize 2048 \
        -validity 10000 \
        -dname "CN=Android Debug, O=Android, C=US" \
    && chown -R ${USERNAME}:${USERNAME} /home/${USERNAME}

# Environment
ENV PATH=${EMSDK}:${EMSCRIPTEN_ROOT}:${ANDROID_HOME}/emulator:${ANDROID_NDK_HOME}:${PATH}
ENV VCPKG_DISABLE_METRICS=1
ENV EM_CACHE=/home/ubuntu/.cache/emscripten

USER ${USERNAME}

WORKDIR /workspaces
