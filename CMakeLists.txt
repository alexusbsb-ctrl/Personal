cmake_minimum_required(VERSION 3.22)
project(ResonanzBass VERSION 1.0.0 LANGUAGES C CXX)
# Embed the Microsoft runtime so the standalone does not need a separate
# Visual C++ Redistributable installation on the target notebook.
if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(CTest)
if(BUILD_TESTING)
  add_executable(StringModelTests Tests/StringModelTests.cpp)
  target_include_directories(StringModelTests PRIVATE Source)
  add_test(NAME StringModelTests COMMAND StringModelTests)
  add_executable(BassPresetTests Tests/BassPresetTests.cpp)
  target_include_directories(BassPresetTests PRIVATE Source)
  add_test(NAME BassPresetTests COMMAND BassPresetTests)
endif()
option(BASS_ENGINE_ONLY "Build only DSP tests" OFF)
option(BASS_STANDALONE_ONLY "Build the independent application without VST3" OFF)
if(BASS_ENGINE_ONLY)
  return()
endif()
include(FetchContent)
FetchContent_Declare(JUCE URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.6.tar.gz DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(JUCE)
juce_add_binary_data(BassAssets SOURCES Assets/bass-studio.png)
set(BASS_FORMATS VST3 Standalone)
if(BASS_STANDALONE_ONLY)
  set(BASS_FORMATS Standalone)
endif()
juce_add_plugin(ResonanzBass
  COMPANY_NAME "Resonanz Audio"
  BUNDLE_ID "audio.resonanz.bass"
  PLUGIN_MANUFACTURER_CODE Bvau
  PLUGIN_CODE Bvbs
  FORMATS ${BASS_FORMATS}
  PRODUCT_NAME "Resonanz Bass"
  IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE COPY_PLUGIN_AFTER_BUILD FALSE
  VST3_CATEGORIES Instrument Synth)
juce_generate_juce_header(ResonanzBass)
target_sources(ResonanzBass PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(ResonanzBass PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(ResonanzBass PRIVATE BassAssets juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
