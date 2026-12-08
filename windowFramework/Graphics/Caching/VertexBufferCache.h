#pragma once
#include "..\..\Assets\MeshAsset.h"
#include "..\..\Assets\ShaderAsset.h"
#include "..\Bindables\vertexBuffer.h"
#include "..\Bindables\indexBuffer.h"



struct VertexBufferCacheHash {
    std::uint64_t operator()(const std::pair<IAsset*, IAsset*>& p) const {
        return (static_cast<uint64_t>(p.first->getId())) << 32 |
            static_cast<uint64_t>(p.second->getId());
    }
    size_t operator()(const std::pair<MeshAsset*, Shader*>& p) const {
        size_t h1 = std::hash<MeshAsset*>{}(p.first);
        size_t h2 = std::hash<Shader*>{}(p.second);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};


class VertexBufferCache
{
public:
    VertexBufferCache(ID3D11Device* device);

    struct Buffer
    {
        IndexBuffer iBuffer;
        VertexBuffer vBuffer;
        UINT vCount=0;
    };


    Buffer* addBuffer(MeshAsset* mesh, Shader* shader);

    Buffer* getBuffer(MeshAsset* mesh, Shader* shader);

private:
    ID3D11Device* m_device;
    std::unordered_map <
        std::pair<MeshAsset*, Shader*>,
        Buffer,
        VertexBufferCacheHash
    > cacheMap = {};

};


