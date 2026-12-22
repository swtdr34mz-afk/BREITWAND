/* the tooltips and the short offline manual */
#pragma once
#include "SwtdHelp.h"
static const swtd::TipText kTips[] = {
    { "LOW MID", u8"The width of the lower middle." },
    { "HIGH MID", u8"The width of the upper middle." },
    { "LOW", u8"The width of the bass. 100 % leaves it as it is, 0 % makes it mono (for a sub or a kick)." },
    { "HIGH", u8"The width of the top." },
    { "SPLIT 1", u8"Between LOW and LOW MID." },
    { "SPLIT 2", u8"Between LOW MID and HIGH MID." },
    { "SPLIT 3", u8"Between HIGH MID and HIGH." },
    { "OUTPUT", u8"The level at the end." },
    { "DISPLAY", u8"The bands on the screen, as wide as they are heard. The dot below: mono to wide." },
    { "PRESET", u8"Click: the list, save and folder. The arrows: the one before, the next." },
    { "PRO", u8"Every control. The same sound, only more knobs." },
};
static const swtd::ManLine kManual[] = {
    { 'P', u8"Stereo width for each of four bands.", u8"" },
    { 'H', u8"Widescreen in 10 seconds", u8"" },
    { 'R', u8"STEP 1", u8"Load it on a synth, a bus or the mix (maker swtdr34mz)." },
    { 'R', u8"STEP 2", u8"Turn LOW MID, HIGH MID and HIGH up: above 100 % is wider, below is narrower." },
    { 'R', u8"STEP 3", u8"Check in mono: nothing goes missing." },
    { 'H', u8"How it works", u8"" },
    { 'P', u8"Above 100 % a sound that is wide already gets more of its own sides, and a mono sound gets new ones, made from its own middle. The new ones cancel each other exactly in mono, so on a phone or in a club the sound is simply the original.", u8"" },
    { 'H', u8"Good to know", u8"" },
    { 'P', u8"Right-click a knob for MIDI Learn. Double-click: back to the default. Cmd/Ctrl-click: type a value. Shift while turning: fine.", u8"" },
    { 0, nullptr, nullptr },
};
