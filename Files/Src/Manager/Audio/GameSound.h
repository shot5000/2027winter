#pragma once
#include <DxLib.h>

class GameSound
{

public:

	// ドアノック: トイレの範囲(X、Z。1Fと2F共通)
	static constexpr float TOILET_X_MIN = -1650.0f;
	static constexpr float TOILET_X_MAX = -450.0f;
	static constexpr float TOILET_Z_MIN = -800.0f;
	static constexpr float TOILET_Z_MAX = 0.0f;

	// ドアノックの間隔(秒)
	static constexpr float KNOCK_INTERVAL_MIN = 6.0f;
	static constexpr float KNOCK_INTERVAL_MAX = 12.0f;

	// 風の間隔(秒)
	static constexpr float WIND_INTERVAL_MIN = 20.0f;
	static constexpr float WIND_INTERVAL_MAX = 40.0f;

	// 敵がこの距離より近いとき、速いハートにする
	static constexpr float HEART_NEAR_DIST = 800.0f;

	// ランダムな秒数を作るときの分割数
	static constexpr int RAND_DIV = 1000;

	// マイクロ秒を秒に直すための割る数
	static constexpr float MICRO_SEC_TO_SEC = 1000000.0f;

	// 1フレームの経過時間の上限(秒)
	static constexpr float DELTA_TIME_MAX = 0.1f;

	GameSound(void);
	~GameSound(void);

	// 初期化
	void Init(void);

	// 更新(追われているか、一番近い追跡中の敵との距離も受け取る)
	void Update(const VECTOR& playerPos, bool isChased, float chaseDist);

	// 解放(ループの音を止める)
	void Release(void);

private:

	// ドアノックまでの残り時間(秒)
	float knockTimer_;

	// 風までの残り時間(秒)
	float windTimer_;

	// 前フレームでトイレの中にいたか
	bool isInToilet_;

	// 前フレームの時刻
	LONGLONG preTime_;

	// 経過時間(秒)を求める
	float CalcDelta(void);

	// min?max の間のランダムな秒数
	float RandRange(float min, float max) const;

	// トイレの中にいるか
	bool IsInToilet(const VECTOR& pos) const;

	void UpdateKnock(const VECTOR& playerPos, float delta);
	void UpdateWind(float delta);
	void UpdateHeart(bool isChased, float chaseDist);

};