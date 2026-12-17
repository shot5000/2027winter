#include <cmath>
#include "../../Manager/ParamManager.h"
#include "../../Manager/ResourceManager.h"
#include "EnemyAnatomy.h"

EnemyAnatomy::EnemyAnatomy(const VECTOR& pos, float angleY)
	: EnemyBase(pos, EnemyGhost::BODY_PARAM, angleY)
{
	modelId_ = Resource::INVALID_HANDLE;
	isSeen_ = false;
	isPursuing_ = false;

	// JSONで決めた、体力・速さ・攻撃力を反映する
	const EnemyParam& param_ = ParamManager::GetInstance().GetEnemy(PARAM_ID);
	ApplyParam(param_);

	// 頭の向きは Ghost のモデルと同じ
	frontOffset_ = EnemyGhost::FRONT_ANGLE_OFFSET;

	// 動き出す範囲と、見られたとみなす視野(索敵の扇は使わない)
	activeRange_ = param_.chaseRange_;
	viewHalfAngle_ =
		param_.fanAngleDeg_ * EnemyParam::DEG_TO_RAD / EnemySensor::HALF_DIV;
}

EnemyAnatomy::~EnemyAnatomy(void)
{
}

void EnemyAnatomy::Init(void)
{
	EnemyBase::Init();

	// 同じモデルを複数出せるように、複製したものを使う
	modelId_ = ResourceManager::GetInstance().LoadModelDuplicate(
		ResourceManager::SRC::GHOST);
	MV1SetScale(modelId_, EnemyGhost::MODEL_SCALE);
}

void EnemyAnatomy::Draw(void)
{
	VECTOR drawPos_ = pos_;
	drawPos_.y += EnemyGhost::MODEL_OFFSET_Y;
	MV1SetPosition(modelId_, drawPos_);
	MV1SetRotationXYZ(modelId_, VGet(0.0f, angleY_, 0.0f));

	// 青っぽい色に、怯んでいるときの赤の点滅を重ねる
	COLOR_F flash_ = GetColorScale();
	COLOR_F color_ = {
		TINT_COLOR_SCALE.r * flash_.r,
		TINT_COLOR_SCALE.g * flash_.g,
		TINT_COLOR_SCALE.b * flash_.b,
		TINT_COLOR_SCALE.a * flash_.a
	};
	MV1SetDifColorScale(modelId_, color_);
	MV1DrawModel(modelId_);

	// 動き出す範囲と、壁越しに追う範囲
	DrawRange(activeRange_, isSeen_ ? COLOR_SEEN : COLOR_MOVING, 0.0f);
	DrawRange(WALL_CHASE_RANGE, COLOR_WALL_CHASE, WALL_CHASE_DRAW_OFFSET_Y);
}

void EnemyAnatomy::Release(void)
{
	EnemyBase::Release();

	// 複製したモデルを消す
	ResourceManager::GetInstance().DeleteModelDuplicate(
		ResourceManager::SRC::GHOST, modelId_);
	modelId_ = Resource::INVALID_HANDLE;
}

void EnemyAnatomy::UpdateProcess(const VECTOR& targetPos)
{
	// 動き出す範囲(円)の外では、追いかけた状態をやめて、巡回する
	// (見られていても、止まらない)
	if (GetHorizontalDist(targetPos) > activeRange_)
	{
		isSeen_ = false;
		isPursuing_ = false;
		UpdatePatrol();
		return;
	}

	// 円の中で、相手が見えたら、追いかけた状態になる
	bool canSee_ = CanSeeTarget(targetPos);
	if (canSee_)
	{
		isPursuing_ = true;
	}

	// 範囲の中で見られている間は、その場で止まる(引っかかりの数え直しもする)
	isSeen_ = IsSeen(targetPos);
	if (isSeen_)
	{
		stuck_.Reset(pos_);
		return;
	}

	// 見えない相手は、巡回する
	// ただし、追いかけている途中で、壁越しに追う範囲の中なら、壁があっても追い続ける
	if (!canSee_ && !CanChaseThroughWall(targetPos))
	{
		isPursuing_ = false;
		UpdatePatrol();
		return;
	}

	// 引っかかったときは、道を使って回り込む
	if (UpdateChaseDetour(targetPos))
	{
		return;
	}

	// 見られていないので、プレイヤーのほうへ進む
	ChaseStraight(targetPos, chaseSpeed_);
}

bool EnemyAnatomy::IsSeen(const VECTOR& targetPos) const
{
	// プレイヤーの目から、敵の体の中心への向き
	VECTOR center_ = VGet(pos_.x, pos_.y + VIEW_TARGET_Y, pos_.z);
	VECTOR toEnemy_ = VSub(center_, targetPos);
	float dist_ = VSize(toEnemy_);

	// 重なっているときは、向きが決まらないので、見られているとして止まる
	if (dist_ < ARRIVE_DIST)
	{
		return true;
	}

	// プレイヤーが向いている向きと比べて、視野の外なら見られていない
	VECTOR dir_ = VScale(toEnemy_, 1.0f / dist_);
	float dot_ = VDot(GetCameraFrontVector(), dir_);
	if (dot_ < cosf(viewHalfAngle_))
	{
		return false;
	}

	// 視野の中でも、壁や閉じた扉の向こうなら、見られていない
	return !BodyCollision::IsBlocked(targetPos, center_);
}

float EnemyAnatomy::GetHorizontalDist(const VECTOR& targetPos) const
{
	VECTOR diff_ = VSub(targetPos, pos_);
	diff_.y = 0.0f;
	return VSize(diff_);
}

bool EnemyAnatomy::CanChaseThroughWall(const VECTOR& targetPos) const
{
	// 追いかけていないときは、壁越しには追わない
	if (!isPursuing_)
	{
		return false;
	}

	// 隠れている相手は、壁越しには追わない
	if (IsTargetHidden())
	{
		return false;
	}

	// 違う階の相手は、追わない
	if (fabsf(targetPos.y - pos_.y) > SAME_FLOOR_RANGE)
	{
		return false;
	}

	return GetHorizontalDist(targetPos) <= WALL_CHASE_RANGE;
}

void EnemyAnatomy::DrawRange(
	float range, unsigned int color, float offsetY) const
{
	VECTOR center_ = VGet(
		pos_.x, pos_.y + EnemySensor::DRAW_OFFSET_Y + offsetY, pos_.z);
	float step_ = EnemySensor::CIRCLE_ANGLE / EnemySensor::CIRCLE_DIV_NUM;

	// 半透明で、ライトを切って、両面を描く設定にする
	SetUseLighting(FALSE);
	SetWriteZBuffer3D(FALSE);
	SetUseBackCulling(DX_CULLING_NONE);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, EnemySensor::DRAW_ALPHA);

#ifdef _DEBUG
	// 円を、細かい三角形に分けて描く
	for (int i_ = 0; i_ < EnemySensor::CIRCLE_DIV_NUM; i_++)
	{
		VECTOR p0_ = VAdd(center_, VScale(GetDirXZ(step_ * i_), range));
		VECTOR p1_ = VAdd(center_, VScale(GetDirXZ(step_ * (i_ + 1)), range));
		DrawTriangle3D(center_, p0_, p1_, color, TRUE);
	}
#endif

	// 設定を元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetUseBackCulling(DX_CULLING_LEFT);
	SetWriteZBuffer3D(TRUE);
	SetUseLighting(TRUE);
}