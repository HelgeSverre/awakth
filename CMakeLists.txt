cmake_minimum_required(VERSION 3.20)
project(Awakth VERSION 0.1.0 LANGUAGES C CXX)

# The finished plugin bundle is copied here after each build. The build
# directory keeps the intermediate files, the tests and the tools.
set(AWAKTH_OUTPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/output" CACHE PATH
    "Directory that receives the finished VST3 bundle")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AWAKTH_BUILD_PLUGIN "Build the instrument and editor" ON)
# The standalone programs are development tools: the instrument as a program
# for `just ui`, and the capture build for `just screenshots`. They need an
# audio backend on the build machine. A release build turns them off.
option(AWAKTH_BUILD_STANDALONE "Build the standalone program" ON)
option(AWAKTH_CAPTURE "Build the silent editor capture tool (needs AWAKTH_BUILD_STANDALONE)" OFF)
set(AWAKTH_DPF_DIR "" CACHE PATH "Use an existing DPF source tree, unchanged")

include(CTest)
if(BUILD_TESTING)
    # The engine and editor tests need no DPF and no audio device.
    add_executable(awakth-tests tests/instrument_test.cpp)
    target_include_directories(awakth-tests PRIVATE dsp plugin)
    add_test(NAME instrument COMMAND awakth-tests)
endif()
add_executable(awakth-demo EXCLUDE_FROM_ALL tools/demo.cpp)
target_include_directories(awakth-demo PRIVATE dsp)
add_executable(awakth-adsr EXCLUDE_FROM_ALL tools/adsr.cpp)
target_include_directories(awakth-adsr PRIVATE dsp)
if(NOT AWAKTH_BUILD_PLUGIN)
    return()
endif()

find_package(Python3 COMPONENTS Interpreter REQUIRED)

if(AWAKTH_DPF_DIR)
    add_subdirectory("${AWAKTH_DPF_DIR}" "${CMAKE_BINARY_DIR}/_deps/dpf-build")
else()
    include(FetchContent)
    set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
    FetchContent_Declare(dpf
        GIT_REPOSITORY https://github.com/DISTRHO/DPF.git
        GIT_TAG 4238e1c7f0351bbe488d79f0899c540543ac7583
        # Keep LF endings on Windows, so the patches below apply.
        GIT_CONFIG core.autocrlf=false
    )
    FetchContent_MakeAvailable(dpf)
    function(apply_once directory patch)
        set(file "${CMAKE_CURRENT_SOURCE_DIR}/tools/${patch}.patch")
        execute_process(COMMAND git apply --reverse --check "${file}"
            WORKING_DIRECTORY "${directory}" ERROR_QUIET RESULT_VARIABLE needed)
        if(needed)
            execute_process(COMMAND git apply "${file}" WORKING_DIRECTORY "${directory}"
                COMMAND_ERROR_IS_FATAL ANY)
        endif()
    endfunction()
    apply_once("${DPF_ROOT_DIR}" vst3)
    apply_once("${DPF_ROOT_DIR}" tail)
    apply_once("${DPF_ROOT_DIR}" automation)
    if(APPLE)
        # NineOhNine's mixed-DPI fixes and the standalone shutdown fix.
        apply_once("${DPF_ROOT_DIR}/dgl/src/pugl-upstream" pugl)
        apply_once("${DPF_ROOT_DIR}" rtaudio)
    endif()
endif()

dpf__add_dgl_opengl(TRUE FALSE FALSE)
if(APPLE)
    # Keep Objective-C class names unique in hosts with multiple DPF instruments.
    set_source_files_properties("${DPF_ROOT_DIR}/dgl/src/pugl.mm" TARGET_DIRECTORY dgl-opengl
        PROPERTIES COMPILE_DEFINITIONS "DISTRHO_MACOS_NAMESPACE_TIME=Awakth")
endif()

set(generated "${CMAKE_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${generated}")
add_custom_command(OUTPUT "${generated}/Fonts.cpp" "${generated}/Fonts.hpp"
    COMMAND "${Python3_EXECUTABLE}" "${DPF_ROOT_DIR}/utils/res2c.py"
            Fonts "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts" "${generated}"
    DEPENDS assets/fonts/wordmark.ttf assets/fonts/ui-bold.ttf assets/fonts/ui-regular.ttf "${DPF_ROOT_DIR}/utils/res2c.py"
    VERBATIM)
set(formats vst3)
if(AWAKTH_BUILD_STANDALONE)
    list(APPEND formats jack)
endif()
dpf_add_plugin(Awakth TARGETS ${formats}
    FORCE_NATIVE_AUDIO_FALLBACK UI_TYPE opengl
    FILES_DSP plugin/Processor.cpp
    FILES_UI plugin/Editor.cpp "${generated}/Fonts.cpp")
target_include_directories(Awakth PUBLIC plugin dsp "${generated}")
if(APPLE)
    add_custom_command(TARGET Awakth-vst3 POST_BUILD
        COMMAND codesign --force --sign - --timestamp=none "${CMAKE_BINARY_DIR}/bin/Awakth.vst3")
endif()
add_custom_command(TARGET Awakth-vst3 POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "${AWAKTH_OUTPUT_DIR}/Awakth.vst3"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory "${CMAKE_BINARY_DIR}/bin/Awakth.vst3"
            "${AWAKTH_OUTPUT_DIR}/Awakth.vst3"
    VERBATIM)
if(AWAKTH_BUILD_STANDALONE AND AWAKTH_CAPTURE)
    dpf_add_plugin(AwakthCapture TARGETS jack FORCE_NATIVE_AUDIO_FALLBACK UI_TYPE opengl
        FILES_DSP plugin/Processor.cpp FILES_UI plugin/Editor.cpp "${generated}/Fonts.cpp")
    target_include_directories(AwakthCapture PUBLIC plugin dsp "${generated}")
    target_compile_definitions(AwakthCapture PUBLIC AWAKTH_CAPTURE=1)
endif()

if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING AND NOT AWAKTH_DPF_DIR)
    # Exercise the actual VST3 binary through the same interfaces a DAW sees.
    add_executable(awakth-vst3-host tests/vst3_host.cpp)
    target_include_directories(awakth-vst3-host PRIVATE dsp "${DPF_ROOT_DIR}/distrho/src")
    target_link_libraries(awakth-vst3-host PRIVATE ${CMAKE_DL_LIBS})
    add_dependencies(awakth-vst3-host Awakth-vst3)
    add_test(NAME vst3-automation COMMAND awakth-vst3-host "$<TARGET_FILE:Awakth-vst3>")
    add_custom_target(awakth-parameter-map
        COMMAND awakth-vst3-host "$<TARGET_FILE:Awakth-vst3>" "${AWAKTH_OUTPUT_DIR}/parameters.csv"
        DEPENDS awakth-vst3-host VERBATIM)
endif()
