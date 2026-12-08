#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <filesystem>
#include "IAsset.h"
#include "..\Resources\objLoader.h"
#include "..\Graphics\Shader\inputBuffer.h"

class MeshAsset : public IAsset
{
public:
    MeshAsset();
    MeshAsset(const std::filesystem::path& path);

    void Load() override;
    void Unload() override;
    bool IsLoaded() const override;
    const std::filesystem::path& GetFilePath() const;
    const std::string& GetFileName() const;

    /**
     * Preenche o inputBuffer fornecido com os dados do asset.
     * @param[out] out inputBuffer a ser preenchido com os dados do asset.
     */
    void getData(inputBuffer* out);

    vec3 getCenter();
    vec3 getExtents();

    const std::vector<UINT>& getIndices();

    /**
     * Carrega dados manualmente para uma semântica específica do shader.
     * @tparam T Tipo do dado (ex: vec3, vec2, color)
     * @param semanticName Nome da semântica do shader (ex: "POSITION", "COLOR", "TEXCOORD")
     * @param data Vetor de dados a ser carregado
     */
    template<typename T>
    void manualLoad(const std::string& semanticName, const std::vector<T>& data)
    {
        meshData[semanticName].stride = static_cast<char>(sizeof(T));
        meshData[semanticName].buffer.resize(data.size() * sizeof(T));
        // Cópia dos dados.
        std::memcpy(meshData[semanticName].buffer.data(), data.data(), data.size() * sizeof(T));
        // Atualiza quantidade de vértices.
        if(vCount < data.size())
            vCount = data.size();
        loaded = true;
        // Impede que o arquivo seja recarregado incorretamente.
        fileName.clear();
        filePath.clear();

        // Getting center and extents from manual load
        if constexpr (std::is_same_v<T, vec3>)
        {
            if (semanticName == "Position" && !data.empty())
            {
                vec3 minB = data[0];
                vec3 maxB = data[0];
                for (const vec3& p : data)
                {
                    if (p.x < minB.x) minB.x = p.x;
                    if (p.y < minB.y) minB.y = p.y;
                    if (p.z < minB.z) minB.z = p.z;
                    if (p.x > maxB.x) maxB.x = p.x;
                    if (p.y > maxB.y) maxB.y = p.y;
                    if (p.z > maxB.z) maxB.z = p.z;
                }
                m_center = (maxB + minB) / 2.0f;
                m_extents = (maxB - minB) / 2.0f;
            }
        }
    }
    
    void manualLoadIndices(const std::vector<UINT>& indexArray);
    void manualLoadIndices(const std::vector<UINT>&& indexArray);

private:
    struct data
    {
        char stride;
        std::vector<char> buffer;
    };

    std::filesystem::path filePath; // Caminho do arquivo
    std::string fileName;           // Nome do arquivo
    bool loaded = false;            // Indica se o asset está carregado

    vec3 m_center{0.f, 0.f, 0.f};
    vec3 m_extents{ 0.f, 0.f, 0.f };

    std::unordered_map<std::string, data> meshData; // Dados do mesh
    size_t vCount = 0u;                             // Quantidade total de vertices

    std::vector<UINT> indices;                      // Armazenas indices
};