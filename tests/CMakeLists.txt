add_executable(test_model test_model.cpp)
target_link_libraries(test_model PRIVATE energia_model Qt6::Test)
add_test(NAME test_model COMMAND test_model)