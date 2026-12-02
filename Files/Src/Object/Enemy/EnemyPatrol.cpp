#include "EnemyPatrol.h"
#include "EnemyRoute.h"

EnemyPatrol::EnemyPatrol(void)
	: routeIdx_(0), nowId_(NO_POINT), prevId_(NO_POINT),
	waitSec_(0.0f), state_(STATE::WALK)
{
}

void EnemyPatrol::SetPointList(const std::vector<POINT_DATA>& list_)
{
	pointList_ = list_;
}

void EnemyPatrol::Start(const VECTOR& pos_)
{
	nowId_ = FindNearest(pos_);
	prevId_ = NO_POINT;
	BeginWalk();
}

void EnemyPatrol::Update(const VECTOR& pos_, float deltaSec_)
{
	if (nowId_ == NO_POINT)
	{
		return;
	}

	// 待機中は時間が過ぎたら歩き出す
	if (state_ == STATE::WAIT)
	{
		waitSec_ -= deltaSec_;
		if (waitSec_ <= 0.0f)
		{
			BeginWalk();
		}
		return;
	}

	// 歩行中は、目的のポイントに近づいたら次へ(高さは見ない)
	VECTOR target_ = GetTargetPos();
	float dx_ = target_.x - pos_.x;
	float dz_ = target_.z - pos_.z;
	if (dx_ * dx_ + dz_ * dz_ > ARRIVE_DIST * ARRIVE_DIST)
	{
		return;
	}

	prevId_ = nowId_;
	nowId_ = route_[routeIdx_];
	routeIdx_++;

	// 最後のポイントに着いたら、待機か移動かを決める
	if (routeIdx_ >= route_.size())
	{
		OnArrive();
	}
}

bool EnemyPatrol::IsWaiting(void) const
{
	return state_ == STATE::WAIT;
}

VECTOR EnemyPatrol::GetTargetPos(void) const
{
	if (state_ == STATE::WAIT || routeIdx_ >= route_.size())
	{
		return pointList_[nowId_].pos_;
	}
	return pointList_[route_[routeIdx_]].pos_;
}

int EnemyPatrol::FindNearest(const VECTOR& pos_) const
{
	int best_ = NO_POINT;
	float bestDist_ = 0.0f;
	for (size_t i_ = 0; i_ < pointList_.size(); i_++)
	{
		float dx_ = pointList_[i_].pos_.x - pos_.x;
		float dy_ = pointList_[i_].pos_.y - pos_.y;
		float dz_ = pointList_[i_].pos_.z - pos_.z;
		float dist_ = dx_ * dx_ + dy_ * dy_ + dz_ * dz_;
		if (best_ == NO_POINT || dist_ < bestDist_)
		{
			best_ = static_cast<int>(i_);
			bestDist_ = dist_;
		}
	}
	return best_;
}

int EnemyRoute::FindNearest(const VECTOR& pos) const
{
	int best_ = 0;
	float bestDist_ = Distance3D(pos, points_[0].pos_);
	for (size_t i_ = 1; i_ < points_.size(); i_++)
	{
		float dist_ = Distance3D(pos, points_[i_].pos_);
		if (dist_ < bestDist_)
		{
			bestDist_ = dist_;
			best_ = static_cast<int>(i_);
		}
	}
	return best_;
}

std::vector<int> EnemyRoute::FindPath(int from_, int to_) const
{
	int num_ = static_cast<int>(points_.size());
	std::vector<float> dist_(num_, FLT_MAX);
	std::vector<int> back_(num_, NO_POINT);
	std::vector<bool> done_(num_, false);
	dist_[from_] = 0.0f;

	// いちばん近い未確定の地点から順に、距離を確定させていく
	for (int k_ = 0; k_ < num_; k_++)
	{
		int cur_ = NO_POINT;
		for (int i_ = 0; i_ < num_; i_++)
		{
			if (done_[i_] || dist_[i_] == FLT_MAX)
			{
				continue;
			}
			if (cur_ == NO_POINT || dist_[i_] < dist_[cur_])
			{
				cur_ = i_;
			}
		}
		if (cur_ == NO_POINT || cur_ == to_)
		{
			break;
		}
		done_[cur_] = true;

		for (size_t n_ = 0; n_ < points_[cur_].next_.size(); n_++)
		{
			int next_ = points_[cur_].next_[n_];
			float d_ = dist_[cur_] + Distance3D(points_[cur_].pos_, points_[next_].pos_);
			if (d_ < dist_[next_])
			{
				dist_[next_] = d_;
				back_[next_] = cur_;
			}
		}
	}

	// 行き先から戻りながら道を作る
	std::vector<int> path_;
	if (dist_[to_] == FLT_MAX)
	{
		return path_;
	}
	for (int id_ = to_; id_ != NO_POINT; id_ = back_[id_])
	{
		path_.push_back(id_);
	}
	std::reverse(path_.begin(), path_.end());
	return path_;
}

float EnemyRoute::Distance3D(const VECTOR& a, const VECTOR& b)
{
	float dx_ = a.x - b.x;
	float dy_ = a.y - b.y;
	float dz_ = a.z - b.z;
	return sqrtf(dx_ * dx_ + dy_ * dy_ + dz_ * dz_);
}

int EnemyPatrol::ChooseNext(int id_, int prev_) const
{
	const std::vector<int>& next_ = pointList_[id_].next_;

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

void EnemyPatrol::BeginWalk(void)
{
	route_.clear();
	routeIdx_ = 0;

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

	// 進める先がない場合はその場で待つ
	if (route_.empty())
	{
		state_ = STATE::WAIT;
		waitSec_ = RandomWaitSec();
		return;
	}
	state_ = STATE::WALK;
}

void EnemyPatrol::OnArrive(void)
{
	if (GetRand(PERCENT_MAX - 1) < WAIT_PERCENT)
	{
		state_ = STATE::WAIT;
		waitSec_ = RandomWaitSec();
		return;
	}
	BeginWalk();
}

float EnemyPatrol::RandomWaitSec(void) const
{
	float rate_ = static_cast<float>(GetRand(RANDOM_RESOLUTION)) / RANDOM_RESOLUTION;
	return WAIT_SEC_MIN + (WAIT_SEC_MAX - WAIT_SEC_MIN) * rate_;
}