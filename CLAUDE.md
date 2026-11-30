# ELooper — Claude Code instructions

> **FIRST SESSION ONLY — do this before anything else.** Remind Evan, in your first reply, that one-time setup is waiting,
> and offer to do it now: (1) copy claude-setup/settings.json to .claude/settings.json (installs the backup hook),
> (2) push the waiting commits: `git push origin elooper-initial && git push origin elooper-initial:main`.
> Once both are done, delete this note from CLAUDE.md, commit and push.

ELooper is Evan's lightweight, low-latency looper DAW for macOS (C++17, JUCE 8): audio/MIDI loops that start
on the beat, scenes, a full mixer, Audio Unit plug-ins (AU + AUv3; no VST), Ableton Link.
Its synth Chimera is a separate AU now (own brief: https://claude.ai/artifact/HoZnGo3Cau4ivJb8cugMRm) but its code lives here too.

Status, progress, decisions and the "Next up" to-do list live in the project brief:
https://claude.ai/artifact/NHwW9Bz7Sxu9ei8XkuTBuj — read its outline, then only "Next up" and the newest Session log rows
(never the whole thing). At the end of every session update it and add a one-line Session log entry.

## Git (this folder is the working copy)
- Repo: github.com/emac87/ELOOPER. Work on branch `elooper-initial` (the in-app updater follows it);
  after pushing it, also fast-forward `main`: `git push origin elooper-initial && git push origin elooper-initial:main`.
- Pull at the start of a session, push at the end. Every push makes GitHub Actions (.github/workflows/build.yml)
  build the universal Mac app and republish the "latest" release (~5 min); Evan updates with the in-app updater.

## Working with Evan
- Ask before going ahead with changes. He directs; he does not read code or diffs — describe results in plain
  words and show screenshots.
- A backup is taken automatically before the first edit of each session (backups/before_last_change, see
  .claude/settings.json). When done, ask whether to keep the change.
- Update docs/USER_GUIDE.md when a feature changes.
- Tell him before taking control of his mouse/keyboard/apps, and again when done. Close Terminal windows completely.
- Close or clear things between jobs (no stray builds or apps left running).

## Build and test
- Local build: `tools/build-mac.sh --open` (Xcode Command Line Tools, CMake, Ninja). Checks: `tools/check.sh`.
- Tests in Tests (`core` and `engine` suites): `cmake -S . -B build -DBUILD_TESTS=ON && ctest --test-dir build`.
- Add an engine test for engine behaviour changes.

## Code map
Source/Core (real-time core, no JUCE, unit-tested), Source/Engine (AudioEngine.cpp, EngineController,
PluginHost.cpp), Source/Model, Source/Platform, Source/UI (ChannelStrip, TrackHeader…). Docs: README.md,
docs/ARCHITECTURE.md, docs/USER_GUIDE.md. Web Chimera: web/build.sh → chimera.html.

## Gotchas
- Audio thread: no allocation, locks or logging. Plug-ins load in-process: a bad plug-in can crash the app.
- Licensing: JUCE (AGPLv3/commercial) and Ableton Link (GPLv2+/commercial): fine for personal use; check before distributing.
- Reusable scripts: ~/Documents/Claude Workbench/scripts/elooper (install_latest.command installs the newest release).
