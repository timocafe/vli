
add_definitions (-DVLI_POLYNOMIAL_PRINT_ZEROS)

foreach(test_vli
#        vli_monomial_tests
        polynomial_tests
       )
           add_executable(${test_vli} ${test_vli}.cpp)
           if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
               target_compile_options(${test_vli} PRIVATE -Wno-deprecated-literal-operator)
           endif()
           target_link_libraries(${test_vli} GTest::gtest_main ${GMP_LIBRARY_CXX} vli)
           add_test(${test_vli} ${test_vli}) 
endforeach(test_vli)

file(COPY polynomial_tests_reference.txt DESTINATION .)
