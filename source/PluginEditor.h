#pragma once

#include "AirwindowsUI.h"
#include "PluginProcessor.h"
//#include "BinaryData.h"



//==============================================================================
class PluginEditor : public juce::AudioProcessorEditor, juce::Slider::Listener
{
public:
    explicit PluginEditor (PluginProcessor&);
    ~PluginEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void sliderValueChanged(juce::Slider *) override;
    void sliderDragStarted(juce::Slider *) override;
    void sliderDragEnded(juce::Slider *) override;
    void sliderDragInternal(juce::Slider *, bool started);
    void updateTrackProperties();
    void updatePluginSize();
    void idle();
    
    struct IdleTimer : juce::Timer
        {
            IdleTimer(PluginEditor *ed) : ed(ed) {}
            ~IdleTimer() override = default;
            void timerCallback() override { ed->idle(); }
            PluginEditor *ed;
        };


private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    PluginProcessor& processorRef; //quick ref
    
    std::unique_ptr<IdleTimer> idleTimer;
    AirwindowsLookAndFeel airwindowsLookAndFeel;
    float aspectRatio = 1.0;
 
    juce::Slider MDEKnob { "Channel | Buss" };
    juce::Slider SMOKnob { "Smoothing" };
    juce::Slider HIPKnob { "Hipass" };
    juce::Slider MORKnob { "Drive" };
    juce::Slider RATKnob { "Compress" };
    juce::Slider ATKKnob { "Attack" };
    juce::Slider RLSKnob { "Release" };
    
    juce::Slider HIGKnob { "High" };
    juce::Slider HIFKnob { "Freq" };
    juce::Slider HIQKnob { "Q" };
    juce::Slider HMGKnob { "Mid" };
    juce::Slider HMFKnob { "Freq" };
    juce::Slider HMQKnob { "Q" };
    juce::Slider LSGKnob { "Low" };
    juce::Slider LSFKnob { "Freq" };
    juce::Slider LSQKnob { "Q" };

    juce::Slider PANKnob { "Pan" };
    juce::Slider FADKnob { "Fader" }; //will be overridden with 'ConsoleR' or the name of the track if present

    juce::Colour hostTrackColour = juce::Colours::lightgrey;
    juce::String hostTrackName = juce::String();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginEditor)
};
