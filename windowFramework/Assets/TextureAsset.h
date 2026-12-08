#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <filesystem>
#include "IAsset.h"
#include "..\Resources\image.h"
#include "..\Graphics\Bindables\texture.h"

class TextureAsset : public IAsset
{
public:
    TextureAsset(ID3D11Device* device, ID3D11DeviceContext* context, Image&& img);
    TextureAsset(ID3D11Device* device, ID3D11DeviceContext* context, const std::filesystem::path& path, bool generateMipMap);

    void Load() override;
    void Unload() override;
    bool IsLoaded() const override;
    const std::filesystem::path& GetFilePath() const;
    const std::string& GetFileName() const;

    Texture* getTexture();

private:

    std::filesystem::path filePath; // Caminho do arquivo
    std::string fileName;           // Nome do arquivo
    bool loaded = false;            // Indica se o asset está carregado

    ID3D11Device* m_device = nullptr;
    ID3D11DeviceContext* m_context = nullptr;
    Texture tex; // Gpu-side texture
    Image m_img;   // Cpu-side texture
    bool mipMap; // Needs MipMap generation
};