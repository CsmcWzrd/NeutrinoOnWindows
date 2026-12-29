// Private Win32 renderer support; covered by the package's proprietary notice.
#pragma once
#include <windows.h>
#include "Neu_ResourceCache.hpp"

namespace neutrino { namespace detail {
struct WinFont {
    HFONT handle;
    explicit WinFont(const FontKey& key) : handle(CreateFontW(
        key.height,0,0,0,(key.flags&1)?FW_BOLD:FW_NORMAL,
        (key.flags&2)?TRUE:FALSE,(key.flags&4)?TRUE:FALSE,
        (key.flags&8)?TRUE:FALSE,DEFAULT_CHARSET,OUT_OUTLINE_PRECIS,
        CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,
        ((key.flags&16)?FIXED_PITCH:VARIABLE_PITCH)|FF_DONTCARE,
        (key.flags&16)?L"Consolas":L"Segoe UI")) {}
    ~WinFont() { if(handle)DeleteObject(handle); }
    WinFont(const WinFont&)=delete;
    WinFont& operator=(const WinFont&)=delete;
};
inline auto& textFontCache() {
    static thread_local PinnedResourceCache<FontKey,WinFont,64> cache;
    return cache;
}
inline std::shared_ptr<WinFont> acquireTextFont(bool bold,bool italic,
    bool underline,bool strike,bool mono,int heading) {
    const auto key=textFontKey(bold,italic,underline,strike,mono,heading);
    return textFontCache().acquire(key,[&] {
        auto font=std::make_shared<WinFont>(key);
        return font->handle?font:std::shared_ptr<WinFont>{};
    });
}
class SelectedFont {
    HDC dc_;
    std::shared_ptr<WinFont> font_;
    HGDIOBJ previous_;
public:
    SelectedFont(HDC dc,std::shared_ptr<WinFont> font,HFONT fallback=nullptr)
        : dc_(dc),font_(std::move(font)),
          previous_((font_ || fallback)?
              SelectObject(dc,font_?font_->handle:fallback):nullptr) {}
    ~SelectedFont() {
        if(previous_ && previous_!=HGDI_ERROR)SelectObject(dc_,previous_);
    }
    SelectedFont(const SelectedFont&)=delete;
    SelectedFont& operator=(const SelectedFont&)=delete;
};
} }
