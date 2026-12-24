#include "PluginEditor.h"

PluginEditor::PluginEditor (PluginProcessor& p)
: AudioProcessorEditor (&p), processorRef (p)
{
    juce::ignoreUnused (processorRef);
    setResizable(true, true);
    setLookAndFeel(&airwindowsLookAndFeel);
    if (hostTrackColour != juce::Colour()) {
        airwindowsLookAndFeel.setColour(juce::ResizableWindow::backgroundColourId, hostTrackColour);
        airwindowsLookAndFeel.setColour(juce::Slider::thumbColourId, hostTrackColour);
    } else {
        airwindowsLookAndFeel.setColour(juce::ResizableWindow::backgroundColourId, airwindowsLookAndFeel.defaultColour);
        airwindowsLookAndFeel.setColour(juce::Slider::thumbColourId, airwindowsLookAndFeel.defaultColour);
    }
    updateTrackProperties();
    updatePluginSize();
    
    idleTimer = std::make_unique<IdleTimer>(this);
    idleTimer->startTimer(1000/30); //space between UI screen updates. Larger is slower updates to screen
        
    if (airwindowsLookAndFeel.knobMode == 0) {
        MDEKnob.setSliderStyle(juce::Slider::Rotary);
        SMOKnob.setSliderStyle(juce::Slider::Rotary);
        HIPKnob.setSliderStyle(juce::Slider::Rotary);
        MORKnob.setSliderStyle(juce::Slider::Rotary);
        RATKnob.setSliderStyle(juce::Slider::Rotary);
        ATKKnob.setSliderStyle(juce::Slider::Rotary);
        RLSKnob.setSliderStyle(juce::Slider::Rotary);
        
        HIGKnob.setSliderStyle(juce::Slider::Rotary);
        HMGKnob.setSliderStyle(juce::Slider::Rotary);
        LSGKnob.setSliderStyle(juce::Slider::Rotary);
        HIFKnob.setSliderStyle(juce::Slider::Rotary);
        HMFKnob.setSliderStyle(juce::Slider::Rotary);
        LSFKnob.setSliderStyle(juce::Slider::Rotary);
        HIQKnob.setSliderStyle(juce::Slider::Rotary);
        HMQKnob.setSliderStyle(juce::Slider::Rotary);
        LSQKnob.setSliderStyle(juce::Slider::Rotary);
        
        PANKnob.setSliderStyle(juce::Slider::Rotary);
        FADKnob.setSliderStyle(juce::Slider::Rotary);
    }
    
    if (airwindowsLookAndFeel.knobMode == 1) {
        MDEKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        SMOKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HIPKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        MORKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        RATKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        ATKKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        RLSKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        
        HIGKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HMGKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        LSGKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HIFKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HMFKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        LSFKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HIQKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        HMQKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        LSQKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        
        PANKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        FADKnob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    }
    
    if (airwindowsLookAndFeel.knobMode == 2) {
        MDEKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        SMOKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HIPKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        MORKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        RATKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        ATKKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        RLSKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        
        HIGKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HMGKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        LSGKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HIFKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HMFKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        LSFKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HIQKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        HMQKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        LSQKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        
        PANKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        FADKnob.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
    }
    
    if (airwindowsLookAndFeel.knobMode == 3) {
        MDEKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        SMOKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HIPKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        MORKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        RATKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        ATKKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        RLSKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        
        HIGKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HMGKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        LSGKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HIFKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HMFKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        LSFKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HIQKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        HMQKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        LSQKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        
        PANKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        FADKnob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    }
    
    MDEKnob.setSliderStyle(juce::Slider::LinearHorizontal);
    MDEKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    MDEKnob.setRange(0.0f, 1.0f);
    MDEKnob.setValue(processorRef.params[PluginProcessor::KNOBMDE]->get(), juce::NotificationType::dontSendNotification);
    MDEKnob.setDoubleClickReturnValue(true, 0.5);
    MDEKnob.addListener(this);
    addAndMakeVisible(MDEKnob);
    MDEKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.35f, 0.0f, 0.5f, 1.0f)); //fixed thumb color deep purple
    //Note: horizontal sliders can be LED but cannot be transparent like knob sliders, because they draw a track under them and the track would show through the transparent area of the thumb
    
    SMOKnob.setSliderStyle(juce::Slider::LinearHorizontal);
    SMOKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    SMOKnob.setRange(0.0f, 1.0f);
    SMOKnob.setValue(processorRef.params[PluginProcessor::KNOBSMO]->get(), juce::NotificationType::dontSendNotification);
    SMOKnob.setDoubleClickReturnValue(true, 0.5);
    SMOKnob.addListener(this);
    addAndMakeVisible(SMOKnob);
    SMOKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.35f, 0.0f, 0.5f, 1.0f)); //fixed thumb color deep purple
    //Note: horizontal sliders can be LED but cannot be transparent like knob sliders, because they draw a track under them and the track would show through the transparent area of the thumb
    
    HIPKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HIPKnob.setRange(0.0f, 1.0f);
    HIPKnob.setValue(processorRef.params[PluginProcessor::KNOBHIP]->get(), juce::NotificationType::dontSendNotification);
    HIPKnob.setDoubleClickReturnValue(true, 0.0);
    HIPKnob.addListener(this);
    addAndMakeVisible(HIPKnob);
    HIPKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.91f, 0.93f, 0.0f, 1.0f)); //fixed thumb color yellow
    
    MORKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    MORKnob.setRange(0.0f, 1.0f);
    MORKnob.setValue(processorRef.params[PluginProcessor::KNOBMOR]->get(), juce::NotificationType::dontSendNotification);
    MORKnob.setDoubleClickReturnValue(true, 0.1);
    MORKnob.addListener(this);
    addAndMakeVisible(MORKnob);
    MORKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(1.0f, 0.486f, 0.129f, 1.0f)); //fixed thumb color orange
    
    RATKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    RATKnob.setRange(0.0f, 1.0f);
    RATKnob.setValue(processorRef.params[PluginProcessor::KNOBRAT]->get(), juce::NotificationType::dontSendNotification);
    RATKnob.setDoubleClickReturnValue(true, 0.0);
    RATKnob.addListener(this);
    addAndMakeVisible(RATKnob);
    RATKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.0f, 0.72f, 0.72f, 1.0f)); //fixed thumb color cyan
    
    ATKKnob.setSliderStyle(juce::Slider::LinearHorizontal);
    ATKKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    ATKKnob.setRange(0.0f, 1.0f);
    ATKKnob.setValue(processorRef.params[PluginProcessor::KNOBATK]->get(), juce::NotificationType::dontSendNotification);
    ATKKnob.setDoubleClickReturnValue(true, 0.384);
    ATKKnob.addListener(this);
    addAndMakeVisible(ATKKnob);
    ATKKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.0f, 0.72f, 0.72f, 1.0f)); //fixed thumb color cyan
    
    RLSKnob.setSliderStyle(juce::Slider::LinearHorizontal);
    RLSKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    RLSKnob.setRange(0.0f, 1.0f);
    RLSKnob.setValue(processorRef.params[PluginProcessor::KNOBRLS]->get(), juce::NotificationType::dontSendNotification);
    RLSKnob.setDoubleClickReturnValue(true, 0.618);
    RLSKnob.addListener(this);
    addAndMakeVisible(RLSKnob);
    RLSKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.0f, 0.72f, 0.72f, 1.0f)); //fixed thumb color cyan
    
    HIGKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HIGKnob.setRange(0.0f, 1.0f);
    HIGKnob.setValue(processorRef.params[PluginProcessor::KNOBHIG]->get(), juce::NotificationType::dontSendNotification);
    HIGKnob.setDoubleClickReturnValue(true, 0.0);
    HIGKnob.addListener(this);
    addAndMakeVisible(HIGKnob);
    HIGKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.8f, 0.152f, 0.164f, 1.0f)); //fixed thumb color red
    
    HIFKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HIFKnob.setRange(0.0f, 1.0f);
    HIFKnob.setValue(processorRef.params[PluginProcessor::KNOBHIF]->get(), juce::NotificationType::dontSendNotification);
    HIFKnob.setDoubleClickReturnValue(true, 0.5);
    HIFKnob.addListener(this);
    addAndMakeVisible(HIFKnob);
    HIFKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.8f, 0.152f, 0.164f, 1.0f)); //fixed thumb color red
    
    HIQKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HIQKnob.setRange(0.0f, 1.0f);
    HIQKnob.setValue(processorRef.params[PluginProcessor::KNOBHIQ]->get(), juce::NotificationType::dontSendNotification);
    HIQKnob.setDoubleClickReturnValue(true, 1.0);
    HIQKnob.addListener(this);
    addAndMakeVisible(HIQKnob);
    HIQKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.8f, 0.152f, 0.164f, 1.0f)); //fixed thumb color red
    
    HMGKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HMGKnob.setRange(0.0f, 1.0f);
    HMGKnob.setValue(processorRef.params[PluginProcessor::KNOBHMG]->get(), juce::NotificationType::dontSendNotification);
    HMGKnob.setDoubleClickReturnValue(true, 0.0);
    HMGKnob.addListener(this);
    addAndMakeVisible(HMGKnob);
    HMGKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.1f, 0.63f, 0.1f, 1.0f)); //fixed thumb color green
    
    HMFKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HMFKnob.setRange(0.0f, 1.0f);
    HMFKnob.setValue(processorRef.params[PluginProcessor::KNOBHMF]->get(), juce::NotificationType::dontSendNotification);
    HMFKnob.setDoubleClickReturnValue(true, 0.5);
    HMFKnob.addListener(this);
    addAndMakeVisible(HMFKnob);
    HMFKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.1f, 0.63f, 0.1f, 1.0f)); //fixed thumb color green
    
    HMQKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    HMQKnob.setRange(0.0f, 1.0f);
    HMQKnob.setValue(processorRef.params[PluginProcessor::KNOBHMQ]->get(), juce::NotificationType::dontSendNotification);
    HMQKnob.setDoubleClickReturnValue(true, 1.0);
    HMQKnob.addListener(this);
    addAndMakeVisible(HMQKnob);
    HMQKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.1f, 0.63f, 0.1f, 1.0f)); //fixed thumb color green
    
    LSGKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    LSGKnob.setRange(0.0f, 1.0f);
    LSGKnob.setValue(processorRef.params[PluginProcessor::KNOBLSG]->get(), juce::NotificationType::dontSendNotification);
    LSGKnob.setDoubleClickReturnValue(true, 0.0);
    LSGKnob.addListener(this);
    addAndMakeVisible(LSGKnob);
    LSGKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.078f, 0.466f, 0.7f, 1.0f)); //fixed thumb color blue
    
    LSFKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    LSFKnob.setRange(0.0f, 1.0f);
    LSFKnob.setValue(processorRef.params[PluginProcessor::KNOBLSF]->get(), juce::NotificationType::dontSendNotification);
    LSFKnob.setDoubleClickReturnValue(true, 0.5);
    LSFKnob.addListener(this);
    addAndMakeVisible(LSFKnob);
    LSFKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.078f, 0.466f, 0.7f, 1.0f)); //fixed thumb color blue
    
    LSQKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    LSQKnob.setRange(0.0f, 1.0f);
    LSQKnob.setValue(processorRef.params[PluginProcessor::KNOBLSQ]->get(), juce::NotificationType::dontSendNotification);
    LSQKnob.setDoubleClickReturnValue(true, 1.0);
    LSQKnob.addListener(this);
    addAndMakeVisible(LSQKnob);
    LSQKnob.setColour(juce::Slider::thumbColourId, juce::Colour().fromFloatRGBA(0.078f, 0.466f, 0.7f, 1.0f)); //fixed thumb color blue
    
    PANKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    PANKnob.setRange(0.0f, 1.0f);
    PANKnob.setValue(processorRef.params[PluginProcessor::KNOBPAN]->get(), juce::NotificationType::dontSendNotification);
    PANKnob.setDoubleClickReturnValue(true, 0.5);
    PANKnob.addListener(this);
    addAndMakeVisible(PANKnob);
    
    FADKnob.setTextBoxStyle(juce::Slider::NoTextBox, false, 100, 20);
    FADKnob.setRange(0.0f, 1.0f);
    FADKnob.setValue(processorRef.params[PluginProcessor::KNOBFAD]->get(), juce::NotificationType::dontSendNotification);
    FADKnob.setDoubleClickReturnValue(true, 1.0);
    FADKnob.addListener(this);
    addAndMakeVisible(FADKnob);
    
    setSize (airwindowsLookAndFeel.userWidth, airwindowsLookAndFeel.userHeight);
    // Make sure that before the constructor has finished, you've set the editor's size to whatever you need it to be.
}

