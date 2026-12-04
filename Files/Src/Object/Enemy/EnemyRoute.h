#pragma once
#include <vector>
#include <DxLib.h>

// 敵が巡回する道(地点とつながり)。
// 今いる地点から3?5個先まで歩き、着いたら確率で待機か移動を選ぶ
class EnemyRoute
{

public:

	// 道のJSONの場所
	static constexpr const char* ROUTE_FILE = "Data/Json/EnemyRoute.json";

	// 地点に着いたとみなす距離(水平)
	static constexpr float ARRIVE_DIST = 30.0f;

	// 地点1つに書く数字の数(x, y, z)
	static constexpr int POS_ELEMENT_NUM = 3;

	// 確認用の表示：球の半径、分割数、床からの高さ、色(向かっている地点は色を変える)
	static constexpr float DEBUG_RADIUS = 20.0f;
	static constexpr int DEBUG_DIV_NUM = 12;
	static constexpr float DEBUG_OFFSET_Y = 30.0f;
	static constexpr unsigned int DEBUG_COLOR = 0x00ff00;
	static constexpr unsigned int DEBUG_TARGET_COLOR = 0xffff00;

	// 地点1つ分(場所と、つながっている地点の番号)
	struct POINT_DATA
	{
		VECTOR pos_;
		std::vector<int> next_;
	};

	// 歩いているか、待っているか
	enum class STATE
	{
		WALK,
		WAIT,
	};

	// コンストラクタ
	EnemyRoute(void);

	// デストラクタ
	~EnemyRoute(void);

	// JSONから、全員共通の道を読む(読めなければ空)
	static std::vector<POINT_DATA> Load(void);

	// 道を決める(posにいちばん近い地点から始める)
	void Init(const std::vector<POINT_DATA>& list_, const VECTOR& pos);

	// 道が決まっていないか
	bool IsEmpty(void) const;

	// 待機中か(待機中は、敵をその場で止める)
	bool IsWaiting(void) const;

	// 今向かっている地点
	const VECTOR& GetTarget(void) const;

	// 今の地点に着いていたら次を決める。待機中は時間を進める
	void Update(const VECTOR& pos, float deltaSec);

	// 実際に向かっている位置(ドア口で合わせた位置など)で、到着を調べる
	void Update(const VECTOR& pos, float deltaSec, const VECTOR& targetPos);

	// posにいちばん近い地点から、歩き直す
	void SelectNearest(const VECTOR& pos);

	// 地点の球と、地点をつなぐ線を描く(確認用)
	void DrawDebug(void) const;

	// 回り込み中か
	bool IsDetouring(void) const;

	// posに近い地点から、goalPosに近い地点まで、つながりをたどって歩き始める
	void BeginDetour(const VECTOR& pos, const VECTOR& goalPos);

private:

	// 無効な地点の番号
	static constexpr int NO_POINT = -1;

	// 一度に歩く地点の数(最小、最大)
	static constexpr int STEP_MIN = 3;
	static constexpr int STEP_MAX = 5;

	// 着いたあとに待機を選ぶ確率(百分率)
	static constexpr int PERCENT_MAX = 100;
	static constexpr int WAIT_PERCENT = 10;

	// 待機する秒数(最小、最大)
	static constexpr float WAIT_SEC_MIN = 3.0f;
	static constexpr float WAIT_SEC_MAX = 5.0f;

	// 待機の秒数を決める乱数の細かさ
	static constexpr int RANDOM_RESOLUTION = 1000;

	// 地点の一覧
	std::vector<POINT_DATA> points_;

	// 今歩いている道(地点の番号の並び)
	std::vector<int> route_;

	// 道の中で、次に向かう位置
	size_t routeIdx_;

	// 今立っている地点と、ひとつ前の地点
	int nowId_;
	int prevId_;

	// 待機の残り秒数
	float waitSec_;

	// 今の状態
	STATE state_;

	// 回り込み中か
	bool detour_;

	// 今向かっている地点の番号
	int GetTargetId(void) const;

	// idの次に行く地点を、つながりから選ぶ(prevには戻らない)
	int ChooseNext(int id_, int prev_) const;

	// 3?5個先までの道を作って、歩き始める
	void BeginWalk(void);

	// 道の最後に着いたとき、待機か移動を決める
	void OnArrive(void);

	// 待機する秒数を、3?5秒の間で決める
	float RandomWaitSec(void) const;

	// 水平方向の距離
	static float HorizontalDist(const VECTOR& a, const VECTOR& b);

	// posにいちばん近い地点の番号(高さも見る)
	int FindNearest(const VECTOR& pos) const;

	// from_からto_までの最短の道(地点の番号の並び。なければ空)
	std::vector<int> FindPath(int from_, int to_) const;

	// 3次元の距離
	static float Distance3D(const VECTOR& a, const VECTOR& b);

};