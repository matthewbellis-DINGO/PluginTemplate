# My Plugin: working notes

Made from Matthew's PluginTemplate (Melody Maker's setup without its code). Read before working on it.

## How Matthew works

- One step at a time; check with him before moving on. Short messages, short sentences.
- Claude writes the code in `D:\Plugin\MyPlugin`, compile-checks what it can, runs what tests
  it can, and writes the commit message to `Builds\commit-msg.txt` (Builds is gitignored).
- Matthew quits Waveform, runs `.\build.cmd`, tests it in Waveform, then runs
  `git add -A`, `git commit -F Builds\commit-msg.txt`, `git push`.
- Claude checks the GitHub Actions run every 2 minutes after a push (unauthenticated API:
  60 calls an hour). Logs need sign-in; the "Show errors" step puts failures in annotations.
- Steps that are his (GitHub, installs, sign-ins, admin prompts) are flagged clearly.
- Commit messages end with Claude's Co-Authored-By and Claude-Session lines.

## Lessons from Melody Maker

- CI builds with MSVC, not clang-cl (clang-cl 20 can't compile the VS 2026 STL).
- Waveform locks the plugin file: quit it before building (build.ps1 checks).
- Local builds copy to `D:\Plugin\VST3`; a junction `C:\Program Files\Common Files\VST3\MelodyMaker-dev`
  points there, so Waveform finds every plugin built here.
- Anything saved that isn't a parameter: call `markChanged()` after changing it, and add a
  save-and-reopen test in `tests/StateTests.cpp`. (Melody Maker's melody once vanished on reopen.)
- Parameter IDs and choice lists are saved in projects: only ever append.
- `getProgramName` must not be empty (VST3 validator / pluginval).
- An instrument should be alone on its Waveform track: another instrument after it replaces its sound.
- A plugin that sends MIDI to the next plugin on the track needs `NEEDS_MIDI_OUTPUT TRUE`.
- Files are CRLF. From the Linux VM: edit with read-modify-write that keeps CRLF; never run
  git commands that write (they leave .lock files the VM can't delete); use
  `git --no-optional-locks` for reads.
- The VM can compile-check plugin code with g++ against the JUCE modules (-fsyntax-only), and
  run plain-code tests with g++ and juce_core.
