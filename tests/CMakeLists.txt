include(FetchContent)
FetchContent_Declare(
    unity
    GIT_REPOSITORY https://github.com/throwtheswitch/unity
    GIT_TAG v2.7.0
)
FetchContent_MakeAvailable(unity)

add_custom_target(all_tests)

include(CMakeParseArguments)
function(add_unity_test)
    set(oneValueArgs NAME TEST_SOURCE)
    set(multiValueArgs SOURCES)

    cmake_parse_arguments(ARG "" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    set(FULL_SOURCES "")
    if(ARG_SOURCES)
        set(FULL_SOURCES ${ARG_SOURCES})
        list(TRANSFORM FULL_SOURCES PREPEND "${PROJECT_SOURCE_DIR}/src/")
    endif()

    add_executable(${ARG_NAME}
        "${PROJECT_SOURCE_DIR}/tests/${ARG_TEST_SOURCE}"
        ${FULL_SOURCES}
    )

    target_link_libraries(${ARG_NAME} PRIVATE unity)
    target_include_directories(${ARG_NAME} PRIVATE
        "${PROJECT_SOURCE_DIR}/include"
    )

    add_test(NAME ${ARG_NAME} COMMAND ${ARG_NAME})

    add_dependencies(all_tests ${name})
endfunction()

add_unity_test(NAME test_vector TEST_SOURCE math/test_vector.c SOURCES math/vector.c)
