
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.2
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(Catch2)

add_executable(tests test_smoke.cpp test_gracz.cpp)
target_link_libraries(tests PRIVATE logika Catch2::Catch2WithMain)
add_test(NAME all_tests COMMAND tests)