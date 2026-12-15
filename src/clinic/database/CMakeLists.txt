add_library(clin_vet_database STATIC)

target_sources(clin_vet_database
    PRIVATE
        database.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${PROJECT_SOURCE_DIR}/src
        FILES
            database.hpp
            queries.hpp
)

find_package(unofficial-sqlite3 REQUIRED)

target_link_libraries(clin_vet_database
    PUBLIC
        unofficial::sqlite3::sqlite3
        clin_vet_models
)

target_include_directories(clin_vet_database
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)
