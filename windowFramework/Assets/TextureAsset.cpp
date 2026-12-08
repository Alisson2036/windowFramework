#include "TextureAsset.h"


TextureAsset::TextureAsset(ID3D11Device* device, ID3D11DeviceContext* context, Image&& img)
	:
	m_device(device),
	m_context(context),
	m_img(std::move(img)),
	mipMap(false)
{}

TextureAsset::TextureAsset(ID3D11Device* device, ID3D11DeviceContext* context, const std::filesystem::path& path, bool generateMipMap)
	:
	m_device(device),
	m_context(context)
{
	filePath = path;
	fileName = path.filename().string();
	mipMap = generateMipMap;
}

void TextureAsset::Load()
{
	if (loaded) return;
	if (filePath.empty() && !m_img.isLoaded()) return;
	if (!m_img.isLoaded())
	{
		m_img.loadFile(filePath.c_str());
	}
	if (mipMap) tex.createWithMipMap(m_device, m_context, m_img);
	else tex.create(m_device, m_img);
	loaded = true;
}

void TextureAsset::Unload()
{
}

bool TextureAsset::IsLoaded() const
{
	return loaded;
}

const std::filesystem::path& TextureAsset::GetFilePath() const
{
	return filePath;
}

const std::string& TextureAsset::GetFileName() const
{
	return fileName;
}

Texture* TextureAsset::getTexture()
{
	return &tex;
}
