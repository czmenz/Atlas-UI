#pragma once
#include <cstddef>

namespace menu::embedded {
struct AssetView {
    const unsigned char* data = nullptr;
    std::size_t size = 0;
};

AssetView FindFont(const char* name);
AssetView FindHitSound(int index);
AssetView AboutLogo();
AssetView DefaultAvatar();
AssetView MenuMaterialHlsl();
AssetView BlurDxbc();
AssetView OriginalUiDxbc();
}

