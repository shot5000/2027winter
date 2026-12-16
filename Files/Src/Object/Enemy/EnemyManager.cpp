#include <algorithm>
#include "../Item/ItemManager.h"
#include "EnemyGhost.h"
#include "EnemyManager.h"
#include "../Stage/DoorManager.h"
#include "EnemyRoute.h"
#include "EnemyAnatomy.h"
#include "EnemyBlind.h"
#include "../Noise/NoiseManager.h"
#include "../../Manager/Audio/AudioManager.h"
#include "../../Manager/ResourceManager.h"
#include "EnemySpawn.h"


EnemyManager::EnemyManager(void)
{
}

EnemyManager::~EnemyManager(void)
{
}

void EnemyManager::Init(const VECTOR& playerPos)
{
	// 全員共通の、巡回する道を読む
	route_ = EnemyRoute::Load();

	enemies_.clear();
	spawnTimer_ = 0.0f;
	preTime_ = GetNowHiPerformanceCount();
	defeatCount_ = 0;

	// 最初はGhostだけ、プレイヤーから離れた場所に出す
	for (int i_ = 0; i_ < INIT_GHOST_NUM; i_++)
	{
		Spawn(playerPos, TYPE::GHOST);
	}
}

void EnemyManager::Update(const VECTOR& targetPos)
{
	UpdateSpawn(targetPos);

	for (auto& enemy_ : enemies_)
	{
		bool wasChasing_ = enemy_->IsChasing();
		enemy_->Update(targetPos);

		// 発見した瞬間に、ボイスを鳴らす
		if (!wasChasing_ && enemy_->IsChasing())
		{
			PlayVoice(*enemy_);
		}
	}

	// 鳴き声を出す合図が出ている敵は、鳴き声を鳴らす
	for (auto& enemy_ : enemies_)
	{
		if (enemy_->PopVoiceEvent())
		{
			PlayVoice(*enemy_);
		}
	}
}

void EnemyManager::Draw(void)
{
	for (auto& enemy_ : enemies_)
	{
		enemy_->Draw();
	}

	// 当たり判定の表示(モデルの上に重ねたいので、あとから描く)
	if (DEBUG_DRAW)
	{
		for (auto& enemy_ : enemies_)
		{
			enemy_->DrawDebug();
		}
	}

	NoiseManager::DrawDebug();
}

void EnemyManager::Release(void)
{
	for (auto& enemy_ : enemies_)
	{
		enemy_->Release();
	}
	enemies_.clear();
}

bool EnemyManager::IsHitPlayer(
	const BodyCollision& playerBody, const VECTOR& playerPos) const
{
	for (const auto& enemy_ : enemies_)
	{
		if (enemy_->IsHitPlayer(playerBody, playerPos))
		{
			return true;
		}
	}
	return false;
}

void EnemyManager::DamageHitEnemies(const ItemManager& itemManager)
{
	// 攻撃に当たっている敵に、その攻撃のダメージを与える
	for (auto& enemy_ : enemies_)
	{
		// お札でしか倒せない敵には、お札以外の攻撃は当たったことにしない
		int damage_ = itemManager.GetHitDamage(
			enemy_->GetBody(), enemy_->GetPos(), enemy_->IsHurtByTalismanOnly());
		if (damage_ > ItemManager::NO_DAMAGE)
		{
			enemy_->Damage(damage_);
		}
	}

	// 倒れた敵を片付ける
	RemoveDefeated();
}

void EnemyManager::SetTargetHidden(bool isHidden)
{
	for (auto& enemy_ : enemies_)
	{
		enemy_->SetTargetHidden(isHidden);
	}
}

void EnemyManager::OpenDoors(DoorManager& doorMng, const VECTOR& playerPos)
{
	for (auto& enemy_ : enemies_)
	{
		doorMng.EnemyOpen(
			enemy_->GetPos(), enemy_->CanOpenHideDoor(playerPos), playerPos);
		enemy_->SetDoorManager(&doorMng);
	}
}

bool EnemyManager::GetNearestChaseDist(const VECTOR& pos, float& outDist) const
{
	bool isFound_ = false;
	for (const auto& enemy_ : enemies_)
	{
		if (!enemy_->IsChasing())
		{
			continue;
		}
		float dist_ = VSize(VSub(enemy_->GetPos(), pos));
		if (!isFound_ || dist_ < outDist)
		{
			outDist = dist_;
			isFound_ = true;
		}
	}
	return isFound_;
}

int EnemyManager::GetDefeatCount(void) const
{
	return defeatCount_;
}

