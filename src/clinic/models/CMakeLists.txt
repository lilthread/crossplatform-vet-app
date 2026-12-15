add_library(clin_vet_models STATIC)

target_sources(clin_vet_models
    PRIVATE
        entities.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/src
        FILES
            entities.hpp
            types.hpp
)

target_include_directories(clin_vet_models
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)
