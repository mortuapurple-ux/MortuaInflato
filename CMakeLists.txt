cmake_minimum_required(VERSION 3.22)
project(MortuaInflator VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(juce)

juce_add_plugin(MortuaInflator
    COMPANY_NAME "Mortua Audio"
    BUNDLE_ID "com.mortuaaudio.inflator"
    PLUGIN_MANUFACTURER_CODE MrtA
    PLUGIN_CODE MInf
    FORMATS VST3 Standalone
    PRODUCT_NAME "MORTUA INFLATOR - Analog Edition"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_generate_juce_header(MortuaInflator)
target_sources(MortuaInflator PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h)
target_compile_features(MortuaInflator PRIVATE cxx_std_17)
target_compile_definitions(MortuaInflator PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(MortuaInflator PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags)
