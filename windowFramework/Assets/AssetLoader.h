#pragma once
#include <iostream>
#include <string>
#include "AssetManager.h"
#include "../Scene/ComponentFactory.h"
#include "../thirdparty/pugixml/pugixml.hpp"
#include "../Core/exception.h"

class AssetLoader
{
public:
	AssetLoader(ID3D11Device* device, ID3D11DeviceContext* context, AssetManager* assetManager, ComponentFactory* factory);


	bool loadFromXML(const std::string& filepath);
private:
	std::wstring toWString(std::string& str);
	SpatialData toSpatialData(pugi::xml_node& node);

private:
	ID3D11Device* m_device;
	ID3D11DeviceContext* m_context;
	AssetManager* m_assetManager;
	ComponentFactory* m_factory;

};