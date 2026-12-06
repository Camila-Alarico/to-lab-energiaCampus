add_library(energia_model STATIC
    HourUtils.h
    Reading.h
    Rule.h
    Alert.h
    Building.h
    Building.cpp
    EnergyCampus.h
    EnergyCampus.cpp
    ConsumptionAnalyzer.h
    ConsumptionAnalyzer.cpp
    AlertEngine.h
    AlertEngine.cpp
    Evaluation.h
    Evaluation.cpp
    Benchmark.h
    Benchmark.cpp
    SampleData.h
    SampleData.cpp
)
target_include_directories(energia_model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(energia_model PUBLIC cxx_std_20)

# Temporal
add_executable(model_smoke smoke.cpp)
target_link_libraries(model_smoke PRIVATE energia_model)