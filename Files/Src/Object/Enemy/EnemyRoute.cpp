#include <algorithm>
#include <cmath>
#include <fstream>
#include "../../External/json/json.hpp"
#include "EnemyRoute.h"

EnemyRoute::EnemyRoute(void)
{
	routeIdx_ = 0;
	nowId_ = NO_POINT;
	prevId_ = NO_POINT;
	waitSec_ = 0.0f;
	state_ = STATE::WALK;
}

EnemyRoute::~EnemyRoute(void)
{
}

std::vector<EnemyRoute::POINT_DATA> EnemyRoute::Load(void)
{
	std::vector<POINT_DATA> list_;

	std::ifstream file_(ROUTE_FILE);
	if (!file_.is_open())
	{
		ErrorLogAdd("道のJSONを開けませんでした：");
		ErrorLogAdd(ROUTE_FILE);
		ErrorLogAdd("\n");
		return list_;
	}

	nlohmann::json json_ = nlohmann::json::parse(file_, nullptr, false);
	if (json_.is_discarded() || !json_.contains("points"))
	{
		ErrorLogAdd("道のJSONの書き方が正しくありません(pointsがありません)。\n");
		return list_;
	}

	// 座標を読む(数字が足りない地点は、番号がずれないよう原点で残す)
	for (const auto& pointJson_ : json_["points"])
	{
		POINT_DATA data_;
		data_.pos_ = VGet(0.0f, 0.0f, 0.0f);

		if (pointJson_.contains("pos"))
		{
			const auto& posJson_ = pointJson_["pos"];
			if (posJson_.is_array() && posJson_.size() == POS_ELEMENT_NUM)
			{
				data_.pos_ = VGet(
					posJson_[0].get<float>(),
					posJson_[1].get<float>(),
					posJson_[2].get<float>());
			}
		}
		list_.push_back(data_);
	}

	// つながりを読む(範囲外の番号は無視する)
	int pointNum_ = static_cast<int>(list_.size());
	for (int i_ = 0; i_ < pointNum_; i_++)
	{
		const auto& pointJson_ = json_["points"][i_];
		if (!pointJson_.contains("next") || !pointJson_["next"].is_array())
		{
			continue;
		}

		for (const auto& nextJson_ : pointJson_["next"])
		{
			int id_ = nextJson_.get<int>();
			if (id_ < 0 || id_ >= pointNum_ || id_ == i_)
			{
				continue;
			}

			// 両方向につなぐ(すでにあれば足さない)
			std::vector<int>& a_ = list_[i_].next_;
			std::vector<int>& b_ = list_[id_].next_;
			if (std::find(a_.begin(), a_.end(), id_) == a_.end())
			{
				a_.push_back(id_);
			}
			if (std::find(b_.begin(), b_.end(), i_) == b_.end())
			{
				b_.push_back(i_);
			}
		}
	}
	return list_;
}

void EnemyRoute::Init(const std::vector<POINT_DATA>& list_, const VECTOR& pos)
{
	points_ = list_;
	SelectNearest(pos);
}

bool EnemyRoute::IsEmpty(void) const
{
	return points_.empty();
}

bool EnemyRoute::IsWaiting(void) const
{
	return state_ == STATE::WAIT;
}

const VECTOR& EnemyRoute::GetTarget(void) const
{
	return points_[GetTargetId()].pos_;
}

void EnemyRoute::Update(const VECTOR& pos, float deltaSec)
{
	if (IsEmpty())
	{
		return;
	}
	Update(pos, deltaSec, GetTarget());
}

void EnemyRoute::Update(const VECTOR& pos, float deltaSec, const VECTOR& targetPos)
{
	if (IsEmpty())
	{
		return;
	}

	// 道を歩き終えていて、待機でもなければ何もしない
	if (state_ == STATE::WALK && routeIdx_ >= route_.size())
	{
		return;
	}

	// 待機中は、時間が過ぎたら歩き出す
	if (state_ == STATE::WAIT)
	{
		waitSec_ -= deltaSec;
		if (waitSec_ <= 0.0f)
		{
			BeginWalk();
		}
		return;
	}

	// まだ着いていなければ何もしない
	if (HorizontalDist(pos, targetPos) > ARRIVE_DIST)
	{
		return;
	}

	// 着いたら次のポイントへ
	prevId_ = nowId_;
	nowId_ = route_[routeIdx_];
	routeIdx_++;

	// 道の最後に着いたら、待機か移動かを決める
	if (routeIdx_ >= route_.size())
	{
		OnArrive();
	}
}

void EnemyRoute::SelectNearest(const VECTOR& pos)
{
	if (IsEmpty())
	{
		return;
	}

	// いちばん近い地点から、新しく歩き始める
	nowId_ = FindNearest(pos);
	prevId_ = NO_POINT;
	detour_ = false;
	BeginWalk();
}

