cmake_minimum_required(VERSION 3.22)
project(ECLIPSE VERSION 0.1.0 LANGUAGES CXX)

option(ECLIPSE_BUILD_VST3 "Build the VST3 plugin" ON)
option(ECLIPSE_BUILD_AU "Build the Audio Unit plugin (macOS only)" ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.10
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

set(ECLIPSE_FORMATS "")
if(ECLIPSE_BUILD_VST3)
    list(APPEND ECLIPSE_FORMATS VST3)
endif()
if(APPLE AND ECLIPSE_BUILD_AU)
    list(APPEND ECLIPSE_FORMATS AU)
endif()

juce_add_plugin(ECLIPSE
    COMPANY_NAME "ECLIPSE Audio"
    BUNDLE_ID "audio.eclipse.spatial-echo-engine"
    PLUGIN_MANUFACTURER_CODE EcAu
    PLUGIN_CODE Ec01
    FORMATS ${ECLIPSE_FORMATS}
    PRODUCT_NAME "ECLIPSE"
    DESCRIPTION "Experimental spatial echo and reverb engine"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(ECLIPSE)

target_sources(ECLIPSE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/Dsp/SpatialEchoEngine.cpp
    Source/Dsp/SpatialEchoEngine.h
)

target_compile_features(ECLIPSE PRIVATE cxx_std_17)
target_compile_definitions(ECLIPSE PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(ECLIPSE PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
