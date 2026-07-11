#pragma once

#include "Engine/Audio/AudioSystem.hpp"
#include "Engine/Core/XmlUtils.hpp"

#include <map>

//-----------------------------------------------------------------------------------------------
enum MusicID
{
	NO_MUSIC = -1,
	MAIN_MENU,
	LEVEL_ONE,
	LEVEL_TWO,
	LEVEL_THREE
};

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

	static MusicID GetMusicIDByName(std::string const& name);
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