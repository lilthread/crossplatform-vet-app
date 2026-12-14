include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)

    add_executable(clin_vet_tests
      gtestmain.cpp
      database_test.cpp
    )

    target_link_libraries(clin_vet_tests
        PRIVATE
            GTest::gtest_main
            clin_vet_core
    )

    include(GoogleTest)
    gtest_discover_tests(clin_vet_tests)
endif()
