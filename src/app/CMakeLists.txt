add_library(energia_app_lib STATIC
    AppController.h
    AppController.cpp
    MainWindow.h
    MainWindow.cpp
)
target_include_directories(energia_app_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(energia_app_lib PUBLIC energia_model Qt6::Core Qt6::Widgets)