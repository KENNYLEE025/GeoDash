#include "Game/AudioProperties.hpp"

#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"

//-----------------------------------------------------------------------------------------------
std::map<MusicID, AudioProperties*> AudioProperties::s_musicDefinitions;
std::map<SFX_ID, AudioProperties*> AudioProperties::s_soundEffectDefinitions;

//-----------------------------------------------------------------------------------------------
AudioProperties::AudioProperties(XmlElement const& element, AudioType audioType)
{
	std::string audioName = ParseXmlAttribute(element, "name", "");
	m_audioFilePath = ParseXmlAttribute(element, "audioLocation", "");

	m_soundID = g_engine->m_audio->CreateOrGetSound(m_audioFilePath);
	if (m_soundID == MISSING_SOUND_ID)
	{
		ERROR_RECOVERABLE(Stringf("Could not load audio [%s] from path [%s]", audioName.c_str(), m_audioFilePath.c_str()));
	}

	if (audioType == MUSIC)
	{
		m_musicID = GetMusicIDByName(audioName);
		GUARANTEE_OR_DIE(m_musicID != NO_MUSIC, Stringf("Unknown music name [%s]", audioName.c_str()));
	}
	else
	{
		m_sfxID = GetSFXIDByName(audioName);
		GUARANTEE_OR_DIE(m_sfxID!= NO_MUSIC, Stringf("Unknown sound effect name [%s]", audioName.c_str()));
	}
}

//-----------------------------------------------------------------------------------------------
AudioProperties::~AudioProperties()
{
}


//-----------------------------------------------------------------------------------------------
MusicID AudioProperties::GetMusicIDByName(std::string const& name)
{
	if (name == "Menu")		return MAIN_MENU;
	if (name == "LevelOne")	return LEVEL_ONE;
	if (name == "LevelTwo")	return LEVEL_TWO;
	if (name == "LevelThree")	return LEVEL_THREE;

	return NO_MUSIC;
}

//-----------------------------------------------------------------------------------------------
SFX_ID AudioProperties::GetSFXIDByName(std::string const& name)
{
	if (name == "Play")			return START;
	if (name == "Quit")			return QUIT;
	if (name == "Explode")		return CRASH;
	if (name == "Win")			return COMPLETE;

	return NO_SFX;
}

//-----------------------------------------------------------------------------------------------
void AudioProperties::InitializeAudioProperties(char const* xmlFilePath)
{
	XmlDocument doc;
	doc.LoadFile(xmlFilePath);

	XmlElement const* root = doc.RootElement();
	GUARANTEE_OR_DIE(root != nullptr, "Unable to load AudioProperties");

	XmlElement const* element = root->FirstChildElement("MusicBGM");
	while (element)
	{
		XmlElement const* musicElement = element->FirstChildElement("Music");
		while (musicElement)
		{
			AudioProperties* definition = new AudioProperties(*musicElement, MUSIC);
			s_musicDefinitions[definition->m_musicID] = definition;
			musicElement = musicElement->NextSiblingElement("Music");
		}
		element = element->NextSiblingElement("MusicBGM");
	}

	element = root->FirstChildElement("SoundFX");
	while (element)
	{
		XmlElement const* sfxElement = element->FirstChildElement("SFX");
		while (sfxElement)
		{
			AudioProperties* definition = new AudioProperties(*sfxElement, SFX);
			s_soundEffectDefinitions[definition->m_sfxID] = definition;
			sfxElement = sfxElement->NextSiblingElement("SFX");
		}
		element = element->NextSiblingElement("SoundFX");
	}

	g_engine->m_console->AddLine("[GeoDash] All sounds loaded", DevConsole::COLOR_INFO_MINOR);
}

//-----------------------------------------------------------------------------------------------
void AudioProperties::ShutdownAudioProperties()
{
	for (auto& musicDefinition : s_musicDefinitions)
	{
		delete musicDefinition.second;
		musicDefinition.second = nullptr;
	}

	s_musicDefinitions.clear();

	for (auto& soundEffectDefinition : s_soundEffectDefinitions)
	{
		delete soundEffectDefinition.second;
		soundEffectDefinition.second = nullptr;
	}

	s_soundEffectDefinitions.clear();
}

//-----------------------------------------------------------------------------------------------
AudioProperties const* AudioProperties::GetMusicDefinition(MusicID musicID)
{
	auto definitionIterator = s_musicDefinitions.find(musicID);

	if (definitionIterator == s_musicDefinitions.end())
	{
		ERROR_RECOVERABLE(Stringf("Could not find music definition with ID [%i]", musicID));
		return nullptr;
	}

	return definitionIterator->second;
}

//-----------------------------------------------------------------------------------------------
AudioProperties const* AudioProperties::GetSoundEffectDefinition(SFX_ID soundEffectID)
{
	auto definitionIterator =
		s_soundEffectDefinitions.find(soundEffectID);

	if (definitionIterator == s_soundEffectDefinitions.end())
	{
		ERROR_RECOVERABLE(Stringf("Could not find sound-effect definition with ID [%i]", soundEffectID));
		return nullptr;
	}

	return definitionIterator->second;
}
