#include <cmath>
#include "EnemyStuck.h"

EnemyStuck::EnemyStuck(void)
{
	checkPos_ = VGet(0.0f, 0.0f, 0.0f);
	timer_ = 0.0f;
	isStuck_ = false;
}

EnemyStuck::~EnemyStuck(void)
{
}

void EnemyStuck::Reset(const VECTOR& pos)
{
	checkPos_ = pos;
	timer_ = 0.0f;
	isStuck_ = false;
}

void EnemyStuck::Update(const VECTOR& pos, float deltaSec)
{
	isStuck_ = false;
	timer_ += deltaSec;
	if (timer_ < CHECK_SEC)
	{
		return;
	}

	// ˆê’èŽžŠÔ‚Ì‚ ‚¢‚¾‚ÉA‚Ù‚Æ‚ñ‚Çi‚ñ‚Å‚¢‚È‚¯‚ê‚Îˆø‚Á‚©‚©‚è
	float dx_ = pos.x - checkPos_.x;
	float dz_ = pos.z - checkPos_.z;
	isStuck_ = sqrtf(dx_ * dx_ + dz_ * dz_) < STUCK_DIST;

	checkPos_ = pos;
	timer_ = 0.0f;
}

bool EnemyStuck::IsStuck(void) const
{
	return isStuck_;
}