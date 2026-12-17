#pragma once
#include <unordered_map>
#include <SDL3/SDL.h>
#include "Clock.h"

// Simply an event type list centralized somewhere
// and important to track for a runtime.
// It has to hold a hash for each input, because compatability is needed too.

// NOTE: might be used within InputControl
class Eventor {
public:
    enum InputDeviceType : char {
        external = 0, // from external forces relative to the program, ala window actions, commands such as close, and more
        key,
        key_literal, // physical position
        mouse_key,
        mouse_analog,
        gamepad_key,
        gamepad_analog,
        touch,
        internal // events that were set internally, timers or callbacks
    };
    struct EventCode {
        InputDeviceType input : 3;
        char code;
    };
public:



private:
    std::unordered_map<SDL_Event, EventCode> mmDecoded;

};

