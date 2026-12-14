#TODO:
FROM ubuntu:25.10

ENV DEBIAN_FRONTEND=noninteractive

ARG USERNAME=ubuntu
ARG EMSDK_VERSION=latest
ARG NDK_VERSION=r29
ARG GRADLE_VERSION=9.4.1

# Base dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    curl \
    git \
    make \
    ninja-build \
    pkg-config \
    python3 \
    python3-pip \
    zip \
    unzip \
    xz-utils \
    tar \
    sudo \
    usbutils \
    && rm -rf /var/lib/apt/lists/*


# Passwordless sudo for the dev user
RUN echo "${USERNAME} ALL=(root) NOPASSWD:ALL" > /etc/sudoers.d/${USERNAME} \
    && chmod 0440 /etc/sudoers.d/${USERNAME}


# CMake 3.30.9
RUN curl -fsSL \
    https://github.com/Kitware/CMake/releases/download/v3.30.9/cmake-3.30.9-linux-x86_64.tar.gz \
    | tar -xz --strip-components=1 -C /usr/local


# GCC
RUN apt-get update && apt-get install -y --no-install-recommends \
    gcc \
    g++ \
    && rm -rf /var/lib/apt/lists/*


# Clang 22
RUN curl -fsSL https://apt.llvm.org/llvm-snapshot.gpg.key \
    -o /usr/share/keyrings/llvm-apt-key.asc \
    && . /etc/os-release \
    && echo "deb [signed-by=/usr/share/keyrings/llvm-apt-key.asc] http://apt.llvm.org/${UBUNTU_CODENAME}/ llvm-toolchain-${UBUNTU_CODENAME}-22 main" \
    > /etc/apt/sources.list.d/llvm-22.list \
    && apt-get update \
    && apt-get install -y --no-install-recommends \
        clang-22 \
        clang-format-22 \
        clang-tidy-22 \
        clangd-22 \
        lld-22 \
    && rm -rf /var/lib/apt/lists/*


RUN update-alternatives --install /usr/bin/clang clang /usr/bin/clang-22 100 \
    && update-alternatives --install /usr/bin/clang++ clang++ /usr/bin/clang++-22 100 \
    && update-alternatives --install /usr/bin/clang-format clang-format /usr/bin/clang-format-22 100 \
    && update-alternatives --install /usr/bin/clang-tidy clang-tidy /usr/bin/clang-tidy-22 100 \
    && update-alternatives --install /usr/bin/clangd clangd /usr/bin/clangd-22 100


# Emscripten
ENV EMSDK=/opt/emsdk
ENV EMSCRIPTEN_ROOT=/opt/emsdk/upstream/emscripten

RUN git clone https://github.com/emscripten-core/emsdk.git ${EMSDK} \
    && ${EMSDK}/emsdk install ${EMSDK_VERSION} \
    && ${EMSDK}/emsdk activate ${EMSDK_VERSION}


# Android / Java
RUN apt-get update && apt-get install -y --no-install-recommends \
    openjdk-17-jdk \
    libpulse0 \
    libgl1 \
    libnss3 \
    libxcomposite1 \
    libxcursor1 \
    libxi6 \
    libxtst6 \
    && rm -rf /var/lib/apt/lists/*

ENV JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64
ENV ANDROID_HOME=/opt/android/sdk
ENV ANDROID_SDK_ROOT=/opt/android/sdk

# Android command-line tools
RUN mkdir -p ${ANDROID_HOME}/cmdline-tools \
    && curl -fsSLo /tmp/commandlinetools.zip \
        https://dl.google.com/android/repository/commandlinetools-linux-14742923_latest.zip \
    && unzip -q /tmp/commandlinetools.zip -d /tmp/android-tools \
    && mv /tmp/android-tools/cmdline-tools ${ANDROID_HOME}/cmdline-tools/latest \
    && rm -rf /tmp/android-tools /tmp/commandlinetools.zip

ENV PATH=${ANDROID_HOME}/cmdline-tools/latest/bin:${ANDROID_HOME}/platform-tools:${PATH}

# Android SDK packages
RUN yes | sdkmanager --licenses \
    && sdkmanager \
        "platforms;android-36" \
        "build-tools;36.0.0" \
        "platform-tools"

# Android NDK
RUN mkdir -p /opt/android/ndk \
    && curl -fsSLo /tmp/ndk.zip \
        https://dl.google.com/android/repository/android-ndk-${NDK_VERSION}-linux.zip \
    && unzip -q /tmp/ndk.zip -d /opt/android/ndk \
    && rm /tmp/ndk.zip

ENV ANDROID_NDK_HOME=/opt/android/ndk/android-ndk-${NDK_VERSION}


# Gradle
RUN curl -fsSLo /tmp/gradle.zip \
    https://services.gradle.org/distributions/gradle-${GRADLE_VERSION}-bin.zip \
    && unzip -q /tmp/gradle.zip -d /opt \
    && ln -s /opt/gradle-${GRADLE_VERSION}/bin/gradle /usr/local/bin/gradle \
    && rm /tmp/gradle.zip


# Permissions
RUN mkdir -p \
    /home/${USERNAME}/.cache/vcpkg \
    /home/${USERNAME}/.android \
    && chown -R ${USERNAME}:${USERNAME} \
        /home/${USERNAME} \
        ${EMSDK} \
        /opt/android

# Android debug keystore
RUN keytool -genkeypair -v \
    -keystore /tmp/debug.keystore \
    -storepass android \
    -alias androiddebugkey \
    -keypass android \
    -keyalg RSA \
    -keysize 2048 \
    -validity 10000 \
    -dname "CN=Android Debug, O=Android, C=US" \
    && mkdir -p /home/${USERNAME}/.android \
    && mv /tmp/debug.keystore /home/${USERNAME}/.android/ \
    && chown -R ${USERNAME}:${USERNAME} /home/${USERNAME}/.android


# Environment
ENV PATH=${EMSDK}:${EMSCRIPTEN_ROOT}:${ANDROID_HOME}/emulator:${ANDROID_NDK_HOME}:${PATH}

ENV VCPKG_DISABLE_METRICS=1

USER ${USERNAME}

ENV EM_CACHE=/home/ubuntu/.cache/emscripten

RUN mkdir -p /home/ubuntu/.cache/emscripten \
    && chown -R ubuntu:ubuntu /home/ubuntu/.cache

RUN apt-get install -y autoconf autoconf-archive automake libtool ninja-build

WORKDIR /workspaces
