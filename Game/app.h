#pragma once
#include "Engine.h"
#include "Core\exception.h"
#include "Utils\timer.h"
#include "Graphics\Bindables\renderTarget.h"
#include "Graphics\Bindables\depthStencil.h"

#include "Assets\AssetManager.h"
#include <Assets\AssetLoader.h>
#include "Assets\MeshAsset.h"
#include "Assets\ShaderAsset.h"
#include "Assets\TextureAsset.h"
#include "Assets\MaterialAsset.h"

#include "Graphics\Camera.h"
#include "Graphics\light.h"

#include "Graphics\Bindables\texture.h"

#include <thirdparty\imgui\imgui.h>

#include "Physics\physicsDomain.h"
#include "Physics\physicsObject.h"

#include "Graphics\Shader\ShaderCompiler.h"
#include "Graphics\RenderPass\ForwardRender.h"
#include "Graphics\RenderPass\ShadowPass.h"
#include "Graphics\RenderPass\BlitPass.h"
#include "Graphics\RenderPass\GBufferPass.h"
#include "Graphics\RenderPass\LightingPass.h"

#include "ECS\Registry.h"
#include "Scene\ComponentFactory.h"


struct timerStruct {
	double time;
	double padding;
};

class App
{
public:
	App();
	App(App&) = delete;
	App operator=(App&) = delete;

	void start();

private:

	void input();
	void logic();
	void draw();


private:
	Pipeline* pipeline;
	Camera cam;
	Camera lightCam;

	Texture solidWhiteTex;

	float a = 8.0f;
	float frameTime;
	float FPS;

	Engine eng;
	Timer timeSinceCreation;


	Shader colorBlendShader;
	Shader texturedShader;
	Shader normalShader;
	Shader waterShader;
	Shader texturedInstancedShader;

	
	Entity cubeLight;

	//Object water;
	Entity water;

	ConstantPixelBuffer<timerStruct> timerBuffer;
	ConstantVertexBuffer<timerStruct> timerVertexBuffer;

	Image::font* fonte;

	//render target para a area 3d
	renderTarget target;
	depthStencil targetDS;
	vec2 resolution3d;

	// Render passes
	ForwardRenderPass forwardPass;
	ShadowMapPass shadowPass;
	BlitPass blitTarget;
	GBufferPass gBufferPass;
	LightingPass lightingPass;


	depthStencil shadowMap;

	Light light;//precisa ser inicializado depois do win se nao da erro

	//physics objects
	physicsDomain phyDomain;
	float physicsTime;
	std::vector<physicsObject*> phyObjs;
	int nBolas = 0;
	float cubesColliding = 0;

	AssetManager assetManager;

	// ECS stuff
	std::unique_ptr<ComponentFactory> factory;
};