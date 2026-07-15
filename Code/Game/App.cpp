#include "Game/App.hpp"

#include "Game/Game.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Time.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/MathUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/FileUtils.hpp"

#include <vector>
#include <string>

//-------------------------------------------------------------------------
App*					g_app = nullptr;
RandomNumberGenerator*	g_rng = new RandomNumberGenerator;
bool					g_debugDraw = false;

//-------------------------------------------------------------------------
App::App()
{
	EngineConfig config;
	config.m_windowConfig.m_clientAspect = 2.f;
	config.m_windowConfig.m_windowTitle = "GeoDash";
	config.m_imguiConfig.m_isEnabled = true;

	g_engine = new Engine(config);
	m_game = new Game();

	SubscribeEventCallbackFunction("quit", App::OnEventQuit);
	AddTextToDevConsole();

	TestNewFunction();
}

//-------------------------------------------------------------------------
App::~App()
{
	delete m_game;
	m_game = nullptr;

	if (g_engine)	delete g_engine;
	g_engine = nullptr;
}

//-------------------------------------------------------------------------
void App::AddTextToDevConsole()
{
	g_engine->m_console->AddLine("Type help for a list of commands", g_engine->m_console->COLOR_INFO_MINOR);
	g_engine->m_console->AddLine("WHITEBOX CONTROLS", g_engine->m_console->COLOR_INFO_MAJOR);
	g_engine->m_console->AddLine("A/D - Move Left/Right", g_engine->m_console->COLOR_INFO_MINOR);
	g_engine->m_console->AddLine("SPACE - Jump", g_engine->m_console->COLOR_INFO_MINOR);
	g_engine->m_console->AddLine("ESC - Pause / Go Back", g_engine->m_console->COLOR_INFO_MINOR);
	EventArgs args;
	g_engine->m_events->FireEvent("help", args);
}

//-------------------------------------------------------------------------
bool App::OnEventQuit(EventArgs& args)
{
	UNUSED(args);
	if (g_app != nullptr)
	{
		g_app->SetIsQuitting();
	}
	return true;
}

//-------------------------------------------------------------------------
void App::SetIsQuitting()
{
	m_isQuitting = true;
}

//-------------------------------------------------------------------------
void App::RunFrame()
{
	float timeNow = (float)GetCurrentTimeSeconds();
	float deltaSeconds = timeNow - m_timeLastFrame;
	deltaSeconds = GetClamped(deltaSeconds, timeNow - m_timeLastFrame, 0.1f);
	m_timeLastFrame = timeNow;

	if (m_isPaused)
	{
		deltaSeconds = 0.f;	
	}

	if (m_isSlowMo)
	{ 
		deltaSeconds *= 0.1f;		
	}

	if (m_pauseAfterNextUpdate)
	{
		m_isPaused = true;
		m_pauseAfterNextUpdate = false;
	}
	
	g_engine->BeginFrame();
	Update();
	Render();
	g_engine->EndFrame();
}

//-------------------------------------------------------------------------
bool App::IsQuitting() const
{
	return m_isQuitting;
}

//-------------------------------------------------------------------------
void App::Update()
{
	if (g_engine->m_console->GetMode() != HIDDEN)
	{
		return;
	}

	UpdateInputFromKeyboard();
	m_game->Update();
}

//-------------------------------------------------------------------------
void App::Render() const
{
	g_engine->m_renderer->ClearScreen(Rgba8::BLACK);
	m_game->Render();

	if (g_engine->m_console)
	{
		AABB2 screenBounds(Vec2(0.f, 0.f), Vec2(SCREEN_SIZE_X, SCREEN_SIZE_Y));
		g_engine->m_console->Render(screenBounds);
		g_engine->m_renderer->BindTexture(nullptr);
	}
}

//-------------------------------------------------------------------------
void App::TestNewFunction()
{
	std::vector<uint8_t> t;
	std::string n = "Data/TestFile.txt";
	FileUtils f;
	int x = f.FileReadToBuffer(t, n);
	x;
 }

//-------------------------------------------------------------------------
void App::UpdateInputFromKeyboard()
{
	m_isSlowMo = g_engine->m_input->isKeyDown('T');

	if (g_engine->m_input->wasKeyJustPressed('P'))			
	{
		m_isPaused = !m_isPaused;
	}
	if (g_engine->m_input->wasKeyJustPressed('O'))			
	{ 
		m_isPaused = false;
		m_pauseAfterNextUpdate = true;
	}
	if (g_engine->m_input->wasKeyJustPressed(119))			
	{
		delete m_game;
		m_game = nullptr;
		m_game = new Game();
	}
}