void EnemyManager::UpdateSpawn(const VECTOR& playerPos)
{
	// 前フレームからの経過時間(秒)を求める
	LONGLONG nowTime_ = GetNowHiPerformanceCount();
	float deltaTime_ = static_cast<float>(nowTime_ - preTime_) / MICRO_SEC_TO_SEC;
	preTime_ = nowTime_;

	// 長く止まった直後に一気に進まないよう上限をつける
	if (deltaTime_ > DELTA_TIME_MAX)
	{
		deltaTime_ = DELTA_TIME_MAX;
	}

	spawnTimer_ += deltaTime_;
	if (spawnTimer_ < SPAWN_INTERVAL_SEC)
	{
		return;
	}

	// 追加するかどうかに関わらず、次の間隔を数え直す
	spawnTimer_ = 0.0f;

	// 敵が多いときは追加しない
	if (static_cast<int>(enemies_.size()) >= SPAWN_STOP_NUM)
	{
		return;
	}

	for (int i_ = 0; i_ < SPAWN_ADD_NUM; i_++)
	{
		Spawn(playerPos, RollType());
	}
}

void EnemyManager::Spawn(const VECTOR& playerPos, TYPE type)
{
	VECTOR pos_ = VGet(0.0f, 0.0f, 0.0f);
	if (!FindSpawnPos(playerPos, pos_))
	{
		return;
	}

	// 向きはランダム
	float angle_ = DX_TWO_PI_F * GetRand(ANGLE_DIV) / ANGLE_DIV;

	std::unique_ptr<EnemyBase> enemy_;
	switch (type)
	{
	case TYPE::GHOST:
		enemy_ = std::make_unique<EnemyGhost>(pos_, angle_);
		break;
	case TYPE::ANATOMY:
		enemy_ = std::make_unique<EnemyAnatomy>(pos_, angle_);
		break;
	case TYPE::BLIND:
		enemy_ = std::make_unique<EnemyBlind>(pos_, angle_);
		break;
	}

	enemy_->Init();
	enemy_->SetRoute(route_);
	enemies_.push_back(std::move(enemy_));
}

bool EnemyManager::FindSpawnPos(const VECTOR& playerPos, VECTOR& outPos) const
{
	// 条件に合う点を集めて、その中からランダムに選ぶ
	std::vector<VECTOR> candidates_;
	for (const auto& point_ : route_)
	{
		if (!IsFloorHeight(point_.pos_.y)) { continue; }
		if (VSize(VSub(point_.pos_, playerPos)) < SPAWN_MIN_DIST) { continue; }
		if (IsNearEnemy(point_.pos_)) { continue; }
		candidates_.push_back(point_.pos_);
	}

	if (candidates_.empty())
	{
		return false;
	}

	outPos = candidates_[GetRand(static_cast<int>(candidates_.size()) - 1)];
	return true;
}

EnemyManager::TYPE EnemyManager::RollType(void) const
{
	int roll_ = GetRand(PERCENT_MAX - 1);
	if (roll_ < GHOST_RATE)
	{
		return TYPE::GHOST;
	}
	if (roll_ < GHOST_RATE + ANATOMY_RATE)
	{
		return TYPE::ANATOMY;
	}
	return TYPE::BLIND;
}

bool EnemyManager::IsFloorHeight(float y) const
{
	return fabsf(y - FLOOR_Y_1F) <= FLOOR_Y_RANGE
		|| fabsf(y - FLOOR_Y_2F) <= FLOOR_Y_RANGE;
}

bool EnemyManager::IsNearEnemy(const VECTOR& pos) const
{
	for (const auto& enemy_ : enemies_)
	{
		if (VSize(VSub(enemy_->GetPos(), pos)) < SPAWN_ENEMY_GAP)
		{
			return true;
		}
	}
	return false;
}

void EnemyManager::RemoveDefeated(void)
{
	// モデルなどの後始末をしてから、配列から外す
	for (auto& enemy_ : enemies_)
	{
		if (!enemy_->IsAlive())
		{
			// 倒れた音(どの種類の敵でも鳴らす)
			AudioManager::GetInstance().Play(ResourceManager::SRC::ENEMY_DEAD);

			enemy_->Release();
			defeatCount_++;
		}
	}

	enemies_.erase(
		std::remove_if(
			enemies_.begin(), enemies_.end(),
			[](const std::unique_ptr<EnemyBase>& enemy)
			{
				return !enemy->IsAlive();
			}),
		enemies_.end());
}

void EnemyManager::PlayVoice(const EnemyBase& enemy) const
{
	// 種類に合わせたボイスを選ぶ
	ResourceManager::SRC src_ = ResourceManager::SRC::VOICE_GHOST;
	if (dynamic_cast<const EnemyAnatomy*>(&enemy) != nullptr)
	{
		src_ = ResourceManager::SRC::VOICE_ANATOMY;
	}
	else if (dynamic_cast<const EnemyBlind*>(&enemy) != nullptr)
	{
		src_ = ResourceManager::SRC::VOICE_BLIND;
	}
	AudioManager::GetInstance().Play(src_);
}