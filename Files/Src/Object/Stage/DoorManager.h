#pragma once
#include <string>
#include <vector>
#include <DxLib.h>
class BodyCollision;

// 扉(教室の引き戸・個室とロッカーの開き戸)をまとめて扱う
class DoorManager
{
public:

	// 扉の種類
	enum class TYPE
	{
		SLIDE,	// 教室の引き戸
		HIDE,	// トイレ個室・ロッカーの開き戸
	};

	// 敵やプレイヤーとの距離を測るとき、同じ階とみなす高さの差
	static constexpr float OPEN_HEIGHT_RANGE = 150.0f;

	DoorManager(void);
	~DoorManager(void);

	// stageModelId : 扉のフレームが入っているステージのモデル
	void Init(int stageModelId);
	void Update(float deltaTime);
	void Release(void);

	// 視線の先にある扉の番号(なければ -1)
	int FindAimed(const VECTOR& eyePos, const VECTOR& dir) const;

	// 開いていれば閉める、閉じていれば開ける
	void Toggle(int index);

	// 敵が扉を開ける(条件を満たす扉だけ開く)
	void EnemyOpen(
		const VECTOR& enemyPos, bool canOpenHide, const VECTOR& playerPos);

	// 閉じているか(開きかけでも閉じているとみなす)
	bool IsClosed(int index) const;

	// 閉じた個室・ロッカーの扉の中に隠れているか
	bool IsHidden(const BodyCollision& body, const VECTOR& pos) const;

	// ドア口の近くの位置を、開いた板が空けた幅の真ん中に合わせて返す(なければそのまま)
	VECTOR AdjustGatePos(const VECTOR& pos) const;

private:

	// 速さ(1秒で何回分開くか)
	static constexpr float OPEN_SPEED = 2.0f;

	// 引き戸が動く距離
	static constexpr float SLIDE_DIST = 100.0f;

	// 板の名前の末尾("_L"か"_R")の文字数。組の名前を作るときに削る
	static constexpr size_t PAIR_SUFFIX_LEN = 2;

	// 開き戸の開く角度(度)w
	static constexpr float HINGE_OPEN_DEG = 90.0f;

	// 開く向きが逆なら -1.0f にする(Blender→DxLibで反転しているとき用)
	static constexpr float HINGE_SIGN = -1.0f;
	static constexpr float SLIDE_SIGN = -1.0f;

	// 視線の届く距離
	static constexpr float AIM_REACH = 200.0f;

	// 開いている扉を狙うときに、視線を太らせる幅(視線の先で、上下左右にずらす距離)
	static constexpr float OPEN_AIM_MARGIN = 15.0f;

	// 視線の本数(真ん中の1本と、上下左右の4本)
	static constexpr int AIM_RAY_NUM = 5;

	// 視線の向きが真上や真下に近いとき、横の向きを作れないので、これより小さければ代わりを使う
	static constexpr float AIM_MIN_SIZE = 0.001f;

	// 敵が扉に触れられる距離
	static constexpr float ENEMY_OPEN_DIST = 200.0f;

	// 個室・ロッカーの扉を開ける条件
	static constexpr float HIDE_PLAYER_DIST = 200.0f;	// 扉とプレイヤーの距離
	static constexpr float HIDE_VERY_CLOSE = 250.0f;	// 敵とプレイヤーが「とても近い」距離

	// 当たり判定のきめ細かさ(扉は小さいので小さめ)
	static constexpr int COLL_DIV = 4;

	// フレーム名の頭の文字
	static const char* const SLIDE_PREFIX;
	static const char* const HINGE_PREFIX;
	static const char* const LOCKER_PREFIX;

	// 向きの情報(Blenderから書き出したもの)
	static const char* const JSON_PATH;

	// 目標位置を合わせるドア口の範囲(横は入口の中心から、奥行きは壁から)
	static constexpr float GATE_SIDE_RANGE = 120.0f;
	static constexpr float GATE_DEPTH_RANGE = 350.0f;

	// 敵がそばにいると見なして、閉められなくする時間(秒)
	static constexpr float ENEMY_GUARD_SEC = 0.5f;

	struct DOOR
	{
		int frame_;
		TYPE type_;
		float sign_;		// 開く向き(+1 / -1)
		float rate_;		// 0:閉 ? 1:開
		bool isOpenTarget_;	// 開こうとしているか
		MATRIX base_;		// 閉じているときの行列
		VECTOR pos_;		// 閉じているときの位置
		std::string pair_;	// 左右の板の組の名前(同じ入口なら同じ。引き戸のみ)
		float enemyGuard_;	// 敵がそばにいると見なして、閉められなくする時間(秒)
	};

	int modelId_;
	std::vector<DOOR> doors_;

	void LoadFrames(void);
	void ApplyPose(const DOOR& door);
	bool IsMoving(const DOOR& door) const;
	bool IsPartnerOpen(const DOOR& door) const;
	void UpdateClosedFrames(void);
	static float HorizontalDist(const VECTOR& a, const VECTOR& b);

	// 同じ階で、水平の距離が近いか
	static bool IsNear(const VECTOR& a, const VECTOR& b, float dist);

	// 同じ組の中で、posにいちばん近い板か
	bool IsNearestLeaf(const DOOR& door, const VECTOR& pos) const;

};