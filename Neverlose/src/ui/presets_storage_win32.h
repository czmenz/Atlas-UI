#pragma once
#include <windows.h>
#include "presets_storage.h"

namespace menu {
inline PresetStorageChoice PresetStorageForHost(const std::filesystem::path& moduleRoot) {
    namespace fs = std::filesystem;
    wchar_t executable[32768]{};
    const auto count = GetModuleFileNameW(nullptr, executable, 32768);
    if (!count || count >= 32768)
        throw std::runtime_error("Host executable path unavailable for preset storage");
    const auto portableRoot = PresetGameRoot(fs::path(executable));
    if (!portableRoot.is_absolute())
        throw std::runtime_error("Presets GameRoot must be an absolute directory");
    const fs::path normal = L"C:\\neverlose\\.Nl";
    const auto portable = portableRoot / L".Nl";
    return SelectPresetStorage(normal, portable, moduleRoot.empty() ? fs::path{} : moduleRoot / L"presets");
}
}