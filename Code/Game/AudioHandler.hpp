#pragma once

#include "Game/AudioProperties.hpp"
#include "Game/Game.hpp"
#include "Game/UIGameHandlerID.hpp"
#include "Engine/Audio/AudioSystem.hpp"

class Game;

class AudioHandler
{
public:
	AudioHandler() = default;
	AudioHandler(Game* owner, AudioProperties* audioProperties);
	~AudioHandler();

	void StartDefaultAudio();

	void PauseMusic();
	void ResumeMusic();

	void ChangeAudioState(UIGameHandlerID id);
	
	void ResetAllAudio();
	void ChangeMusicVolume(float volumeAmount = 1.f);
	void ChangeSoundEffectVolume(float volumeAmount = 1.f);

private:
	Game* m_owner = nullptr;
	AudioProperties* m_audioProperties = nullptr;
	
	float m_soundVolume = 1.f;

	SoundPlaybackID m_musicPlayback = MISSING_SOUND_ID;
	SoundPlaybackID m_soundEffectPlayback = MISSING_SOUND_ID;

	float m_songTimer = 0.f;
};