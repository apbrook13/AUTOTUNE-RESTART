cmake_minimum_required(VERSION 3.22)

project(HEFNERTUNE VERSION 0.1.0)

include(FetchContent)
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "" FORCE)
set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(HEFNERTUNE
    COMPANY_NAME "HEFNER Audio"
    BUNDLE_ID "audio.hefner.hefnertune"
    PLUGIN_MANUFACTURER_CODE Hfna
    PLUGIN_CODE HfTn
    FORMATS AU VST3
    PRODUCT_NAME "HEFNERTUNE"
    DESCRIPTION "HEFNER Audio vocal pitch tool"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(HEFNERTUNE)

target_sources(HEFNERTUNE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_features(HEFNERTUNE PRIVATE cxx_std_17)

target_compile_definitions(HEFNERTUNE PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(HEFNERTUNE PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
