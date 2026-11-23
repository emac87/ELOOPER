#include "UI/TrackHeader.h"
#include "UI/Theme.h"
#include "UI/TrackMenu.h"

namespace el {

TrackHeader::TrackHeader (EngineController& c, Selection& s, PresetManager& p, Id id, int width)
    : controller (c), selection (s), presets (p), trackId (id), controls (c, s, p, id)
{
    controls.addTo (*this);
    setTooltip ("Click: select. Double-click: rename. Right-click: track menu. Drag sideways: reorder.");
    setSize (width, rowHeight);
    refresh();
}

TrackHeader::~TrackHeader() = default;

void TrackHeader::refresh()
{
    auto t = controller.session().findTrack (trackId);
    if (t == nullptr) return;
    colour = t->colour;
    nameText = t->name;
    folderOpen = t->folderOpen;
    numOuts = 0;
    if (t->kind == TrackKind::Instrument)
        for (auto& o : controller.session().tracks) if (o->auxParent == trackId) ++numOuts;

    line1.clear();
    switch (t->kind) {
        case TrackKind::Audio:
            line1 = t->inputChannel < 0 ? juce::String ("No input")
                  : t->stereoInput ? "In " + juce::String (t->inputChannel + 1) + "/" + juce::String (t->inputChannel + 2)
                                   : "In " + juce::String (t->inputChannel + 1);
            break;
        case TrackKind::Instrument: line1 = t->instrument != nullptr ? t->instrument->name() : juce::String ("No instrument"); break;
        case TrackKind::AuxOut:     line1 = "Output " + juce::String (t->auxPair * 2 + 1) + "/" + juce::String (t->auxPair * 2 + 2); break;
        case TrackKind::Bus:        line1 = t->folderOf != kInvalidId ? "Sum folder" : "Bus"; break;
        case TrackKind::Master:     line1 = "Master"; break;
        case TrackKind::Midi:       line1 = ! t->midiFx.empty() && t->midiFx.front() != nullptr ? t->midiFx.front()->name() : juce::String ("No MIDI plug-in"); break;
    }
    // Live MIDI follows the selection: mark the track the keyboard plays. MIDI tracks always listen.
    keysHere = t->kind == TrackKind::Midi
               || (t->isMidiLike() && controller.midiFollowsSelection() && controller.midiFocusTrack() == trackId
                   && t->midiInputDevice.isEmpty());
    controls.refresh();
    resized();
    repaint();
}

void TrackHeader::poll() { controls.poll(); }
void TrackHeader::pollValues() { controls.pollValues(); }

void TrackHeader::resized()
{
    const int w = getWidth(), m = 5;
    // icon + name | input | M S R I (I = input monitor) | Pre FX Post FX | In | Pan | MIDI FX (+ outs)
    juce::Rectangle<int> last (m, 151, w - 2 * m, 20), midiR;
    folderR = {};
    if (controls.hasMidiFx() && numOuts > 0) { midiR = last.withWidth ((last.getWidth() - 3) / 2); folderR = last.withTrimmedLeft (midiR.getWidth() + 3); }
    else if (controls.hasMidiFx()) midiR = last;
    else if (numOuts > 0) folderR = last;
    controls.layout ({ m, 10, 24, 24 }, { m, 56, w - 2 * m, 22 }, {}, { m, 81, w - 2 * m, 19 },
                     { m, 104, w - 2 * m, 20 }, { m, 127, w - 2 * m, 20 }, midiR);
}

void TrackHeader::paint (juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (theme::panel);
    g.fillRoundedRectangle (b, 6.0f);
    {
        juce::Path p;   // colour stripe along the top
        p.addRoundedRectangle (b.getX(), b.getY(), b.getWidth(), 5.0f, 6.0f, 6.0f, true, true, false, false);
        g.setColour (colour);
        g.fillPath (p);
    }
    const bool sel = selection.trackId == trackId;
    g.setColour (sel ? (selection.loopId == kInvalidId ? juce::Colours::white : colour.withAlpha (0.8f)) : theme::outline);
    g.drawRoundedRectangle (b, 6.0f, sel ? 1.5f : 1.0f);

    const int w = getWidth();
    g.setColour (theme::text);
    g.setFont (theme::font (13.0f, true));
    g.drawFittedText (nameText, 33, 8, w - 37, 28, juce::Justification::centredLeft, 2, 0.8f);
    g.setColour (theme::textDim);
    g.setFont (theme::font (11.0f));
    g.drawFittedText (line1, 6, 38, w - (keysHere ? 30 : 10), 15, juce::Justification::centredLeft, 1, 0.8f);
    if (keysHere) {   // a small keyboard: live MIDI plays this track
        juce::Rectangle<float> k ((float) w - 25.0f, 39.0f, 19.0f, 12.0f);
        g.setColour (theme::accent);
        g.fillRoundedRectangle (k, 2.0f);
        g.setColour (theme::panel);
        for (int i = 1; i < 4; ++i) g.fillRect (k.getX() + k.getWidth() * (float) i / 4.0f - 0.5f, k.getY() + 1.0f, 1.0f, k.getHeight() - 2.0f);
        for (int i : { 1, 2 }) g.fillRect (k.getX() + k.getWidth() * (float) i / 4.0f - 2.0f, k.getY(), 4.0f, k.getHeight() * 0.55f);
    }

    if (! folderR.isEmpty()) {
        auto r = folderR.toFloat();
        g.setColour (theme::panelRaised);
        g.fillRoundedRectangle (r, 4.0f);
        g.setColour (theme::outline);
        g.drawRoundedRectangle (r, 4.0f, 1.0f);
        g.setColour (theme::accent);
        g.setFont (theme::font (11.5f, true));
        g.drawFittedText (juce::String (folderOpen ? "Hide " : "Show ") + juce::String (numOuts) + " outs", folderR.reduced (2, 0),
                          juce::Justification::centred, 1, 0.75f);
    }
}

void TrackHeader::mouseDown (const juce::MouseEvent& e)
{
    dragging = false;
    selection.select (trackId, kInvalidId);
    if (e.mods.isPopupMenu()) { showTrackMenu (controller, presets, trackId, this); return; }
    if (folderR.contains (e.getPosition())) {
        auto* c = &controller; const Id id = trackId; const bool open = ! folderOpen;
        // Deferred: the change rebuilds the page, which deletes this header.
        juce::MessageManager::callAsync ([c, id, open] { c->setFolderOpen (id, open); });
    }
}

void TrackHeader::mouseDrag (const juce::MouseEvent& e)
{
    if (e.mods.isPopupMenu() || folderR.contains (e.getMouseDownPosition()) || ! onReorderDrop) return;
    if (! dragging && std::abs (e.getDistanceFromDragStartX()) > 10) {
        dragging = true;
        setMouseCursor (juce::MouseCursor::DraggingHandCursor);
        setAlpha (0.6f);
    }
}

void TrackHeader::mouseUp (const juce::MouseEvent& e)
{
    if (! dragging) { setMouseCursor (juce::MouseCursor::NormalCursor); return; }
    dragging = false;
    setMouseCursor (juce::MouseCursor::NormalCursor);
    setAlpha (1.0f);
    if (onReorderDrop) onReorderDrop (e);
}

void TrackHeader::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (! e.mods.isPopupMenu() && ! folderR.contains (e.getPosition()))
        renameTrack (controller, trackId);
}

} // namespace el
