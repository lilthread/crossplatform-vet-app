add_library(clin_vet_services STATIC)

target_sources(clin_vet_services
    PRIVATE
        clinic_service.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/src
        FILES
            clinic_service.hpp
)

target_link_libraries(clin_vet_services
    PUBLIC
        clin_vet_database
)

target_include_directories(clin_vet_services
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)
