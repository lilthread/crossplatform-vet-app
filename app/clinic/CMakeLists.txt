# Dependencies
find_package(SDL3 REQUIRED)
find_package(imgui REQUIRED)
find_package(unofficial-sqlite3 REQUIRED)

add_library(clin_vet_core STATIC)

target_sources(clin_vet_core
    PRIVATE
        database/database.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            models/entities.hpp
            database/database.hpp
)

target_link_libraries(clin_vet_core
    PRIVATE
        unofficial::sqlite3::sqlite3
)

target_compile_features(clin_vet_core PUBLIC)
# app

if(ANDROID)
    add_library(${PROJECT_NAME} SHARED)
else()
    add_executable(${PROJECT_NAME})
endif()

target_sources(${PROJECT_NAME}
    PRIVATE
        main.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SDL3::SDL3
        imgui::imgui
        clin_vet_core
)

# Emscripten / Web
if(EMSCRIPTEN)

    set_target_properties(${PROJECT_NAME} PROPERTIES
        SUFFIX ".html"
    )

    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.html
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.js
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.wasm
        DESTINATION web
    )

# Android
elseif(ANDROID)

    find_library(log-lib log)
    find_library(android-lib android)
    find_library(GLESv2-lib GLESv2)
    find_library(EGL-lib EGL)
    find_library(OpenSLES-lib OpenSLES)

    target_link_libraries(${PROJECT_NAME}
        PRIVATE
            ${log-lib}
            ${android-lib}
            ${GLESv2-lib}
            ${EGL-lib}
            ${OpenSLES-lib}
            atomic
    )

    # Export NativeActivity entry point
    target_link_options(${PROJECT_NAME}
        PRIVATE
            -u ANativeActivity_onCreate
    )

endif()

# Desktop installation
if(NOT EMSCRIPTEN)
    install(TARGETS ${PROJECT_NAME}
        BUNDLE DESTINATION .
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )
endif()
