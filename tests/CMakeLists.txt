add_executable(test_model test_model.cpp)
target_link_libraries(test_model PRIVATE energia_model Qt6::Test)
add_test(NAME test_model COMMAND test_model)

add_executable(test_ui test_ui.cpp)
target_link_libraries(test_ui PRIVATE energia_app_lib Qt6::Test Qt6::Widgets)
add_test(NAME test_ui COMMAND test_ui)
set_tests_properties(test_ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(test_result test_result.cpp)
target_link_libraries(test_result PRIVATE energia_model Qt6::Test)
add_test(NAME test_result COMMAND test_result)

add_executable(test_lab11_model test_lab11_model.cpp)
target_link_libraries(test_lab11_model PRIVATE energia_model Qt6::Test)
add_test(NAME test_lab11_model COMMAND test_lab11_model)

add_executable(test_lab11_app test_lab11_app.cpp)
target_link_libraries(test_lab11_app PRIVATE energia_app_lib Qt6::Test)
add_test(NAME test_lab11_app COMMAND test_lab11_app)

add_executable(test_lab11_quality test_lab11_quality.cpp)
target_link_libraries(test_lab11_quality PRIVATE energia_model Qt6::Test)
add_test(NAME test_lab11_quality COMMAND test_lab11_quality)