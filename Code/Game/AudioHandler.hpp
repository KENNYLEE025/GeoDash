#pragma once

#include "Game/AudioProperties.hpp"
#include "Game/Game.hpp"
#include "Game/LevelProperties.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Audio/AudioSystem.hpp"

class Game;

//-----------------------------------------------------------------------------------------------
class AudioHandler
{
public:
	AudioHandler() = default;
	AudioHandler(Game* owner);
	~AudioHandler();

	void StartDefaultAudio();

	void PlayMusic(MusicID musicID, bool restartMusic = false);
	void PlayLevelMusic(LevelProperties const* levelProperties, bool restartMusic = false);
	void StopMusic();

	void PlaySoundEffect(SFX_ID soundEffectID);

	void PauseMusic();
	void ResumeMusic();

	void ChangeAudioState(UIGameHandlerID gameStateID);
	void ResetAllAudio();

	void ChangeMusicVolume(float volumeAmount = 1.f);
	void ChangeSoundEffectVolume(float volumeAmount = 1.f);

	void OnEvent_PlayerCrash();
	void OnEvent_PlayerComplete();

public:
	Game* m_owner = nullptr;
	
	float m_musicVolume = 1.f;
	float m_soundEffectVolume = 1.f;

private:
	MusicID m_currentMusicID = NO_MUSIC;

	SoundPlaybackID m_musicPlayback = MISSING_SOUND_ID;
	SoundPlaybackID m_soundEffectPlayback = MISSING_SOUND_ID;

	float m_songTimer = 0.f;
};