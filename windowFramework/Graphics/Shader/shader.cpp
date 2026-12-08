#include "shader.h"

Shader::Shader(ID3D11Device* device, const wchar_t* vertexShader, const wchar_t* pixelShader)
{
	create(device, vertexShader, pixelShader);
}

void Shader::create(ID3D11Device* device, const wchar_t* vertexShader, const wchar_t* pixelShader)
{
	vs.create(device, vertexShader);

	ps.create(device, pixelShader);

	initializeInputInfo(device);

}
void Shader::create(ID3D11Device* device, Microsoft::WRL::ComPtr<ID3DBlob> vertexShader, Microsoft::WRL::ComPtr<ID3DBlob> pixelShader)
{
	vs.create(device, vertexShader);

	if(pixelShader)
		ps.create(device, pixelShader);

	initializeInputInfo(device);
}
void Shader::bind(ID3D11DeviceContext* context)
{

	if (vs.isInitialized()) vs.bind(context);

	if (ps.isInitialized()) ps.bind(context);
	else context->PSSetShader(nullptr, nullptr, 0);

	if (il.isInitialized()) il.bind(context);

}
void Shader::bindVSOnly(ID3D11DeviceContext* context)
{
	if (vs.isInitialized()) vs.bind(context);
	context->PSSetShader(nullptr, nullptr, 0);
	if (il.isInitialized()) il.bind(context);
}
bool Shader::isInitialized()
{
	return initialized;
}

bool Shader::psInitialized()
{
	return ps.isInitialized();
}

bool Shader::hasPerInstanceData()
{
	return hasInstancedData;
}

void Shader::initializeInputInfo(ID3D11Device* device)
{
	std::vector<D3D11_INPUT_ELEMENT_DESC> desc;
	ShaderDesc sd(vs.getBlob());

	//checando os semantic names do vertex shader e criando o input layout correto
	//e o array inputParams para ser usado pelo inputBuffer

	try
	{
		for (std::string& semantic : sd.inputParams)
		{
			format current = layouts.at(semantic);

			if (current.perVertex)
				inputParams.push_back({ semantic, current.size });
			else
				hasInstancedData = true;

			desc.push_back({
				semantic.c_str(),
				0,
				current.format,
				current.perVertex ? 0u : 1u,
				current.perVertex ? D3D11_APPEND_ALIGNED_ELEMENT : 0u,
				current.perVertex ? D3D11_INPUT_PER_VERTEX_DATA : D3D11_INPUT_PER_INSTANCE_DATA,
				current.perVertex ? 0u : 1u
			});
		}
	} catch (...)
	{
		_throwMsg("Shader input semantic name doesn't match any input type");
	}


	//CRIA INPUT LAYOUT
	il.create(device, &vs, desc, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	initialized = true;
}
