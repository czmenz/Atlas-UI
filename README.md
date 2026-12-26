# Atlas UI

Counter-Strike 2 DirectX 11 UI frameworks in C++.

## Neverlose

![Neverlose](./assets/Neverlose.png)

Download: [`Neverlose.dll` (Latest Release)](https://github.com/czmenz/Atlas-UI/releases/latest)

### Build

```powershell
msbuild Neverlose\OverlayMenu.sln /t:Build /p:Configuration=Release /p:Platform=x64
```

Output: `Neverlose\build\x64\Release\OverlayMenu.dll`

- `Insert` — toggle menu
- `Delete` — unload DLL
