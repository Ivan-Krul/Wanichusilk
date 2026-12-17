#pragma once
#include <SDL3/SDL.h>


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
class InputControl {
public:
    void MapDefaultInput();
    void MapAliasInput();

    int Type();

    void ListenEvent(SDL_Event event);

private:
    std::vector<SDL_Event> mRecordedInput;
    // map of events to track it
};
