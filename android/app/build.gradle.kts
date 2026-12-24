import java.util.Properties

plugins {
    id("com.android.application")
}

// Detect host OS to select the correct vcpkg host triplet.
val vcpkgHostTriplet = if (System.getProperty("os.name").contains("Windows", ignoreCase = true)) {
    "x64-windows"
} else {
    "x64-linux"
}

val ndkPath = System.getenv("ANDROID_NDK_HOME")
    ?: error("ANDROID_NDK_HOME environment variable is not set")

val ndkToolchain = file(
    "$ndkPath/build/cmake/android.toolchain.cmake"
)

check(ndkToolchain.exists()) {
    "NDK toolchain not found: $ndkToolchain"
}
// Read sdk.dir from local.properties (written by cmake/android/toolchain.cmake with
// forward slashes) so we can pass the NDK path to cmake with forward slashes.
// AGP's NdkHandler uses Java's File.absolutePath which produces backslashes on Windows;
// cmake 4.x strict string parsing then rejects \U, \a, etc. in the generated
// CMakeSystem.cmake.  Passing the same path in forward-slash form last on the command
// line overrides AGP's backslash value (cmake last-write-wins for cache entries).
val ndkVersion = "29.0.14206865"
val ndkDirForCmake: String = run {
    val propsFile = rootDir.resolve("local.properties")
    if (propsFile.exists()) {
        val props = Properties()
        props.load(propsFile.inputStream())
        val sdkDir = props.getProperty("sdk.dir", "")
        if (sdkDir.isNotEmpty()) "$sdkDir/ndk/$ndkVersion" else ""
    } else ""
}

android {
    namespace     = "com.vet.clinic"
    compileSdk    = 36
    // $ANDROID_NDK_HOME/source.properties
    ndkVersion    = "29.0.14206865"

    defaultConfig {
        applicationId = "com.vet.clinic"
        minSdk        = 26
        targetSdk     = 36
        versionCode   = 1
        versionName   = "1.0"

        ndk {
            // Only package the arm64-v8a ABI; add "x86_64" for emulator support
            abiFilters += "arm64-v8a"
            //abiFilters += "x86_64"
        }

        externalNativeBuild {
            cmake {
                // vcpkg is the primary toolchain; it chain-loads the NDK toolchain.
                // AGP still injects ANDROID_ABI / ANDROID_PLATFORM via its own
                // arguments, so those do not need to be repeated here.
                val cmakeArgs = mutableListOf(
                    // vcpkg is the primary toolchain; chain-load the NDK toolchain through it.
                    "-DCMAKE_TOOLCHAIN_FILE=${rootDir.parentFile.absolutePath.replace('\\', '/')}/vcpkg/scripts/buildsystems/vcpkg.cmake",
                    "-DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=${ndkToolchain.absolutePath}",
                    //"-DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=${ndkDirForCmake.ifEmpty { "\$ANDROID_NDK_HOME" }}/build/cmake/android.toolchain.cmake",
                    "-DVCPKG_TARGET_TRIPLET=arm64-android",
                    "-DVCPKG_HOST_TRIPLET=$vcpkgHostTriplet",
                    "-DVCPKG_OVERLAY_TRIPLETS=${rootProject.projectDir.parentFile}/cmake/triplets",
                    // Keep all vcpkg dependencies as static libs; only our app
                    // target is explicitly built as SHARED (see app/hello-triangle/CMakeLists.txt)
                    "-DBUILD_SHARED_LIBS=OFF"
                )
                // On Windows, AGP's NdkHandler produces backslash paths which cmake 4.x
                // writes verbatim into CMakeSystem.cmake.  cmake then fails to re-read
                // the file because \U, \a, etc. are invalid cmake escape sequences.
                // Override with forward-slash paths from local.properties (last -D wins).
                if (ndkDirForCmake.isNotEmpty()) {
                    cmakeArgs += "-DANDROID_NDK=$ndkDirForCmake"
                    cmakeArgs += "-DCMAKE_ANDROID_NDK=$ndkDirForCmake"
                }
                arguments(*cmakeArgs.toTypedArray())
                targets("vet-app")
            }
        }
    }

    buildTypes {
        release {
            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
            signingConfig = signingConfigs.getByName("debug")
        }
    }

    externalNativeBuild {
        cmake {
            // Path is relative to this build.gradle.kts file (android/app/)
            path    = file("../../CMakeLists.txt")
            version = "3.30.9"
        }
    }
}
