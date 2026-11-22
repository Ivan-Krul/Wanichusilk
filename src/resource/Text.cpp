#include "Text.h"
#include "../Logger.h"

Text::Text(Text&& inst) noexcept {
    pEngine = inst.pEngine;
    pFontMgr = inst.pFontMgr;
    mFontIndex = inst.mFontIndex;
    pFont = inst.pFont;
    mRect = inst.mRect;
    mText = inst.mText;
    mWrapPxLimit = inst.mWrapPxLimit;

    inst.mText = { 0 };
}

bool Text::create(TTF_TextEngine* engine, FontManager* pmgr, LockerIndex font_indx, const char* text) {
    if (mRect.w < 0.f) return true;
    pEngine = engine;
    pFontMgr = pmgr;
    mFontIndex = font_indx;
    pFont = pFontMgr->GetLockerResource(mFontIndex);
    mRect = { -1 };
    mWrapPxLimit = std::numeric_limits<int>::max();
    mText.praw = text;

    return false;
}

bool Text::preprocess() {
    const char* text = mText.praw;
    mText.text = TTF_CreateText(pEngine, pFont->getFont(), text, 0);

    if (!mText.text) {
        logSDLErr(__FUNCTION__);
        return true;
    }

    int w, h;

    if (!TTF_GetTextSize(mText.text, &w, &h)) {
        TTF_DestroyText(mText.text);
        logSDLErr(__FUNCTION__);
        return true;
    }

    mRect.w = w;
    mRect.h = h;
    return false;
}

void Text::renderRaw(const SDL_FRect& rect, SDL_Color color) {
    if (mRect.w < 0.f) return;
    if (!TTF_SetTextColor(mText.text, color.r, color.g, color.b, color.a)) {
        logSDLErr(__FUNCTION__);
        return;
    }
    TTF_DrawRendererText(mText.text, rect.x, rect.y);
    if (!TTF_SetTextColor(mText.text, mTColor.r, mTColor.g, mTColor.b, mTColor.a)) {
        logSDLErr(__FUNCTION__);
        return;
    }

}

void Text::setText(const char* new_text) noexcept {
    if (mRect.w < 0.f) return;
    if (!TTF_SetTextString(mText.text, new_text, 0)) {
        logSDLErr(__FUNCTION__);
        return;
    }
}

void Text::setFontMgrIndex(FontIndex font_ind) noexcept {
    assert(font_ind != -1);
    if (mRect.w < 0.f) return;
    mFontIndex = font_ind;
    pFont = mFontIndex == -1 ? pFontMgr->GetLockerResource(mFontIndex) : nullptr;
    if (pFont == nullptr) {
        Logger log(DEFAULT_LOG_PATH);
        log.logWarningIn(__FUNCTION__, "text got nullptr font.");
        mRect.w = -1.f;
        return;
    }
    if (!TTF_SetTextFont(mText.text, pFont->getFont())) {
        logSDLErr(__FUNCTION__);
        return;
    }
}

void Text::setWrapPxLimit(int limit) {
    if (mRect.w < 0.f) return;
    if (!TTF_SetTextWrapWidth(mText.text, limit == std::numeric_limits<int>::max() ? 0 : limit)) {
        logSDLErr(__FUNCTION__);
        return;
    }
}

void Text::setColor(SDL_Color color) noexcept {
    mTColor = color;
    if (!TTF_SetTextColor(mText.text, mTColor.r, mTColor.g, mTColor.b, mTColor.a)) {
        logSDLErr(__FUNCTION__);
        return;
    }
}

bool Text::appendText(const char* new_text) noexcept {
    if (mRect.w < 0.f) return true;
    if (!TTF_AppendTextString(mText.text, new_text, 0)) {
        logSDLErr(__FUNCTION__);
        return true;
    }
    return false;
}

bool Text::insertText(size_t offset, const char* new_text) noexcept {
    if (mRect.w < 0.f) return true;
    if (!TTF_InsertTextString(mText.text, offset, new_text, 0)) {
        logSDLErr(__FUNCTION__);
        return true;
    }
    return false;
}

void Text::clear() {
    if (mRect.w < 0.f) return;
    if(mText.text) TTF_DestroyText(mText.text);
    mRect = { -1 };
    mText = { nullptr };
    mFontIndex = -1;
}

