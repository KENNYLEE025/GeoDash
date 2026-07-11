#pragma once

#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/XmlUtils.hpp"

#include <map>

using MusicID = int;

constexpr MusicID NO_MUSIC = -1;
constexpr MusicID MAIN_MENU_MUSIC = -2;
constexpr MusicID FIRST_LEVEL_MUSIC_ID = 0;

//-----------------------------------------------------------------------------------------------
enum SFX_ID
{
	NO_SFX = -1,
	START,
	COMPLETE,
	CRASH,
	QUIT
};

//-----------------------------------------------------------------------------------------------
enum AudioType
{
	MUSIC,
	SFX
};

//-----------------------------------------------------------------------------------------------
class AudioProperties
{
public:
	AudioProperties() = default;
	AudioProperties(XmlElement const& element, AudioType audioType);
	~AudioProperties();

public:
	static void InitializeAudioProperties(char const* xmlFilePath);
	static void ShutdownAudioProperties();
	
	static AudioProperties const* GetMusicDefinition(MusicID musicID);
	static AudioProperties const* GetSoundEffectDefinition(SFX_ID soundEffectID);

	static SFX_ID GetSFXIDByName(std::string const& name);

public:
	MusicID m_musicID;
	SFX_ID m_sfxID;

	SoundID m_soundID = MISSING_SOUND_ID;	// Universal ID for sound ID
	std::string m_audioFilePath;

private:
	static std::map<MusicID, AudioProperties*>	s_musicDefinitions;
	static std::map<SFX_ID, AudioProperties*>	s_soundEffectDefinitions;
};