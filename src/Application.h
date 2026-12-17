#pragma once
#include <SDL3/SDL.h>

#include "Window.h"
#include "resource/ImageManager.h"
#include "resource/AnimationManager.h"
#include "resource/FontManager.h"
#include "resource/TextManager.h"
#include "Drawer.h"
#include "film/FilmScene.h"
#include "InputControl.h"
#include "Clock.h"
#include "define.h"
#include "Stopwatch.h"

class Application {
public:
    void OnInit();
    void OnLoop();
    int  OnExit();

    inline bool IsRunning() { return !mNeedQuit; }
private:
    void OpenWindow();
    void PullEvents();
    void OnUpdate();
    void OnRender();

private:
    Window mMainWindow;
    SDL_Event mEvent; // want to make an event queuing
    bool mNeedQuit = false;
    bool mIsCritical = false;
    bool mIsFullscreen = false;

    ImageManager mImagMgr;
    AnimationManager mAnimMgr;
    FontManager mFontMgr;
    TextManager mTextMgr;
    Drawer mDrawer;

    Loader mLoader;

    InputControl mInput;

    FilmScene mScene;
    Clock mClock;

    size_t mCount = 0;
};
