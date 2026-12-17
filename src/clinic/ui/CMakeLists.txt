# Dependencies
find_package(SDL3 REQUIRED)
find_package(imgui CONFIG REQUIRED)

add_library(clin_vet_ui STATIC)

target_sources(clin_vet_ui
    PRIVATE
        context.hpp

        components/heading.cpp
        components/stat_card.cpp
        components/sidebar.cpp
        components/datet_input.cpp

        pages/dashboard.cpp
        pages/patients.cpp
        pages/owners.cpp
        pages/appointments.cpp
        pages/records.cpp
        pages/settings.cpp

        dialogs/dialogs.cpp

        app.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/src
        FILES
        app.hpp
        components/components.hpp
        pages/pages.hpp
)

target_link_libraries(clin_vet_ui
    PUBLIC
        clin_vet_database
        clin_vet_services
        SDL3::SDL3
        imgui::imgui
)

target_include_directories(clin_vet_ui
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)
