#pragma once
#include <DxLib.h>

// 動こうとしているのに進めない状態を見つける
class EnemyStuck
{

public:

	// 調べる間隔(秒)
	static constexpr float CHECK_SEC = 0.5f;

	// この距離より進めていなければ、引っかかっているとみなす
	static constexpr float STUCK_DIST = 20.0f;

	EnemyStuck(void);
	~EnemyStuck(void);

	// 数え直す(動き始めるとき・待機のときに呼ぶ)
	void Reset(const VECTOR& pos);

	// 動こうとしている間、毎フレーム呼ぶ
	void Update(const VECTOR& pos, float deltaSec);

	// 引っかかっているか(調べた1フレームだけtrue)
	bool IsStuck(void) const;

private:

	VECTOR checkPos_;
	float timer_;
	bool isStuck_;

};