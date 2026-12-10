#include "AudioManager.h"
#include "GameSound.h"
#include "../ResourceManager.h"

GameSound::GameSound(void)
{
}

GameSound::~GameSound(void)
{
}

void GameSound::Init(void)
{
	knockTimer_ = 0.0f;
	windTimer_ = RandRange(WIND_INTERVAL_MIN, WIND_INTERVAL_MAX);
	isInToilet_ = false;
	preTime_ = GetNowHiPerformanceCount();
}

void GameSound::Update(const VECTOR& playerPos, bool isChased, float chaseDist)
{
	float delta_ = CalcDelta();
	UpdateKnock(playerPos, delta_);
	UpdateWind(delta_);
	UpdateHeart(isChased, chaseDist);
}

void GameSound::Release(void)
{
	AudioManager::GetInstance().Stop(ResourceManager::SRC::HEART_SLOW);
	AudioManager::GetInstance().Stop(ResourceManager::SRC::HEART_FAST);
}

float GameSound::CalcDelta(void)
{
	LONGLONG nowTime_ = GetNowHiPerformanceCount();
	float delta_ = static_cast<float>(nowTime_ - preTime_) / MICRO_SEC_TO_SEC;
	preTime_ = nowTime_;

	// 長く止まった直後に一気に進まないよう上限をつける
	if (delta_ > DELTA_TIME_MAX)
	{
		delta_ = DELTA_TIME_MAX;
	}
	return delta_;
}

float GameSound::RandRange(float min, float max) const
{
	return min + (max - min) * GetRand(RAND_DIV) / RAND_DIV;
}

bool GameSound::IsInToilet(const VECTOR& pos) const
{
	return pos.x >= TOILET_X_MIN && pos.x <= TOILET_X_MAX
		&& pos.z >= TOILET_Z_MIN && pos.z <= TOILET_Z_MAX;
}

void GameSound::UpdateKnock(const VECTOR& playerPos, float delta)
{
	if (!IsInToilet(playerPos))
	{
		isInToilet_ = false;
		return;
	}

	// 入った瞬間に、最初のノックまでの時間を決める
	if (!isInToilet_)
	{
		isInToilet_ = true;
		knockTimer_ = RandRange(KNOCK_INTERVAL_MIN, KNOCK_INTERVAL_MAX);
	}

	knockTimer_ -= delta;
	if (knockTimer_ > 0.0f)
	{
		return;
	}

	// AかBをランダムに鳴らす
	ResourceManager::SRC src_ = ResourceManager::SRC::DOOR_KNOCK_A;
	if (GetRand(1) == 1)
	{
		src_ = ResourceManager::SRC::DOOR_KNOCK_B;
	}
	AudioManager::GetInstance().Play(src_);
	knockTimer_ = RandRange(KNOCK_INTERVAL_MIN, KNOCK_INTERVAL_MAX);
}

void GameSound::UpdateWind(float delta)
{
	windTimer_ -= delta;
	if (windTimer_ > 0.0f)
	{
		return;
	}

	ResourceManager::SRC src_ = ResourceManager::SRC::WIND_A;
	if (GetRand(1) == 1)
	{
		src_ = ResourceManager::SRC::WIND_B;
	}
	AudioManager::GetInstance().Play(src_);
	windTimer_ = RandRange(WIND_INTERVAL_MIN, WIND_INTERVAL_MAX);
}

void GameSound::UpdateHeart(bool isChased, float chaseDist)
{
	// 追われていなければ、どちらも止める
	if (!isChased)
	{
		Release();
		return;
	}

	// 近いほど速いハートにする
	bool isNear_ = chaseDist < HEART_NEAR_DIST;
	ResourceManager::SRC use_ = isNear_
		? ResourceManager::SRC::HEART_FAST : ResourceManager::SRC::HEART_SLOW;
	ResourceManager::SRC other_ = isNear_
		? ResourceManager::SRC::HEART_SLOW : ResourceManager::SRC::HEART_FAST;
	AudioManager& audio_ = AudioManager::GetInstance();
	audio_.Stop(other_);
	if (!audio_.IsPlaying(use_))
	{
		audio_.Play(use_);
	}
}