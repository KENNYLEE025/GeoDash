#include "Game/AudioHandler.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
AudioHandler::AudioHandler(Game* owner, AudioProperties* audioProperties)
	: m_owner(owner)
	, m_audioProperties(audioProperties)
{
	GUARANTEE_OR_DIE(audioProperties, "Audio Properties was null");
}

//-----------------------------------------------------------------------------------------------
AudioHandler::~AudioHandler()
{
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::StartDefaultAudio()
{
	g_engine->m_audio->StopSound(m_musicPlayback);
	g_engine->m_audio->StopSound(m_soundEffectPlayback);
	m_musicPlayback = g_engine->m_audio->StartSound(m_audioProperties->GetMusicIDByName("Menu"));
}