PluginEditor::~PluginEditor(){
    setLookAndFeel(nullptr); //we do need to set the look and feel to null pointer
}

void PluginEditor::paint (juce::Graphics& g)
{
    if (airwindowsLookAndFeel.alfInterpolation == 0) g.setImageResamplingQuality(g.lowResamplingQuality);
    if (airwindowsLookAndFeel.alfInterpolation == 1) g.setImageResamplingQuality(g.mediumResamplingQuality);
    if (airwindowsLookAndFeel.alfInterpolation == 2) g.setImageResamplingQuality(g.highResamplingQuality); //copy this section to other stretched-bitmap meters
    if (airwindowsLookAndFeel.blurImage == juce::Image()) { // == means image is BLANK so we do a color
        if (hostTrackColour != juce::Colour()) {
            g.setFillType(juce::FillType(hostTrackColour)); g.setOpacity(airwindowsLookAndFeel.applyTrackColour);
        }
        airwindowsLookAndFeel.setColour(juce::ResizableWindow::backgroundColourId, airwindowsLookAndFeel.defaultColour.interpolatedWith (hostTrackColour, airwindowsLookAndFeel.applyTrackColour));
        airwindowsLookAndFeel.setColour(juce::Slider::thumbColourId, airwindowsLookAndFeel.defaultColour.interpolatedWith (hostTrackColour, airwindowsLookAndFeel.applyTrackColour));
        g.fillAll (airwindowsLookAndFeel.defaultColour);
    } else { //we have an image that might be named and actual size, or might be the overall tiled texture you can use
        if (airwindowsLookAndFeel.usingNamedImage) {
            g.drawImageWithin(airwindowsLookAndFeel.backgroundImage, 0, 0, getLocalBounds().getWidth(), getLocalBounds().getHeight(), 0);
        } else {
            g.setTiledImageFill(airwindowsLookAndFeel.backgroundImage, 0, 0, 1.0f); g.fillAll();
        }
        
        if (hostTrackColour != juce::Colour()) {
            g.setFillType(juce::FillType(hostTrackColour)); g.setOpacity(airwindowsLookAndFeel.applyTrackColour); g.fillAll();
        }
        airwindowsLookAndFeel.defaultColour = juce::Colour::fromRGBA(airwindowsLookAndFeel.blurImage.getPixelAt(1,1).getRed(),airwindowsLookAndFeel.blurImage.getPixelAt(1,1).getGreen(),airwindowsLookAndFeel.blurImage.getPixelAt(1,1).getBlue(),1.0);
        airwindowsLookAndFeel.setColour(juce::ResizableWindow::backgroundColourId, airwindowsLookAndFeel.defaultColour);
        airwindowsLookAndFeel.setColour(juce::Slider::thumbColourId, airwindowsLookAndFeel.defaultColour);
    } //find the color of the background tile or image, if there is one. Please use low-contrast stuff, but I'm not your mom :)
    
    g.setFont(juce::FontOptions(airwindowsLookAndFeel.newFont, g.getCurrentFont().getHeight(), 0));
    if ((hostTrackName == juce::String()) || (hostTrackName.length() < 1.0f)) {
        hostTrackName = juce::String("ConsoleR");
        airwindowsLookAndFeel.overrideName = juce::String("ConsoleR");
    } else airwindowsLookAndFeel.overrideName = hostTrackName;
        
    float whiteLevel = (findColour(juce::ResizableWindow::backgroundColourId).getLightness()+0.37f)*0.618f; //apply about half of this
    float blackLevel = 1.0f-whiteLevel;
    whiteLevel *= whiteLevel;
    blackLevel *= blackLevel;
    
    auto area = getLocalBounds(); // this is a huge huge routine, but not all of it runs at all times!
    auto linewidth = (int)fmin(area.getHeight(),area.getWidth());
    linewidth = (int)cbrt(linewidth/2)-1;
    area.reduce((int)(linewidth*1.618f), (int)(linewidth*1.618f));
        
    float skew = airwindowsLookAndFeel.applyTilt; //this is the amount of tilt the knobs experience at top and bottom. MAX 0.5 becomes full tilt
    if (aspectRatio >= 0.0f && aspectRatio < 0.24f+(0.24f*skew)) { //6h-1w
        auto eqPane = area;
        eqPane.removeFromBottom((area.getHeight()/2)-linewidth);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(eqPane.getTopLeft().x+linewidth, eqPane.getTopLeft().y, eqPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(eqPane.getTopLeft().x, eqPane.getTopLeft().y, linewidth, eqPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(eqPane.getTopRight().x-(linewidth*2), eqPane.getTopRight().y+linewidth, linewidth, eqPane.getHeight()-linewidth);
        g.fillRect(eqPane.getBottomLeft().x+linewidth, eqPane.getBottomLeft().y-linewidth, eqPane.getWidth()-(linewidth*3), linewidth);
        auto fadPane = area;
        fadPane.removeFromTop((area.getHeight()/2)+(linewidth*2));
        auto compPane = fadPane;
        compPane.removeFromBottom(((fadPane.getHeight()*2)/3)+(linewidth*3));
        fadPane.removeFromTop((fadPane.getHeight()/3)-(linewidth*2));
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(compPane.getTopLeft().x+linewidth, compPane.getTopLeft().y, compPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(compPane.getTopLeft().x, compPane.getTopLeft().y, linewidth, compPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(compPane.getTopRight().x-(linewidth*2), compPane.getTopRight().y+linewidth, linewidth, compPane.getHeight()-linewidth);
        g.fillRect(compPane.getBottomLeft().x+linewidth, compPane.getBottomLeft().y-linewidth, compPane.getWidth()-(linewidth*3), linewidth);
        
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(fadPane.getTopLeft().x+linewidth, fadPane.getTopLeft().y, fadPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(fadPane.getTopLeft().x, fadPane.getTopLeft().y, linewidth, fadPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(fadPane.getTopRight().x-(linewidth*2), fadPane.getTopRight().y+linewidth, linewidth, fadPane.getHeight()-linewidth);
        g.fillRect(fadPane.getBottomLeft().x+linewidth, fadPane.getBottomLeft().y-linewidth, fadPane.getWidth()-(linewidth*3), linewidth);
    }
    if (aspectRatio >= 0.24f+(0.24f*skew) && aspectRatio < 0.72f+(0.72f*skew)) { //3h-2w
        auto eqPane = area;
        eqPane.removeFromRight((area.getWidth()/2)+(linewidth*2));
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(eqPane.getTopLeft().x+linewidth, eqPane.getTopLeft().y, eqPane.getWidth()-(linewidth*2), linewidth);
        g.fillRect(eqPane.getTopLeft().x, eqPane.getTopLeft().y, linewidth, eqPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(eqPane.getTopRight().x-linewidth, eqPane.getTopRight().y+linewidth, linewidth, eqPane.getHeight()-linewidth);
        g.fillRect(eqPane.getBottomLeft().x+linewidth, eqPane.getBottomLeft().y-linewidth, eqPane.getWidth()-(linewidth*2),linewidth);
        auto fadPane = area;
        fadPane.removeFromLeft((area.getWidth()/2)-linewidth);
        auto compPane = fadPane;
        compPane.removeFromBottom(((fadPane.getHeight()*2)/3));
        fadPane.removeFromTop((fadPane.getHeight()/3)+linewidth);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(compPane.getTopLeft().x+linewidth, compPane.getTopLeft().y, compPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(compPane.getTopLeft().x, compPane.getTopLeft().y, linewidth, compPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(compPane.getTopRight().x-(linewidth*2), compPane.getTopRight().y+linewidth, linewidth, compPane.getHeight()-linewidth);
        g.fillRect(compPane.getBottomLeft().x+linewidth, compPane.getBottomLeft().y-linewidth, compPane.getWidth()-(linewidth*3), linewidth);
        
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(fadPane.getTopLeft().x+linewidth, fadPane.getTopLeft().y, fadPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(fadPane.getTopLeft().x, fadPane.getTopLeft().y, linewidth, fadPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(fadPane.getTopRight().x-(linewidth*2), fadPane.getTopRight().y+linewidth, linewidth, fadPane.getHeight()-linewidth);
        g.fillRect(fadPane.getBottomLeft().x+linewidth, fadPane.getBottomLeft().y-linewidth, fadPane.getWidth()-(linewidth*3), linewidth);
    }
    if (aspectRatio >= 0.72f+(0.72f*skew) && aspectRatio < 2.2f+(2.2f*skew)) { //2h-3w
        auto eqPane = area;
        eqPane.removeFromBottom((area.getHeight()/2)+linewidth);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(eqPane.getTopLeft().x+linewidth, eqPane.getTopLeft().y, eqPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(eqPane.getTopLeft().x, eqPane.getTopLeft().y, linewidth, eqPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(eqPane.getTopRight().x-(linewidth*2), eqPane.getTopRight().y+linewidth, linewidth, eqPane.getHeight()-linewidth);
        g.fillRect(eqPane.getBottomLeft().x+linewidth, eqPane.getBottomLeft().y-linewidth, eqPane.getWidth()-(linewidth*3), linewidth);
        auto fadPane = area;
        fadPane.removeFromTop(area.getHeight()/2);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(fadPane.getTopLeft().x+linewidth, fadPane.getTopLeft().y, fadPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(fadPane.getTopLeft().x, fadPane.getTopLeft().y, linewidth, fadPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(fadPane.getTopRight().x-(linewidth*2), fadPane.getTopRight().y+linewidth, linewidth, fadPane.getHeight()-linewidth);
        g.fillRect(fadPane.getBottomLeft().x+linewidth, fadPane.getBottomLeft().y-linewidth, fadPane.getWidth()-(linewidth*3), linewidth);
    }
    if (aspectRatio >= 2.2f+(2.2f*skew) && aspectRatio < 999999.0f) { //1h-6w
        auto eqPane = area;
        eqPane.removeFromRight((area.getWidth()/2)+linewidth);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(eqPane.getTopLeft().x+linewidth, eqPane.getTopLeft().y, eqPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(eqPane.getTopLeft().x, eqPane.getTopLeft().y, linewidth, eqPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(eqPane.getTopRight().x-(linewidth*2), eqPane.getTopRight().y+linewidth, linewidth, eqPane.getHeight()-linewidth);
        g.fillRect(eqPane.getBottomLeft().x+linewidth, eqPane.getBottomLeft().y-linewidth, eqPane.getWidth()-(linewidth*3), linewidth);
        auto fadPane = area;
        fadPane.removeFromLeft((area.getWidth()/2)-linewidth);
        g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
        g.fillRect(fadPane.getTopLeft().x+linewidth, fadPane.getTopLeft().y, fadPane.getWidth()-(linewidth*3), linewidth);
        g.fillRect(fadPane.getTopLeft().x, fadPane.getTopLeft().y, linewidth, fadPane.getHeight()-linewidth);
        g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
        g.fillRect(fadPane.getTopRight().x-(linewidth*2), fadPane.getTopRight().y+linewidth, linewidth, fadPane.getHeight()-linewidth);
        g.fillRect(fadPane.getBottomLeft().x+linewidth, fadPane.getBottomLeft().y-linewidth, fadPane.getWidth()-(linewidth*3), linewidth);
    }
    g.setColour(juce::Colours::white); g.setOpacity(whiteLevel);
    g.fillRect(0, 0, getLocalBounds().getWidth()-linewidth, linewidth);
    g.fillRect(0, linewidth, linewidth, getLocalBounds().getHeight()-(linewidth*2));
    g.setColour(juce::Colours::black); g.setOpacity(blackLevel);
    g.fillRect(linewidth, getLocalBounds().getHeight()-linewidth, getLocalBounds().getWidth(), linewidth);
    g.fillRect(getLocalBounds().getWidth()-linewidth, linewidth, linewidth, getLocalBounds().getHeight()-linewidth);
    
    g.setColour (juce::Colours::black);
    g.setOpacity(0.384f); g.drawRect(2, 2, getLocalBounds().getWidth()-4, getLocalBounds().getHeight()-4);
    g.setOpacity(0.618f); g.drawRect(1, 1, getLocalBounds().getWidth()-2, getLocalBounds().getHeight()-2);
    g.setOpacity(1.000f); g.drawRect(0, 0, getLocalBounds().getWidth(), getLocalBounds().getHeight());
    //draw global bevel effect, either from the color or from the color of the blurred texture, and a black border
}

void PluginEditor::resized()
{
    auto area = getLocalBounds(); // this is a huge huge routine, but not all of it runs at all times!
    processorRef.pluginWidth = airwindowsLookAndFeel.userWidth = area.getWidth();
    processorRef.pluginHeight = airwindowsLookAndFeel.userHeight = area.getHeight();
    auto linewidth = (int)fmin(area.getHeight(),area.getWidth());
    linewidth = (int)cbrt(linewidth/2)-1;
    area.reduce((int)(linewidth*1.618f), (int)(linewidth*1.618f));
    
    aspectRatio = (float)area.getWidth() / (float)area.getHeight(); //Larger than 1: horisontal. Smaller than 1: vertical
    float skew = airwindowsLookAndFeel.applyTilt; //this is the amount of tilt the knobs experience at top and bottom. MAX 0.5 becomes full tilt
    
    float lilKnob = 0.34f; float medKnob = 0.47f; float bigKnob = 0.65f; float hugeKnob = 0.88f;
    float sliderW = 0.9f; float sliderH = 0.17f;
    //these are always the same for all aspect ratios, but panels and offsets are unique to the aspect ratios, as are the sequence of control blocks
    
    float B1x = 0.15f; float B1y = 0.09f; float B2x = 0.04f; float B3x = 0.59f; float B23y = 0.62f; //B is big and TWO small knobs above right and left
    float C1x = 0.06f; float C1y = 0.09f; float C2x = 0.02f; float C3x = 0.52f; float C5y = 0.61f;  float C6y = 0.75f; //C is two med knobs, two sliders
    float S1x = 0.04f; float S1y = 0.08f; //S is single knob
    
    if (aspectRatio >= 0.0f && aspectRatio < 0.24f+(0.24f*skew)) { //6h-1w
        float pX = (float)area.getWidth()/1.0f;
        float offsetX = 0.0f;
        float pY = (float)area.getHeight()/6.0f; //size of each movable block
        float offsetY = 0.0f;
        float panelMax = skew*sqrt(fmaxf((pX/pY)-0.8f,0.0f));
        //update the new panel tilt each time offsetY is updated. 0.0 is top panel, seen from underneath. 1.0 is bottom panel, seen from above
        HIGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HIGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        HIFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.8f), 0.0f, 0.0f, 1.0f));
        HIFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        HIQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.8f), 0.0f, 0.0f, 1.0f));
        HIQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        offsetY = pY; //put between vertical SECTIONS (not knobs)
        
        HMGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HMGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        HMFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.6f), 0.0f, 0.0f, 1.0f));
        HMFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        HMQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.6f), 0.0f, 0.0f, 1.0f));
        HMQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        offsetY = pY*2.0f; //put between vertical SECTIONS (not knobs)
        
        LSGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.5f), 0.0f, 0.0f, 1.0f));
        LSGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        LSFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.4f), 0.0f, 0.0f, 1.0f));
        LSFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        LSQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.4f), 0.0f, 0.0f, 1.0f));
        LSQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        offsetY = pY*3.0f; //put between vertical SECTIONS (not knobs)
        
        MORKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.4f), 0.0f, 0.0f, 1.0f));
        MORKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        RATKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.4f), 0.0f, 0.0f, 1.0f));
        RATKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        ATKKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        RLSKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetY = pY*4.0f; //put between vertical SECTIONS (not knobs)
        
        HIPKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.6f), 0.0f, 0.0f, 1.0f));
        HIPKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        PANKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.6f), 0.0f, 0.0f, 1.0f));
        PANKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        MDEKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        SMOKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetY = pY*5.0f; //put between vertical SECTIONS (not knobs)
        
        FADKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.9f), 0.0f, 0.0f, 1.0f));
        FADKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*S1x))/area.getWidth(), (offsetY+(pY*S1y))/area.getHeight(), (pX*hugeKnob)/area.getWidth(), (pY*hugeKnob)/area.getHeight()}));
    } //6h-1w
    
    if (aspectRatio >= 0.24f+(0.24f*skew) && aspectRatio < 0.72f+(0.72f*skew)) { //3h-2w
        float pX = (float)area.getWidth()*0.5f;
        float offsetX = 0.0f;
        float pY = (float)area.getHeight()/3.0f;
        float offsetY = 0.0f;
        float panelMax = skew*sqrt(fmaxf((pX/pY)-0.8f,0.0f));
        //update the new panel tilt each time offsetY is updated. 0.0 is top panel, seen from underneath. 1.0 is bottom panel, seen from above
        HIGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HIGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        HIFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HIFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        HIQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HIQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        offsetY += pY; //put between vertical SECTIONS (not knobs)
        
        HMGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.6f), 0.0f, 0.0f, 1.0f));
        HMGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        HMFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.45f), 0.0f, 0.0f, 1.0f));
        HMFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        HMQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.45f), 0.0f, 0.0f, 1.0f));
        HMQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        offsetY += pY; //put between vertical SECTIONS (not knobs)
        
        LSGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.86f), 0.0f, 0.0f, 1.0f));
        LSGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        LSFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.93f), 0.0f, 0.0f, 1.0f));
        LSFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        LSQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.93f), 0.0f, 0.0f, 1.0f));
        LSQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        offsetX += pX; //put between vertical SECTIONS (not knobs)
        offsetY = 0.0f; //put between horizontal SECTIONS (not knobs)
        
        MORKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        MORKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        RATKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        RATKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        ATKKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        RLSKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetY += pY; //put between vertical SECTIONS (not knobs)
        
        HIPKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.6f), 0.0f, 0.0f, 1.0f));
        HIPKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        PANKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.6f), 0.0f, 0.0f, 1.0f));
        PANKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        MDEKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        SMOKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetY += pY; //put between vertical SECTIONS (not knobs)
        FADKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.9f), 0.0f, 0.0f, 1.0f));
        FADKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*S1x))/area.getWidth(), (offsetY+(pY*S1y))/area.getHeight(), (pX*hugeKnob)/area.getWidth(), (pY*hugeKnob)/area.getHeight()}));
    } //3h-2w
    
    if (aspectRatio >= 0.72f+(0.72f*skew) && aspectRatio < 2.2f+(2.2f*skew)) { //2h-3w
        float pX = (float)area.getWidth()/3.0f; //top bank is 4 knobs wide
        float offsetX = 0.0f;
        float pY = (float)area.getHeight()*0.5f;
        float offsetY = 0.0f;
        float panelMax = skew*sqrt(fmaxf((pX/pY)-0.8f,0.0f));
        //update the new panel tilt each time offsetY is updated. 0.0 is top panel, seen from underneath. 1.0 is bottom panel, seen from above
        LSFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        LSFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        LSQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        LSQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        
        LSGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        LSGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HMFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HMFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        HMQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HMQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        
        HMGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HMGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HIFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HIFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        HIQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.7f), 0.0f, 0.0f, 1.0f));
        HIQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        
        HIGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HIGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        
        offsetY += pY; //begin where top section stops
        offsetX = 0.0f; //put between vertical SECTIONS (not knobs)
        
        MORKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.7f), 0.0f, 0.0f, 1.0f));
        MORKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        RATKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.7f), 0.0f, 0.0f, 1.0f));
        RATKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        
        ATKKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        RLSKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HIPKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.7f), 0.0f, 0.0f, 1.0f));
        HIPKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        PANKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.7f), 0.0f, 0.0f, 1.0f));
        PANKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));

        MDEKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        SMOKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        FADKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.9f), 0.0f, 0.0f, 1.0f));
        FADKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*S1x))/area.getWidth(), (offsetY+(pY*S1y))/area.getHeight(), (pX*hugeKnob)/area.getWidth(), (pY*hugeKnob)/area.getHeight()}));
    } //2h-3w
    
    if (aspectRatio >= 2.2f+(2.2f*skew) && aspectRatio < 999999.0f) { //1h-6w
        float pX = (float)area.getWidth()/6.0f;
        float offsetX = 0.0f;
        float pY = (float)area.getHeight()/1.0f; //size of each movable block
        float offsetY = 0.0f;
        float panelMax = skew*sqrt(fmaxf((pX/pY)-0.8f,0.0f));
        //update the new panel tilt each time offsetY is updated. 0.0 is top panel, seen from underneath. 1.0 is bottom panel, seen from above
        LSFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        LSFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        LSQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        LSQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //Bass and BassF B block
        
        LSGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        LSGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HMFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        HMFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        HMQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        HMQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //HighMid and HighMidF B block
        
        HMGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HMGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HIFKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        HIFKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B2x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        HIQKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.8f), 0.0f, 0.0f, 1.0f));
        HIQKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B3x))/area.getWidth(), (offsetY+(pY*B23y))/area.getHeight(), (pX*lilKnob)/area.getWidth(), (pY*lilKnob)/area.getHeight()})); //High and HighF B block
        
        HIGKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HIGKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*B1x))/area.getWidth(), (offsetY+(pY*B1y))/area.getHeight(), (pX*bigKnob)/area.getWidth(), (pY*bigKnob)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        
        MORKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        MORKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        RATKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        RATKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        
        ATKKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        RLSKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        HIPKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        HIPKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C2x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));
        PANKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*-0.9f), 0.0f, 0.0f, 1.0f));
        PANKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C3x))/area.getWidth(), (offsetY+(pY*C1y))/area.getHeight(), (pX*medKnob)/area.getWidth(), (pY*medKnob)/area.getHeight()}));

        MDEKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C5y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        SMOKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*C1x))/area.getWidth(), (offsetY+(pY*C6y))/area.getHeight(), (pX*sliderW)/area.getWidth(), (pY*sliderH)/area.getHeight()}));
        offsetX += pX; //put between horizontal SECTIONS (not knobs)
        
        FADKnob.setColour(juce::Slider::backgroundColourId, juce::Colour().fromFloatRGBA(0.5f+(panelMax*0.9f), 0.0f, 0.0f, 1.0f));
        FADKnob.setBounds(area.getProportion(juce::Rectangle{(offsetX+(pX*S1x))/area.getWidth(), (offsetY+(pY*S1y))/area.getHeight(), (pX*hugeKnob)/area.getWidth(), (pY*hugeKnob)/area.getHeight()}));
    } //1h-6w
}

