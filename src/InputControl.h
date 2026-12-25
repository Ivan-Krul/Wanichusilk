#pragma once
#include <SDL3/SDL.h>

#include "Clock.h"

// We need to feed keys from main loop, so it's a global class.
// It needs already prepared mapping.
// In case of none, just listen to noise till a bang happens.
// It also needs to assign Interacter event.
// Sooo it needs a centralized register of events.
// As a global class again
// TODO: Figure out how to handle event ids
// Probably needs an event class for that, but it is rather a structure, where it handles I/O.
// Such as input events, file changes or timer.
// And idealy it has to loop every time the program runs
// So I'm guessing it needs a separate loop to handle inputs and updates and then render when it needs.
// TODO: Separate loop for events and updates/render twice as slow

// TODO: Invent key and analog input system (including mouse)

//       Input
//
// [Keyb] [Mous] [GemP]
//    \/      \/    \/
//   [InputNode        ]
//   [  event?  [enum] ]
//   [  extract val    ]
//   [                 ]
//   [ float[]: inpval ]
//    \/    /\
//  [_id_] [_map request (pull input from queue)_]
//  [Interacter                                  ]
//  [                                            ]
//  [   (provoke) \/                             ]
//  [Keyroot] [Keyroot]


class InputControl {
public:
    enum InputDeviceType : short {
        external = 0, // from external forces relative to the program, ala window actions, commands such as close, and more
        keyboard,
        mouse,
        gamepad,
        touch,
        internal // events that were set internally, timers or callbacks
    };

    struct InputValue {
        struct InputID {
            InputDeviceType device : 3;
            short inputid : 13;
        } inpid; // device and additional info (keys for example)
        short value;
        short prev_val;
        short min;
        short max;
    };

    struct InputAlias {
        size_t alid;
        std::vector<InputValue::InputID> uni;
    };

public:
    void FeedEvent(SDL_Event event);

private:
    std::vector<SDL_Event> maRecordedInput;
    std::vector<InputValue> maInputValues;

    // map of events to track it
};
