#pragma once
#include "menu_core.h"
#include <windows.h>
#include <map>
namespace menu {
// Optional flat Steam API only: no HTTP, no private game vtable guesses, no
// dependence on avatar loading for collecting/displaying spectator names.
class SpectatorSteamAvatars {
    struct Entry { int image = 0; ULONGLONG retry = 0; std::shared_ptr<const ProfileImage> avatar; };
    std::map<std::uint64_t,Entry> entries;
    HMODULE module = nullptr;
    using Interface = void* (__cdecl*)();
    using Handle = int (__cdecl*)(void*,std::uint64_t);
    using Size = bool (__cdecl*)(void*,int,std::uint32_t*,std::uint32_t*);
    using Pixels = bool (__cdecl*)(void*,int,unsigned char*,int);
    Interface friends = nullptr, utils = nullptr;
    Handle handle = nullptr; Size size = nullptr; Pixels pixels = nullptr;
public:
    void Clear() { entries.clear(); }
    std::shared_ptr<const ProfileImage> Get(std::uint64_t steamID) {
        if (!steamID) return {};
        const auto current = GetModuleHandleW(L"steam_api64.dll");
        if (current != module) {
            Clear(); module=current;
            auto find=[&](const char* name){return current ? GetProcAddress(current,name):nullptr;};
            friends=reinterpret_cast<Interface>(find("SteamAPI_SteamFriends_v017"));
            utils=reinterpret_cast<Interface>(find("SteamAPI_SteamUtils_v010"));
            handle=reinterpret_cast<Handle>(find("SteamAPI_ISteamFriends_GetSmallFriendAvatar"));
            size=reinterpret_cast<Size>(find("SteamAPI_ISteamUtils_GetImageSize"));
            pixels=reinterpret_cast<Pixels>(find("SteamAPI_ISteamUtils_GetImageRGBA"));
        }
        if (!module || !friends || !utils || !handle || !size || !pixels) return {};
        if (!entries.count(steamID) && entries.size()>=128) entries.erase(entries.begin());
        auto& entry=entries[steamID];
        const auto now=GetTickCount64();
        if (now<entry.retry) return entry.avatar;
        entry.retry=now+(entry.avatar ? 30000:1000);
        auto* f=friends(); auto* u=utils();
        if (!f || !u) return entry.avatar;
        const int image=handle(f,steamID);
        if (image<=0 || (image==entry.image && entry.avatar)) return entry.avatar;
        std::uint32_t w=0,h=0;
        if (!size(u,image,&w,&h) || !w || !h || w>256 || h>256) return entry.avatar;
        auto avatar=std::make_shared<ProfileImage>();
        avatar->width=int(w);avatar->height=int(h);avatar->rgba.resize(std::size_t(w)*h*4);
        if (!pixels(u,image,avatar->rgba.data(),int(avatar->rgba.size()))) return entry.avatar;
        entry.image=image;entry.avatar=std::move(avatar);
        return entry.avatar;
    }
};
}
