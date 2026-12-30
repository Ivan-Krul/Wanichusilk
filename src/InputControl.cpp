#include "InputControl.h"
#include "Logger.h"

void InputControl::FeedEvent(SDL_Event event) {
    auto inpid = ConvertToId(event);

    if(mAliasIdRequest != -1) {
        maMapAliases[mAliasIdRequest] = inpid;
        maMapInputs[inpid] = InputValue{ 0 };
        maMapInputs[inpid].inpid = inpid;
        
        mAliasIdRequest = -1;
    }
    else if(maMapInputs.find(inpid) == maMapInputs.end()) {
        Logger log(DEFAULT_LOG_PATH);
        log.logWarningIn(__FUNCTION__, "Unmanifested, unique input event was fed: %d", static_cast<int>(inpid));
        return;
    }

    switch(inpid.device) {
    case InputDeviceType::keyboard:
        if(event.type == SDL_EVENT_KEY_DOWN) maMapInputs[inpid].insert(1.f);
        else if(event.type == SDL_EVENT_KEY_UP) maMapInputs[inpid].insert(0.f);
        break;
    case InputDeviceType::mouse:
        if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) maMapInputs[inpid].insert(1.f);
        else if(event.type == SDL_EVENT_MOUSE_BUTTON_UP) maMapInputs[inpid].insert(0.f);
        else if(event.type == SDL_EVENT_MOUSE_MOTION) maMapInputs[inpid].insert(event.motion.x, event.motion.y);
        else if(event.type == SDL_EVENT_MOUSE_WHEEL) maMapInputs[inpid].insert(event.motion.mouse_x, event.motion.mouse_y);
        break;
    }
    
    maInputQueue.push_back(inpid);
}

void InputControl::RequestLooseAlias(AliasID alias_id) {
    mAliasIdRequest = alias_id;
    // input has to be mapped after that
}

InputID InputControl::ConvertToId(SDL_Event event) {
    if(event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP)
        return InputID{ InputDeviceType::keyboard, 0 | ((short)event.key & 0b1111111111111) }; // | ((short)event.key.down << 12) };
    if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN || event.type == SDL_EVENT_MOUSE_BUTTON_UP)
        return InputID{ InputDeviceType::mouse, 0 | ((short)event.button.button) | (((short)event.button.clicks & 0b11) << 8) | mouse_button };
    if(event.type == SDL_EVENT_MOUSE_MOTION)
        return InputID{ InputDeviceType::mouse, 0 | ((short)event.motion.state & 0b11) | (((short)event.button.clicks & 0b11) << 8) | mouse_motion };
    if(event.type == SDL_EVENT_MOUSE_WHEEL)
        return InputID{ InputDeviceType::mouse, 0 | ((short)event.wheel.direction & 0b1) | mouse_wheel };

    // TODO: implement gamepad
    // TODO: implement touchscreen option
    
    if((event.type >> 16) == 2) // window related events
        return InputID{ InputDeviceType::external, external_window | (((short)event.type & 0b11111) << 3) };
    if(event.type == SDL_EVENT_LOCALE_CHANGED)
        return InputID{ InputDeviceType::external, external_locale };
    if(event.type == SDL_EVENT_SYSTEM_THEME_CHANGED) // from light to dark theme for example
        return InputID{ InputDeviceType::external, external_sys_theme };
    if((event.type >> 16) == 1) // probably unused
        return InputID{ InputDeviceType::external, 0 };
        
    return InputID{ InputDeviceType::internal, 0 };
}

