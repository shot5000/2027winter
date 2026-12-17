#pragma once
#include "EnemyBase.h"
#include "EnemyGhost.h"

// 見られている間は止まり、見られていないときだけ近づいてくる敵(人体模型)
class EnemyAnatomy : public EnemyBase
{

public:

	// 性能(JSON)の名前
	static constexpr const char* PARAM_ID = "anatomy";

	// モデルの色にかける割合(Ghostと見分けるため、青っぽくする)
	static constexpr COLOR_F TINT_COLOR_SCALE = { 0.4f, 0.6f, 1.0f, 1.0f };

	// 動き出す範囲の円の色(止まっているとき、動いているとき)
	static constexpr unsigned int COLOR_SEEN = 0x33ff66;
	static constexpr unsigned int COLOR_MOVING = 0xff3333;

	// 見られているかを調べるとき、視線を向ける高さ(足元から。体の中心)
	// モデルと体の形は Ghost と同じものを使う。専用のモデルにするときは、ここを変える
	static constexpr float VIEW_TARGET_Y = EnemyGhost::BODY_CENTER_Y;

	// 壁越しでも追いかける範囲(水平の距離。動き出す範囲の円の中にある)
	static constexpr float WALL_CHASE_RANGE = 800.0f;

	// 壁越しに追う範囲の円の色と、床からの高さ(動き出す範囲と重ならないように少し上)
	static constexpr unsigned int COLOR_WALL_CHASE = 0xffaa00;
	static constexpr float WALL_CHASE_DRAW_OFFSET_Y = 5.0f;

	// コンストラクタ(置く座標と、最初の向きを受け取る)
	EnemyAnatomy(const VECTOR& pos, float angleY);

	// デストラクタ
	~EnemyAnatomy(void) override;

	// 初期化
	void Init(void) override;

	// 描画
	void Draw(void) override;

	// 解放
	void Release(void) override;

	// お札でしか倒せない
	bool IsHurtByTalismanOnly(void) const override { return true; }

protected:

	// 敵ごとの動き(見られている間は止まる)
	void UpdateProcess(const VECTOR& targetPos) override;

private:

	// モデルのハンドルID
	int modelId_;

	// 動き出す範囲(水平の距離)
	float activeRange_;

	// 見られたとみなす視野の角度(片側。正面からこの角度の中)
	float viewHalfAngle_;

	// 前回の更新で、プレイヤーに見られていたか(範囲の色を変えるため)
	bool isSeen_;

	// 追いかけている状態か(円の中で相手が見えると、true になる)
	bool isPursuing_;

	// プレイヤーに見られているか
	bool IsSeen(const VECTOR& targetPos) const;

	// プレイヤーまでの水平の距離
	float GetHorizontalDist(const VECTOR& targetPos) const;

	// 壁越しでも追いかける状態か(範囲の中で、同じ階にいて、隠れていない)
	bool CanChaseThroughWall(const VECTOR& targetPos) const;

	// 範囲を、床に円で描く
	void DrawRange(float range, unsigned int color, float offsetY) const;

};