int EnemyRoute::GetTargetId(void) const
{
	if (state_ == STATE::WAIT || routeIdx_ >= route_.size())
	{
		return nowId_;
	}
	return route_[routeIdx_];
}

int EnemyRoute::ChooseNext(int id_, int prev_) const
{
	const std::vector<int>& next_ = points_[id_].next_;

	// 直前のポイント以外を候補にする
	std::vector<int> cand_;
	for (size_t i_ = 0; i_ < next_.size(); i_++)
	{
		if (next_[i_] != prev_)
		{
			cand_.push_back(next_[i_]);
		}
	}

	// 行き止まりのときだけ戻る
	if (cand_.empty())
	{
		cand_ = next_;
	}
	if (cand_.empty())
	{
		return NO_POINT;
	}
	return cand_[GetRand(static_cast<int>(cand_.size()) - 1)];
}

void EnemyRoute::BeginWalk(void)
{
	route_.clear();
	routeIdx_ = 0;

	// 3?5個先までの道を、つながりをたどって作る
	int stepNum_ = STEP_MIN + GetRand(STEP_MAX - STEP_MIN);
	int id_ = nowId_;
	int prev_ = prevId_;
	for (int i_ = 0; i_ < stepNum_; i_++)
	{
		int nextId_ = ChooseNext(id_, prev_);
		if (nextId_ == NO_POINT)
		{
			break;
		}
		route_.push_back(nextId_);
		prev_ = id_;
		id_ = nextId_;
	}

	// 進める先がないときは、その場で待つ
	if (route_.empty())
	{
		state_ = STATE::WAIT;
		waitSec_ = RandomWaitSec();
		return;
	}
	state_ = STATE::WALK;
}

void EnemyRoute::OnArrive(void)
{
	// 回り込みは、道の最後に着いたら終わり
	if (detour_)
	{
		detour_ = false;
		return;
	}

	// 1割で待機、残りは続けて移動
	if (GetRand(PERCENT_MAX - 1) < WAIT_PERCENT)
	{
		state_ = STATE::WAIT;
		waitSec_ = RandomWaitSec();
		return;
	}
	BeginWalk();
}

float EnemyRoute::RandomWaitSec(void) const
{
	float rate_ = static_cast<float>(GetRand(RANDOM_RESOLUTION)) / RANDOM_RESOLUTION;
	return WAIT_SEC_MIN + (WAIT_SEC_MAX - WAIT_SEC_MIN) * rate_;
}

void EnemyRoute::DrawDebug(void) const
{
	if (IsEmpty())
	{
		return;
	}

	// ライトを切って、色がそのまま出るようにする
	SetUseLighting(FALSE);

	int pointNum_ = static_cast<int>(points_.size());
	int targetId_ = GetTargetId();
	for (int i_ = 0; i_ < pointNum_; i_++)
	{
		VECTOR from_ = points_[i_].pos_;
		from_.y += DEBUG_OFFSET_Y;

		// つながりの線(同じ線を2回引かないよう、番号が大きい側だけ)
		for (size_t n_ = 0; n_ < points_[i_].next_.size(); n_++)
		{
			int id_ = points_[i_].next_[n_];
			if (id_ < i_)
			{
				continue;
			}
			VECTOR to_ = points_[id_].pos_;
			to_.y += DEBUG_OFFSET_Y;
			DrawLine3D(from_, to_, DEBUG_COLOR);
		}

		// ポイントの球(向かっている先は色を変える)
		unsigned int color_ = (i_ == targetId_) ? DEBUG_TARGET_COLOR : DEBUG_COLOR;
		DrawSphere3D(from_, DEBUG_RADIUS, DEBUG_DIV_NUM, color_, color_, TRUE);
	}

	SetUseLighting(TRUE);
}

bool EnemyRoute::IsDetouring(void) const
{
	return detour_;
}

void EnemyRoute::BeginDetour(const VECTOR& pos, const VECTOR& goalPos)
{
	if (IsEmpty())
	{
		return;
	}

	int from_ = FindNearest(pos);
	int to_ = FindNearest(goalPos);

	// 近い地点を最初の目標にして、そこから目的の地点まで進む
	route_ = FindPath(from_, to_);
	routeIdx_ = 0;
	nowId_ = from_;
	prevId_ = NO_POINT;
	state_ = STATE::WALK;
	detour_ = !route_.empty();
}

float EnemyRoute::HorizontalDist(const VECTOR& a, const VECTOR& b)
{
	float dx_ = a.x - b.x;
	float dz_ = a.z - b.z;
	return sqrtf(dx_ * dx_ + dz_ * dz_);
}