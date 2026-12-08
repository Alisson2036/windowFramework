#include "Engine.h"

Engine::Engine(UINT screenSizeX, UINT screenSizeY)
	:
	win(L"Game", &mouse, &keyboard, screenSizeX, screenSizeY),
	gfx(win.getWindowHandle(), screenSizeX, screenSizeY),
	imguiManager(
		win.getWindowHandle(),
		gfx.getDevice(),
		gfx.getDeviceContext()
	),
	pipeline(gfx.getDevice(), 
		gfx.getDeviceContext(), 
		gfx.getBackBuffer(),
		&vbCache,
		gfx.getBackDSBuffer(),		
		vec2((float)screenSizeX, (float)screenSizeY)
	),
	vbCache(gfx.getDevice()),
	renderSystem(&registry),
	inputProxy(&mouse, &keyboard),
	mouseControl(win.getWindowHandle(), &win.currentCursor)
{

	screenSize = vec2((float)screenSizeX, (float)screenSizeY);

	//inicia GDI
	Image::initialize();

	imguiManager.BeginFrame();


}
Engine::~Engine()
{
	Image::uninitialize();
}

bool Engine::update()
{
	bool a = win.update();

	imguiManager.EndFrame();

	gfx.flip();

	imguiManager.BeginFrame();

	return a;
}

vec2 Engine::getScreenSize()
{
	return screenSize;
}


CursorController& Engine::mouseController()
{
	return mouseControl;
}

InputProxy& Engine::input()
{
	return inputProxy;
}


Pipeline* Engine::getPipeline()
{
	return &pipeline;
}

Registry* Engine::getRegistry()
{
	return &registry;
}

RenderSystem* Engine::getRenderSystem()
{
	return &renderSystem;
}

VertexBufferCache* Engine::getVBCache()
{
	return &vbCache;
}

ID3D11Device* Engine::getDevice()
{
	return gfx.getDevice();
}

ID3D11DeviceContext* Engine::getDeviceContext()
{
	return gfx.getDeviceContext();
}