void PluginEditor::sliderValueChanged(juce::Slider *s)
{
    if (s == &MDEKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBMDE;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &SMOKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBSMO;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIPKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIP;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &MORKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBMOR;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &RATKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBRAT;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &ATKKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBATK;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &RLSKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBRLS;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIGKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIG;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIFKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIF;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIQKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIQ;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMGKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMG;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMFKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMF;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMQKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMQ;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSGKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSG;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSFKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSF;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSQKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSQ;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &PANKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBPAN;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
    if (s == &FADKnob)
    {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = PluginProcessor::UIToAudioMessage::NEW_VALUE;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBFAD;
        msg.newValue = (float)s->getValue();
        processorRef.uiToAudio.push(msg);
    }
}

void PluginEditor::sliderDragStarted(juce::Slider *s) {sliderDragInternal(s, true);}
void PluginEditor::sliderDragEnded(juce::Slider *s) {sliderDragInternal(s, false);}
void PluginEditor::sliderDragInternal(juce::Slider *s, bool bv)
{
    if (s == &MDEKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBMDE;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &SMOKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBSMO;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIPKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIP;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &MORKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBMOR;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &RATKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBRAT;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &ATKKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBATK;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &RLSKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBRLS;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIGKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIG;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIFKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIF;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HIQKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHIQ;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMGKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMG;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMFKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMF;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &HMQKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBHMQ;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSGKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSG;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSFKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSF;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &LSQKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBLSQ;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &PANKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBPAN;
        processorRef.uiToAudio.push(msg);
    }
    if (s == &FADKnob) {
        PluginProcessor::UIToAudioMessage msg;
        msg.what = bv ? PluginProcessor::UIToAudioMessage::BEGIN_EDIT : PluginProcessor::UIToAudioMessage::END_EDIT;
        msg.which = (PluginProcessor::Parameters)PluginProcessor::KNOBFAD;
        processorRef.uiToAudio.push(msg);
    }
}

void PluginEditor::updateTrackProperties() {
    auto opt = processorRef.trackProperties.colourARGB;
    if (opt.has_value()) hostTrackColour = juce::Colour(*opt);
    auto optB = processorRef.trackProperties.name;
    if (optB.has_value()) hostTrackName = *optB;
    repaint();
}

void PluginEditor::updatePluginSize() {
    airwindowsLookAndFeel.userWidth = processorRef.pluginWidth;
    airwindowsLookAndFeel.userHeight = processorRef.pluginHeight;
    if (airwindowsLookAndFeel.userWidth < 8 || airwindowsLookAndFeel.userWidth > 16386) airwindowsLookAndFeel.userWidth = 560;
    if (airwindowsLookAndFeel.userHeight < 8 || airwindowsLookAndFeel.userHeight > 16386) airwindowsLookAndFeel.userHeight = 350;
    repaint();
}

void PluginEditor::idle() {}
