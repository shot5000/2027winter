#include <algorithm>
#include <cmath>
#include <DxLib.h>
#include "AudioManager.h"

AudioManager* AudioManager::instance_ = nullptr;

AudioManager::AudioManager(void)
{
	volumeBGM_ = DEFAULT_VOLUME;
	volumeSE_ = DEFAULT_VOLUME;
}

AudioManager::~AudioManager(void)
{
	// âπÇÃÉnÉìÉhÉãÇÕ ResourceManager Ç™ä«óùÇµÇƒÇ¢ÇÈÇÃÇ≈ÅAÇ±Ç±Ç≈ÇÕè¡Ç≥Ç»Ç¢
	soundMap_.clear();
}

void AudioManager::CreateInstance(void)
{
	if (instance_ == nullptr)
	{
		instance_ = new AudioManager();
	}
}

AudioManager& AudioManager::GetInstance(void)
{
	return *instance_;
}

void AudioManager::DeleteInstance(void)
{
	if (instance_ != nullptr)
	{
		delete instance_;
		instance_ = nullptr;
	}
}

void AudioManager::Register(ResourceManager::SRC src)
{
	// ì«Ç›çûÇﬁ(ìoò^Ç≥ÇÍÇƒÇ¢Ç»Ç¢î‘çÜÇÕÅAÉ_É~Å[Ç™ï‘ÇÈ)
	const Resource& res_ = ResourceManager::GetInstance().Load(src);

	// âπà»äOÇÕìoò^ÇµÇ»Ç¢
	if (res_.type_ != Resource::TYPE::MUSIC && res_.type_ != Resource::TYPE::SE)
	{
		return;
	}

	SOUND_DATA data_ = {};
	data_.handle_ = res_.handleId_;
	data_.type_ = res_.type_;
	data_.volMult_ = res_.volumeMult_;
	data_.playType_ = res_.playType_;
	data_.isBgmGroup_ = (res_.type_ == Resource::TYPE::MUSIC)
		|| src == ResourceManager::SRC::WIND_A
		|| src == ResourceManager::SRC::WIND_B;

	// ìoò^Ç∑ÇÈÇ∆Ç´Ç…ÅAç°ÇÃê›íËâπó ÇîΩâfÇ∑ÇÈ
	float volume_ = data_.isBgmGroup_ ? volumeBGM_ : volumeSE_;
	ChangeVolumeSoundMem(ToDxVolume(volume_, data_.volMult_), data_.handle_);

	soundMap_[src] = data_;
}

void AudioManager::RegisterAll(void)
{
	soundMap_.clear();

	// âπÇÃî‘çÜÇÃîÕàÕÇèáÇ…ì«Ç›çûÇÒÇ≈ÅAâπÇæÇØìoò^Ç∑ÇÈ
	for (int id_ = SOUND_ID_FIRST; id_ <= SOUND_ID_LAST; id_++)
	{
		Register(static_cast<ResourceManager::SRC>(id_));
	}
}

void AudioManager::Play(ResourceManager::SRC src, bool playFromTop)
{
	auto it_ = soundMap_.find(src);
	if (it_ == soundMap_.end())
	{
		return;
	}

	const SOUND_DATA& data_ = it_->second;
	int topFlag_ = playFromTop ? TRUE : FALSE;

	switch (data_.type_)
	{
	case Resource::TYPE::MUSIC:
		// BGMÇÕÅAçƒê∂íÜÇ»ÇÁèdÇÀÇƒñ¬ÇÁÇ≥Ç»Ç¢
		if (CheckSoundMem(data_.handle_) == 0)
		{
			PlaySoundMem(data_.handle_, data_.playType_, topFlag_);
		}
		break;
	case Resource::TYPE::SE:
		PlaySoundMem(data_.handle_, data_.playType_);
		break;
	}
}

void AudioManager::Stop(ResourceManager::SRC src)
{
	auto it_ = soundMap_.find(src);
	if (it_ == soundMap_.end())
	{
		return;
	}

	if (CheckSoundMem(it_->second.handle_) == 1)
	{
		StopSoundMem(it_->second.handle_);
	}
}

bool AudioManager::IsPlaying(ResourceManager::SRC src) const
{
	auto it_ = soundMap_.find(src);
	if (it_ == soundMap_.end())
	{
		return false;
	}
	return CheckSoundMem(it_->second.handle_) == 1;
}

float AudioManager::GetBGMVolume(void) const
{
	return volumeBGM_;
}

void AudioManager::SetSEVolume(float value)
{
	volumeSE_ = (std::min)((std::max)(value, MIN_VOLUME), MAX_VOLUME);
	ApplySEVolume();
}

float AudioManager::GetSEVolume(void) const
{
	return volumeSE_;
}

void AudioManager::SetBGMVolume(float value)
{
	volumeBGM_ = (std::min)((std::max)(value, MIN_VOLUME), MAX_VOLUME);
	ApplyBGMVolume();
}

int AudioManager::GetBGMVolumeLevel(void) const
{
	return ValueToLevel(volumeBGM_);
}

void AudioManager::SetBGMVolumeLevel(int level)
{
	SetBGMVolume(LevelToValue(level));
}

int AudioManager::GetSEVolumeLevel(void) const
{
	return ValueToLevel(volumeSE_);
}

void AudioManager::SetSEVolumeLevel(int level)
{
	SetSEVolume(LevelToValue(level));
}

void AudioManager::ResetVolume(void)
{
	SetBGMVolume(DEFAULT_VOLUME);
	SetSEVolume(DEFAULT_VOLUME);
}

int AudioManager::ToDxVolume(float volume, float volMult) const
{
	return static_cast<int>(MAX_DX_VOLUME * volume * volMult);
}

void AudioManager::ApplyBGMVolume(void)
{
	for (auto& pair_ : soundMap_)
	{
		const SOUND_DATA& data_ = pair_.second;
		if (data_.isBgmGroup_)
		{
			ChangeVolumeSoundMem(ToDxVolume(volumeBGM_, data_.volMult_), data_.handle_);
		}
	}
}

void AudioManager::ApplySEVolume(void)
{
	for (auto& pair_ : soundMap_)
	{
		const SOUND_DATA& data_ = pair_.second;
		if (!data_.isBgmGroup_)
		{
			ChangeVolumeSoundMem(ToDxVolume(volumeSE_, data_.volMult_), data_.handle_);
		}
	}
}

int AudioManager::ValueToLevel(float value) const
{
	return static_cast<int>(std::lround(value / VOLUME_LEVEL_STEP));
}

float AudioManager::LevelToValue(int level) const
{
	int clamped_ = (std::min)((std::max)(level, 0), MAX_VOLUME_LEVEL);
	return clamped_ * VOLUME_LEVEL_STEP;
}