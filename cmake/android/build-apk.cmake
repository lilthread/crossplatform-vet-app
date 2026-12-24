# Android APK build targets
#
# Usage:
#   cmake --build <build-dir> --target apk
#   cmake --build <build-dir> --target apk-debug
#   cmake --build <build-dir> --target apk-release

option(VET_BUILD_APK_TARGETS "Enable Android APK build targets" ON)

if(NOT VET_BUILD_APK_TARGETS)
    return()
endif()

if(NOT ANDROID)
    message(WARNING "build-apk.cmake: Android is not enabled, skipping")
    return()
endif()

get_filename_component(
    PROJECT_ROOT
    "${CMAKE_CURRENT_LIST_DIR}/../.."
    ABSOLUTE
)

set(ANDROID_PROJECT_DIR "${PROJECT_ROOT}/android")
set(GRADLE_WRAPPER "${ANDROID_PROJECT_DIR}/gradlew")

if(NOT EXISTS "${GRADLE_WRAPPER}")
    message(FATAL_ERROR "Gradle wrapper not found: ${GRADLE_WRAPPER}")
endif()

# Project-local output directory (no sudo required).
set(
    VET_ANDROID_APK_OUTPUT_DIR
    "${PROJECT_ROOT}/artifacts/android"
    CACHE PATH "Android APK output directory"
)

file(MAKE_DIRECTORY "${VET_ANDROID_APK_OUTPUT_DIR}")

# Debug APK.
add_custom_target(apk-debug
    COMMAND "${GRADLE_WRAPPER}"
        -p "${ANDROID_PROJECT_DIR}"
        assembleDebug

    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${ANDROID_PROJECT_DIR}/app/build/outputs/apk/debug/app-debug.apk"
        "${VET_ANDROID_APK_OUTPUT_DIR}/app-debug.apk"

    WORKING_DIRECTORY "${ANDROID_PROJECT_DIR}"
    USES_TERMINAL
    COMMENT "Building Android debug APK"
)

# Release APK.
add_custom_target(apk-release
    COMMAND "${GRADLE_WRAPPER}"
        -p "${ANDROID_PROJECT_DIR}"
        assembleRelease

    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${ANDROID_PROJECT_DIR}/app/build/outputs/apk/release/app-release.apk"
        "${VET_ANDROID_APK_OUTPUT_DIR}/app-release.apk"

    WORKING_DIRECTORY "${ANDROID_PROJECT_DIR}"
    USES_TERMINAL
    COMMENT "Building Android release APK"
)

# Combined APK target.
add_custom_target(apk
    DEPENDS apk-debug apk-release
    COMMENT "Building Android APKs"
)
