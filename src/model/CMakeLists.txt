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
    HourUtils.h
    Result.h
    IAlertRule.h
    AlertRules.h
    AlertRules.cpp
    ICampusSource.h
    CsvCampusAdapter.h
    CsvCampusAdapter.cpp
    AnalysisResult.h
    IAnalysisStrategy.h
    SequentialStrategy.h
    SequentialStrategy.cpp
)
target_include_directories(energia_model PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(energia_model PUBLIC cxx_std_20)

