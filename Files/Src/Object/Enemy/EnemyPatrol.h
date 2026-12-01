#pragma once
#include <vector>
#include <DxLib.h>

class EnemyPatrol
{
public:

	// 状態
	enum class STATE
	{
		WALK,
		WAIT,
	};

	// ポイント1つ分のデータ
	struct POINT_DATA
	{
		VECTOR pos_;
		std::vector<int> next_;
	};

	EnemyPatrol(void);

	// ポイントの一覧を渡す
	void SetPointList(const std::vector<POINT_DATA>& list_);

	// 巡回を始める(いちばん近いポイントから)
	void Start(const VECTOR& pos_);

	// 毎フレーム呼ぶ
	void Update(const VECTOR& pos_, float deltaSec_);

	bool IsWaiting(void) const;

	// いま向かうべき位置
	VECTOR GetTargetPos(void) const;

private:

	static constexpr int NO_POINT = -1;
	static constexpr int STEP_MIN = 3;
	static constexpr int STEP_MAX = 5;
	static constexpr int PERCENT_MAX = 100;
	static constexpr int WAIT_PERCENT = 10;
	static constexpr float WAIT_SEC_MIN = 3.0f;
	static constexpr float WAIT_SEC_MAX = 5.0f;
	static constexpr int RANDOM_RESOLUTION = 1000;
	static constexpr float ARRIVE_DIST = 50.0f;

	std::vector<POINT_DATA> pointList_;
	std::vector<int> route_;
	size_t routeIdx_;
	int nowId_;
	int prevId_;
	float waitSec_;
	STATE state_;

	int FindNearest(const VECTOR& pos_) const;
	int ChooseNext(int id_, int prev_) const;
	void BeginWalk(void);
	void OnArrive(void);
	float RandomWaitSec(void) const;
};