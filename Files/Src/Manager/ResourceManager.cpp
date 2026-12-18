#include <DxLib.h>
#include <algorithm>
#include "ResourceManager.h"

ResourceManager* ResourceManager::instance_ = nullptr;

ResourceManager::ResourceManager(void)
{
}

ResourceManager::~ResourceManager(void)
{
}

void ResourceManager::CreateInstance(void)
{
	if (instance_ == nullptr)
	{
		instance_ = new ResourceManager();
	}
}

ResourceManager& ResourceManager::GetInstance(void)
{
	return *instance_;
}

void ResourceManager::DeleteInstance(void)
{
	if (instance_ == nullptr)
	{
		return;
	}

	instance_->Release();
	instance_->resourcesMap_.clear();

	delete instance_;
	instance_ = nullptr;
}

void ResourceManager::Init(void)
{
	// ステージ
	resourcesMap_.emplace(SRC::STAGE,
		std::make_unique<Resource>(Resource::TYPE::MODEL, "Stage/Stage.mv1"));

	// エネミー
	resourcesMap_.emplace(SRC::GHOST,
		std::make_unique<Resource>(Resource::TYPE::MODEL, "Enemy/Rat.mv1"));

	// アイテム
	resourcesMap_.emplace(SRC::MOP,
		std::make_unique<Resource>(Resource::TYPE::IMAGE, "Item/Mop.png"));

	// 汚れ
	resourcesMap_.emplace(SRC::DIRT,
		std::make_unique<Resource>(Resource::TYPE::IMAGE, "Dirt.png"));

	// BGM


	// SE(ファイル名、音量の倍率、ループするか)
	resourcesMap_.emplace(SRC::DOOR_KNOCK_A,
		std::make_unique<Resource>(Resource::TYPE::SE, "DoorKnockA.mp3", 0.8f, false));
	resourcesMap_.emplace(SRC::DOOR_KNOCK_B,
		std::make_unique<Resource>(Resource::TYPE::SE, "DoorKnockB.mp3", 0.8f, false));
	resourcesMap_.emplace(SRC::ENEMY_DEAD,
		std::make_unique<Resource>(Resource::TYPE::SE, "EnemyDead.mp3", 0.7f, false));
	resourcesMap_.emplace(SRC::VACUUM,
		std::make_unique<Resource>(Resource::TYPE::SE, "Vacuum.mp3", 0.6f, true));
	resourcesMap_.emplace(SRC::WALK,
		std::make_unique<Resource>(Resource::TYPE::SE, "Walk.mp3", 0.4f, true));
	resourcesMap_.emplace(SRC::DUSH,
		std::make_unique<Resource>(Resource::TYPE::SE, "Dush.mp3", 0.4f, true));
	resourcesMap_.emplace(SRC::HEART_SLOW,
		std::make_unique<Resource>(Resource::TYPE::SE, "HeartSlow.mp3", 0.7f, true));
	resourcesMap_.emplace(SRC::HEART_FAST,
		std::make_unique<Resource>(Resource::TYPE::SE, "HeartFast.mp3", 0.7f, true));
	resourcesMap_.emplace(SRC::WIND_A,
		std::make_unique<Resource>(Resource::TYPE::SE, "WindA.mp3", 0.3f, false));
	resourcesMap_.emplace(SRC::WIND_B,
		std::make_unique<Resource>(Resource::TYPE::SE, "WindB.mp3", 0.3f, false));
	resourcesMap_.emplace(SRC::HIT,
		std::make_unique<Resource>(Resource::TYPE::SE, "Hit.mp3", 0.8f, false));
	resourcesMap_.emplace(SRC::VOICE_GHOST,
		std::make_unique<Resource>(Resource::TYPE::SE, "VoiceGhost.mp3", 0.7f, false));
	resourcesMap_.emplace(SRC::VOICE_ANATOMY,
		std::make_unique<Resource>(Resource::TYPE::SE, "VoiceAnatomy.mp3", 0.6f, false));
	resourcesMap_.emplace(SRC::VOICE_BLIND,
		std::make_unique<Resource>(Resource::TYPE::SE, "VoiceBlind.mp3", 0.6f, false));
}

void ResourceManager::Release(void)
{
	// 読み込み済みのものだけ解放する
	for (auto& pair_ : loadedMap_)
	{
		pair_.second.Release();
	}
	loadedMap_.clear();
}

const Resource& ResourceManager::Load(SRC src)
{
	Resource& res_ = LoadInternal(src);

	// 登録されていないときは、ダミーを返す
	if (res_.type_ == Resource::TYPE::NONE)
	{
		return dummy_;
	}
	return res_;
}

const Resource& ResourceManager::Reload(SRC src)
{
	// 読み込んでいないものは、再読み込みの対象外
	auto loadedPair_ = loadedMap_.find(src);
	if (loadedPair_ == loadedMap_.end())
	{
		return dummy_;
	}

	loadedPair_->second.Release();
	loadedMap_.erase(loadedPair_);

	return Load(src);
}

void ResourceManager::Unload(SRC src)
{
	// 読み込んでいないものは、何もしない
	auto loadedPair_ = loadedMap_.find(src);
	if (loadedPair_ == loadedMap_.end())
	{
		return;
	}

	loadedPair_->second.Release();
	loadedMap_.erase(loadedPair_);
}

int ResourceManager::LoadModelDuplicate(SRC src)
{
	Resource& res_ = LoadInternal(src);
	if (res_.type_ != Resource::TYPE::MODEL
		|| res_.handleId_ == Resource::INVALID_HANDLE)
	{
		return Resource::INVALID_HANDLE;
	}

	// 複製したIDは、解放のときにまとめて消すために覚えておく
	int duplicateId_ = MV1DuplicateModel(res_.handleId_);
	res_.duplicateModelIds_.push_back(duplicateId_);

	return duplicateId_;
}

void ResourceManager::DeleteModelDuplicate(SRC src, int duplicateId)
{
	// 読み込んでいないものは、何もしない
	auto loadedPair_ = loadedMap_.find(src);
	if (loadedPair_ == loadedMap_.end())
	{
		return;
	}

	// 覚えている複製の中にあれば、モデルを消して、覚えている一覧からも外す
	auto& ids_ = loadedPair_->second.duplicateModelIds_;
	auto it_ = std::find(ids_.begin(), ids_.end(), duplicateId);
	if (it_ == ids_.end())
	{
		return;
	}
	MV1DeleteModel(duplicateId);
	ids_.erase(it_);
}

Resource& ResourceManager::LoadInternal(SRC src)
{
	// 読み込み済みなら、そのまま返す
	auto loadedPair_ = loadedMap_.find(src);
	if (loadedPair_ != loadedMap_.end())
	{
		return loadedPair_->second;
	}

	// 登録されているか
	auto registerPair_ = resourcesMap_.find(src);
	if (registerPair_ == resourcesMap_.end())
	{
		return dummy_;
	}

	// 読み込んで、読み込み済みの一覧に入れる
	Resource& res_ = *registerPair_->second;
	res_.Load();
	loadedMap_.emplace(src, res_);

	return res_;
}