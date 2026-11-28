#pragma once
// The label under each loop-page column (pinned along the bottom of the screen): just the colour and
// the name. All the track's controls (plug-in icon, M / S / arm / I, FX, sends, In / Pan / Vol, output)
// are on its mixer strip right under it. The loop boxes above only trigger loops. Click selects; double-click
// renames; right-click opens the track menu (which also has Rename); drag sideways reorders. A multi-out
// instrument also shows an "outs" toggle that folds its outputs and sum folder away.
#include <JuceHeader.h>
#include "Engine/EngineController.h"
#include "Engine/PresetManager.h"
#include "UI/Selection.h"
#include "UI/Theme.h"
#include <functional>
#include <memory>

namespace el {

class TrackHeader : public juce::Component, public juce::SettableTooltipClient {
public:
    static constexpr int rowHeight = 54;      // label height (name, plus the outs toggle on multi-outs)
    static constexpr int defaultWidth = theme::columnWidth;   // = loop column width

    TrackHeader (EngineController&, Selection&, PresetManager&, Id trackId, int width = defaultWidth);
    ~TrackHeader() override;

    Id getTrackId() const noexcept { return trackId; }
    void refresh();   // re-read name / colour (cheap)
    void poll() {}    // nothing live on the label any more (kept for LoopGrid's timer)
    void pollValues() {}

    std::function<void (const juce::MouseEvent&)> onReorderDrop;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;

private:
    EngineController& controller;
    Selection& selection;
    PresetManager& presets;
    const Id trackId;

    juce::Colour colour;
    juce::String nameText;
    int numOuts = 0;
    bool folderOpen = true;
    juce::Rectangle<int> folderR;
    bool dragging = false;
};

} // namespace el
