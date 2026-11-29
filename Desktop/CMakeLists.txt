cmake_minimum_required(VERSION 3.22)
project(Top10BoardsDesktop VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Release)

# JUCE 8 is fetched at configure time. Point it at the already-fetched copy
# (shared with the ssl4000-mixing-board desktop build) so nothing is
# downloaded again.
set(FETCHCONTENT_SOURCE_DIR_JUCE /home/hatch/workspace/mpc-ssl4000/linux-desktop-build/_deps/juce-src)
include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6)
FetchContent_MakeAvailable(JUCE)

# AU is macOS-only; on Linux build VST3 + Standalone.
if(APPLE)
    set(BOARDS_FORMATS VST3 AU Standalone)
else()
    set(BOARDS_FORMATS VST3 Standalone)
endif()

# JUCE modules are compiled once into this static library instead of once
# per plugin target.
add_library(BoardsJuce STATIC)
target_link_libraries(BoardsJuce PUBLIC
    juce::juce_audio_utils juce::juce_audio_processors juce::juce_dsp)
target_compile_definitions(BoardsJuce PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)

# Shared DSP headers (repo DSP/). The per-plugin DSP headers
# (B50Preamp.h, ColorComp.h) are synced into Desktop/Source/ by
# tools/generate_desktop.py — do NOT add the MPC src/ dirs here: they also
# hold copies of the shared DSP headers, and including both copies
# redefines every symbol (#pragma once is per-path).
set(BOARDS_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/../DSP)

function(add_board_plugin NAME CODE)
    juce_add_plugin(${NAME}
        COMPANY_NAME "Fleet Warzone"
        BUNDLE_ID "com.fleetwarzone.${NAME}"
        PLUGIN_MANUFACTURER_CODE Fwz1
        PLUGIN_CODE ${CODE}
        FORMATS ${BOARDS_FORMATS}
        PRODUCT_NAME "${NAME}"
        IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE)
    target_sources(${NAME} PRIVATE
        Source/BoardsCommon.cpp Source/BoardsEditor.cpp
        Source/Plugin_${NAME}.cpp)
    target_include_directories(${NAME} PRIVATE ${BOARDS_INCLUDE_DIRS})
    target_link_libraries(${NAME} PRIVATE BoardsJuce)
endfunction()

# Plugin codes are the MPC uids — same identity as the MPC builds.
add_board_plugin(Api1608Punch       FwA1)
add_board_plugin(EaSkiB50Pre        FwB5)
add_board_plugin(Harrison32CGlue    Fw32)
add_board_plugin(Helios69Aggressive FwH9)
add_board_plugin(MasterSuite        FwM1)
add_board_plugin(Neve8078Warm       Fw87)
add_board_plugin(Neve88RClean       Fw8R)
add_board_plugin(Rnd5088Punch       Fw50)
add_board_plugin(Ssl4000GMaster     FwG4)
add_board_plugin(Ssl9000JOpen       FwJ9)
add_board_plugin(Tg12345Vintage     FwTG)
add_board_plugin(TridentASilky      FwTA)
