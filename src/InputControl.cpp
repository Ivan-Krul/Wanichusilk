#include "InputControl.h"

void InputControl::ListenEvent(SDL_Event event) {
    mRecordedInput.emplace_back(event);
    // input has to be mapped after that
}

