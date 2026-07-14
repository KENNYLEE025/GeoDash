#include "Game/AudioHandler.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Math/MathUtils.hpp"

//-----------------------------------------------------------------------------------------------
AudioHandler::AudioHandler(Game* owner)
	: m_owner(owner)
{
	GUARANTEE_OR_DIE(owner, "Game was null");
}

//-----------------------------------------------------------------------------------------------
AudioHandler::~AudioHandler()
{
	ResetAllAudio();
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::StartDefaultAudio()
{
	PlayMusic(MAIN_MENU_MUSIC);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::PlayMusic(MusicID musicID, bool restartMusic)
{
	if (musicID == NO_MUSIC)
	{
		StopMusic();
		return;
	}

	if (m_currentMusicID == musicID && m_musicPlayback != MISSING_SOUND_ID && !restartMusic)
	{
		return;
	}

	AudioProperties const* musicDefinition = AudioProperties::GetMusicDefinition(musicID);
	if (!musicDefinition)	return;

	if (musicDefinition->m_soundID == MISSING_SOUND_ID)
	{
		ERROR_RECOVERABLE("Music definition contained an invalid SoundID");
		return;
	}

	StopMusic();

	bool isLooped = true;
	m_musicPlayback = g_engine->m_audio->StartSound(musicDefinition->m_soundID, isLooped, m_musicVolume);
	m_currentMusicID = musicID;
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::PlayLevelMusic(LevelProperties const* levelProperties, bool restartMusic)
{
	if (!levelProperties)
	{
		ERROR_RECOVERABLE("PlayLevelMusic() must have a LevelProperties reference. Defaulting to no music");
		StopMusic();
		return;
	}

	MusicID musicID = levelProperties->m_musicID;
	PlayMusic(musicID, restartMusic);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::StopMusic()
{
	if (m_musicPlayback != MISSING_SOUND_ID)
	{
		g_engine->m_audio->StopSound(m_musicPlayback);
	}
	m_musicPlayback = MISSING_SOUND_ID;
	m_currentMusicID = NO_MUSIC;
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::PlaySoundEffect(SFX_ID soundEffectID)
{
	if (soundEffectID == NO_SFX)	return;

	AudioProperties const* soundEffectDefinition = AudioProperties::GetSoundEffectDefinition(soundEffectID);
	if (!soundEffectDefinition)	return;

	if (soundEffectDefinition->m_soundID == MISSING_SOUND_ID)
	{
		ERROR_RECOVERABLE("Sound - effect definition contained an invalid SoundID");
		return;
	}

	bool isLooped = false;
	m_soundEffectPlayback = g_engine->m_audio->StartSound(soundEffectDefinition->m_soundID, isLooped, m_soundEffectVolume);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::PauseMusic()
{
	if (m_musicPlayback == MISSING_SOUND_ID)	return;
	g_engine->m_audio->SetSoundPlaybackSpeed(m_musicPlayback, 0.f);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::ResumeMusic()
{
	if (m_musicPlayback == MISSING_SOUND_ID)	return;
	g_engine->m_audio->SetSoundPlaybackSpeed(m_musicPlayback, 1.f);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::ChangeAudioState(UIGameHandlerID gameStateID)
{
	int activeLevelIndex = (int)m_owner->m_levelSelection;
	switch (gameStateID)
	{
		case UIGameHandlerID::MAIN_MENU:
		case UIGameHandlerID::LEVEL_SELECT:
			PlayMusic(MAIN_MENU_MUSIC);
			break;

		case UIGameHandlerID::PLAYING_LEVEL:
			if (m_owner && m_owner->m_levelHandler[activeLevelIndex])
			{
				LevelProperties const* levelProperties = m_owner->m_levelHandler[activeLevelIndex]->m_levelProperties;
				MusicID levelMusicID = levelProperties ? levelProperties->m_musicID : NO_MUSIC;

				if (m_currentMusicID == levelMusicID && m_musicPlayback != MISSING_SOUND_ID)
				{
					ResumeMusic();
				}
				else
				{
					PlayLevelMusic(levelProperties);
				}
			}
			else
			{
				StopMusic();
			}
			break;

		case UIGameHandlerID::PAUSED_MENU:
			PauseMusic();
			break;

		case UIGameHandlerID::LEVEL_COMPLETE:
		case UIGameHandlerID::LEVEL_CRASH:
			StopMusic();
			break;

		default:
			break;
	}
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::ResetAllAudio()
{
	StopMusic();

	if (m_soundEffectPlayback != MISSING_SOUND_ID)
	{
		g_engine->m_audio->StopSound(m_soundEffectPlayback);
		m_soundEffectPlayback = MISSING_SOUND_ID;
	}
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::ChangeMusicVolume(float volumeAmount)
{
	m_musicVolume = GetClampedZeroToOne(volumeAmount);

	if (m_musicPlayback != MISSING_SOUND_ID)
	{
		g_engine->m_audio->SetSoundPlaybackVolume(m_musicPlayback, m_musicVolume);
	}
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::ChangeSoundEffectVolume(float volumeAmount)
{
	m_soundEffectVolume = GetClampedZeroToOne(volumeAmount);

	if (m_soundEffectPlayback != MISSING_SOUND_ID)
	{
		g_engine->m_audio->SetSoundPlaybackVolume(m_soundEffectPlayback, m_soundEffectVolume);
	}
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::OnEvent_PlayerCrash()
{
	StopMusic();
	PlaySoundEffect(CRASH);
}

//-----------------------------------------------------------------------------------------------
void AudioHandler::OnEvent_PlayerComplete()
{
	StopMusic();
	PlaySoundEffect(COMPLETE);
}