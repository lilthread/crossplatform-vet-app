# Dependencies
find_package(SDL3 REQUIRED)
find_package(imgui REQUIRED)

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
        clin_vet_database
        clin_vet_services
        SDL3::SDL3
        imgui::imgui
        clin_vet_ui
)

# Emscripten / Web
if(EMSCRIPTEN)

    set_target_properties(${PROJECT_NAME} PROPERTIES
        SUFFIX ".html"
    )

    target_link_options(${PROJECT_NAME}
        PRIVATE
            "--shell-file=${CMAKE_SOURCE_DIR}/cmake/emscripten/shell.html"
            "--pre-js=${CMAKE_SOURCE_DIR}/cmake/emscripten/idbfs.js"
            "-lidbfs.js"
            "-sALLOW_MEMORY_GROWTH=1"
    )

    install(
        FILES
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.html"
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.js"
            "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.wasm"
        DESTINATION web
    )

# Android
elseif(ANDROID)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_NAME main
    )

    find_library(log-lib log REQUIRED)

    target_link_libraries(${PROJECT_NAME}
        PRIVATE
            ${log-lib}
            c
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
