cmake_minimum_required(VERSION 3.22)
project(ChogemardPremiumEqualizer VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

if(APPLE)
    set(PLUGIN_FORMATS VST3 AU Standalone)
else()
    set(PLUGIN_FORMATS VST3 Standalone)
endif()

juce_add_plugin(ChogemardPremiumEqualizer
    COMPANY_NAME "CHOGEMARD"
    PLUGIN_MANUFACTURER_CODE Chgm
    PLUGIN_CODE Chg1
    FORMATS ${PLUGIN_FORMATS}
    PRODUCT_NAME "CHOGEMARD Premium Equalizer"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx EQ
    AU_MAIN_TYPE kAudioUnitType_Effect
    PLUGIN_NAME "CHOGEMARD Premium Equalizer")

juce_generate_juce_header(ChogemardPremiumEqualizer)

target_sources(ChogemardPremiumEqualizer PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(ChogemardPremiumEqualizer PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(ChogemardPremiumEqualizer PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_basics
    juce::juce_audio_processors
    juce::juce_audio_plugin_client)
