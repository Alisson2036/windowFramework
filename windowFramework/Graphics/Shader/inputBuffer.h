#pragma once
#include <vector>
#include <string>
#include <memory>
#include <map>
#include "..\Bindables\vertexBuffer.h"

// Classe para armazenar e gerenciar um buffer de dados que
// contém dados de tipos dinâmicos definidos em runtime,
// que serão enviados para a GPU.
class inputBuffer
{
public:
	//apaga os construtores que nao quer ter
	inputBuffer(inputBuffer&) = delete;
	void operator=(inputBuffer&) = delete;

	//estrutura para o input, fornece o nome de cada setor
	//e seu tamanho em bytes
	struct type
	{
		std::string type;
		unsigned char size;
	};

	//construtores padroes
	inputBuffer() = default;
	inputBuffer(const std::vector<type>& types);
	void create(const std::vector<type>& types);
	
	//getters
	std::unique_ptr<unsigned char*> data();
	std::vector<char> getElement(const int index, const std::string type) const;
	bool containsType(const std::string type) const;
	UINT getElementCount() const;
	size_t getSizeBytes() const;

	//reserva mais espaço, sem nenhuma informação
	void reserve(size_t dataSize);

	//setters
	void set(const void* data, int index, const std::string type);
	void setArray(const void* data, UINT elementCount, std::string type);
	void setLast(const void* data, const std::string type);

	void createVertexBuffer(ID3D11Device* device, VertexBuffer& vb);



private:
	bool initialized = false;

	//array para armazenar todos os dados
	std::vector<unsigned char> buffer;

	//mapeia o nome do setor e seu tamanho e offset
	struct typeInfo { unsigned char size; UINT offset; };
	std::map<std::string, typeInfo> typeToOffset;

	UINT elementSize;

};