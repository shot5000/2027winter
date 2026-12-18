#pragma once
#include <memory>
#include <vector>
#include <DxLib.h>
#include "EnemyBase.h"
#include "EnemyRoute.h"
class ItemManager;
class DoorManager;

class EnemyManager
{

public:

	// 最初に出すGhostの数
	static constexpr int INIT_GHOST_NUM = 2;

	// 敵が追加される間隔(秒)
	static constexpr float SPAWN_INTERVAL_SEC = 90.0f;

	// 1回で追加する数
	static constexpr int SPAWN_ADD_NUM = 2;

	// 敵がこの数以上のときは追加しない
	static constexpr int SPAWN_STOP_NUM = 4;

	// 出現する敵の確率(%)。Blindは残り
	static constexpr int PERCENT_MAX = 100;
	static constexpr int GHOST_RATE = 70;
	static constexpr int ANATOMY_RATE = 10;

	// プレイヤーからこの距離以上離れた点に出す
	static constexpr float SPAWN_MIN_DIST = 1500.0f;

	// ほかの敵からこの距離以上離れた点に出す
	static constexpr float SPAWN_ENEMY_GAP = 300.0f;

	// 出現できる床の高さ(階段の途中の点は除く)
	static constexpr float FLOOR_Y_1F = 0.0f;
	static constexpr float FLOOR_Y_2F = 350.0f;
	static constexpr float FLOOR_Y_RANGE = 10.0f;

	// 向きをランダムにするときの分割数
	static constexpr int ANGLE_DIV = 360;

	// 当たり判定を表示するか(確認が終わったら false にする)
	static constexpr bool DEBUG_DRAW = true;
	
	// マイクロ秒を秒に直すための割る数
	static constexpr float MICRO_SEC_TO_SEC = 1000000.0f;

	// 1フレームの経過時間の上限(秒)
	static constexpr float DELTA_TIME_MAX = 0.1f;

	// ボイスが聞こえる距離と、遠いときの最小の音量
	static constexpr float VOICE_MAX_DIST = 2000.0f;
	static constexpr float VOICE_MIN_RATE = 0.2f;

	// コンストラクタ
	EnemyManager(void);

	// デストラクタ
	~EnemyManager(void);

	// 初期化(プレイヤーの初期位置を受け取る)
	void Init(const VECTOR& playerPos);

	// 更新(追いかける相手の位置を受け取る)
	void Update(const VECTOR& targetPos);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

	// どれかの敵がプレイヤーに触れているか
	bool IsHitPlayer(
		const BodyCollision& playerBody, const VECTOR& playerPos) const;

	// 攻撃に当たった敵に、ダメージを与える(体力が0になった敵は倒れる)
	void DamageHitEnemies(const ItemManager& itemManager);

	// 追う相手(プレイヤー)が隠れているかを、全員に伝える
	void SetTargetHidden(bool isHidden);

	// 敵が扉を開ける(近くの扉を、ルールに合えば開く)
	void OpenDoors(DoorManager& doorMng, const VECTOR& playerPos);

	// 追跡中の敵のうち、一番近い敵との距離を求める(追跡中の敵がいなければfalse)
	bool GetNearestChaseDist(const VECTOR& pos, float& outDist) const;

	// 倒した敵の数
	int GetDefeatCount(void) const;

private:

	// 出す敵の種類
	enum class TYPE
	{
		GHOST,
		ANATOMY,
		BLIND,
	};

	// 前回の時刻(経過時間を求めるため)
	LONGLONG preTime_;

	// 共通の巡回する道
	std::vector<EnemyRoute::POINT_DATA> route_;

	// 前回の追加からの経過時間(秒)
	float spawnTimer_;

	// 倒した敵の数
	int defeatCount_;

	// 時間を数えて、時間になったら敵を追加する
	void UpdateSpawn(const VECTOR& playerPos);

	// 敵を1体出す(出せる点がなければ出さない)
	void Spawn(const VECTOR& playerPos, TYPE type);

	// 出現できる点を探す(見つかったらtrue)
	bool FindSpawnPos(const VECTOR& playerPos, VECTOR& outPos) const;

	// 確率で種類を決める
	TYPE RollType(void) const;

	// 出現できる高さか
	bool IsFloorHeight(float y) const;

	// ほかの敵に近すぎるか
	bool IsNearEnemy(const VECTOR& pos) const;

	// 確認用：ログに出す地点の数
	static constexpr size_t DEBUG_LOG_POINT_NUM = 5;

	// 敵の配列(種類が違っても、EnemyBaseとしてまとめて持つ)
	std::vector<std::unique_ptr<EnemyBase>> enemies_;

	// 倒れた敵を、後始末して、配列から外す
	void RemoveDefeated(void);

	// 発見したときのボイスを鳴らす
	void PlayVoice(const EnemyBase& enemy) const;

};