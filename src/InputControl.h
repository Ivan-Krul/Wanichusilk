#pragma once
#include <SDL3/SDL.h>

#include <vector>
#include <unordered_map>

#include "define.h"
#include "Clock.h"
#include "ResizableBitset.h"
#include "Timerblock.h"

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
//
// So basically, InputControl is a laner, that saves event head and some of it's body,
// so the runtimer can access it easily. It's not necessary to pipe all events through this
// and store the queue, but it's recommended for universal input.

class InputControl {
public:
    using AliasID = short;

    enum class InputDeviceType : short {
        external = 0, // from external forces relative to the program, ala window actions, commands such as close, and more
        keyboard,
        mouse,
// TODO; implement gamepad and touch inner guts
//        gamepad,
//        touch,
        internal // events that were set internally, timers or callbacks
    };

    struct InputID {
        InputDeviceType device : 3;
        short inputid : 13;
    };

    struct InputValue {
        InputID inpid; // device and additional info (keys for example)
        float val1 = 0;
        float val2 = 0;
        float prev_val1 = 0;
        float prev_val2 = 0;

        inline void insert(float val) noexcept {
            prev_val1 = val1;
            val1 = val;
        }
        inline void insert(float v1, float v2) noexcept {
            prev_val1 = val1;
            prev_val2 = val2;
            val1 = v1;
            val2 = v2;
        }
    };

    struct InputAlias {
        std::vector<InputValue::InputID> uni;
        ResBitset exists;
    };

    enum MouseInputType : short {
        mouse_button = 1 << 10,
        mouse_motion = 2 << 10,
        mouse_wheel  = 3 << 10
    };

    enum ExternalInputType : short {
        external_nothing = 0,
        //external_exit = 1,
        external_locale = 2,
        external_sys_theme = 3,
        // external_display = 4,
        external_window = 5
    };

public:
    inline void SetClock(Clock* const clock) noexcept;

    void FeedEvent(SDL_Event event);
    void SetManifestControl(AliasID alias_id, InputAlias inputs);
    
    void RequestLooseAlias(AliasID alias_id);
    
    InputID ConvertToId(SDL_Event event);

    AliasID InsertTimer(TimerStep timer);
    

private:
    std::unordered_map<AliasID, InputAlias> maMapAliases;
    std::unordered_map<InputID, InputValue> maMapInputs;

    AlaisID mAliasIdRequest = -1;

    // map of events to track it
};
