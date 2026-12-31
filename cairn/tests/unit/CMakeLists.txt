add_executable(unit_tests
    Events.cpp
    Exceptions.cpp
    Maths.cpp
)

target_link_libraries(unit_tests PRIVATE
    cairn
    engine_warnings
    Catch2::Catch2WithMain
)

catch_discover_tests(unit_tests TEST_PREFIX "unit." PROPERTIES LABELS "unit_tests")
