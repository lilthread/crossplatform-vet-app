# Extend the official vcpkg Android triplet.
include("${CMAKE_CURRENT_LIST_DIR}/../../vcpkg/triplets/arm64-android.cmake")

# SDL3 should use its portable iconv implementation on Android.
list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS
    "-DSDL_SYSTEM_ICONV=OFF"
)

# Include this file in the package ABI hash.
list(APPEND VCPKG_HASH_ADDITIONAL_FILES
    "${CMAKE_CURRENT_LIST_FILE}"
)
