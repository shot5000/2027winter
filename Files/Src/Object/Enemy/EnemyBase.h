#pragma once
#include <DxLib.h>
#include "../Collision/BodyCollision.h"
#include "EnemySensor.h"
#include "EnemyParam.h"
#include "EnemyRoute.h"
#include "EnemyStuck.h"
class DoorManager;

class EnemyBase
{

public:

	// これより近いときは動かない(向きが決まらないので)
	static constexpr float ARRIVE_DIST = 1.0f;

	// 最初の体力
	static constexpr int DEFAULT_HP = 3;

	// 攻撃を受けて怯む時間(秒)。この間は動かず、続けてダメージも受けない
	static constexpr float STUN_TIME = 0.2f;

	// 赤く点滅する間隔(秒)
	static constexpr float BLINK_INTERVAL = 0.1f;

	// 点滅の、赤と通常を切り替えるための割る数
	static constexpr int BLINK_DIV = 2;

	// モデルの色にかける割合(通常のとき、赤く光っているとき)
	static constexpr COLOR_F NORMAL_COLOR_SCALE = { 1.0f, 1.0f, 1.0f, 1.0f };
	static constexpr COLOR_F FLASH_COLOR_SCALE = { 1.0f, 0.2f, 0.2f, 1.0f };

	// コンストラクタ(置く座標、体の形、最初の向きを受け取る)
	EnemyBase(
		const VECTOR& pos,
		const BodyCollision::PARAM& bodyParam,
		float angleY);

	// デストラクタ
	virtual ~EnemyBase(void);

	// 初期化
	virtual void Init(void);

	// 更新(敵ごとの動きのあとに、壁・重力・地面の判定をする)
	void Update(const VECTOR& targetPos);

	// 描画(敵ごとに見た目が違うので、必ず子クラスで作る)
	virtual void Draw(void) = 0;

	// 当たり判定の表示(確認用)
	virtual void DrawDebug(void) const;

	// 解放
	virtual void Release(void);

	// プレイヤーに触れているか
	bool IsHitPlayer(
		const BodyCollision& playerBody, const VECTOR& playerPos) const;

	// 座標の取得
	const VECTOR& GetPos(void) const;

	// 生きているか
	bool IsAlive(void) const;

	// ダメージを受ける(体力が0になったら倒れる。怯んでいる間は受けない)
	void Damage(int damage);

	// すぐに倒す
	void Defeat(void);

	// 当たり判定の取得
	const BodyCollision& GetBody(void) const;

	// 攻撃力(プレイヤーに与えるダメージ。プレイヤーに体力ができたら使う)
	int GetAttackPower(void) const;

	// 追う相手が隠れているかを、索敵に伝える
	void SetTargetHidden(bool isHidden);

	// 隠れた相手を追って、扉を開けに行く状態か(検知中で、隠れ範囲の中にいる)
	bool CanOpenHideDoor(const VECTOR& targetPos) const;

	// 全員共通の巡回する道を渡す
	void SetRoute(const std::vector<EnemyRoute::POINT_DATA>& points);

	// 扉の状態を渡す(ドア口を通るときに使う)
	void SetDoorManager(const DoorManager* doorMgr);

	// 追跡中か(プレイヤーを発見しているか)
	bool IsChasing(void) const { return sensor_.IsChasing(); }

	// 鳴き声を出す合図を読む(読むと、合図は消える。初期では出さない)
	virtual bool PopVoiceEvent(void) { return false; }

	// お札でしか倒せない敵か(初期では false)
	virtual bool IsHurtByTalismanOnly(void) const { return false; }

protected:

	// 確認用の表示：頭の上の高さ、文字の色、線の色
	static constexpr float DEBUG_TEXT_OFFSET_Y = 250.0f;
	static constexpr unsigned int DEBUG_TEXT_COLOR = 0xffffff;
	static constexpr unsigned int DEBUG_LINE_COLOR = 0xff00ff;

	// 同じ階とみなす高さの差(プレイヤーの目の高さと、敵の足元との差)
	static constexpr float SAME_FLOOR_RANGE = 200.0f;

	// 敵が相手を見る目の高さ(足元から)
	static constexpr float EYE_HEIGHT = 90.0f;

	// 座標(足元)
	VECTOR pos_;

	// 向き(Y軸の角度)
	float angleY_;

	// 頭が向いている向きのずれ(角度0のときの頭の向きと、+Z方向との差)
	float frontOffset_;

	// 当たり判定
	BodyCollision body_;

	// 索敵(使う敵だけ、子クラスのコンストラクタで Init する)
	EnemySensor sensor_;

	// 索敵中と検知中の、移動の速さ(1秒あたりに進む距離)
	float searchSpeed_;
	float chaseSpeed_;

	// 攻撃力
	int attackPower_;
	
	// 1フレームの秒数(60FPS)
	static constexpr float FRAME_SEC = 1.0f / 60.0f;

	// 全員共通の道を歩くための部品
	EnemyRoute route_;
	EnemyStuck stuck_;
	const DoorManager* doorMgr_;

	// 追跡していたか(追跡のあと、近い地点から巡回に戻るために使う)
	bool isChased_;

	// 追う相手が隠れているか
	bool isTargetHidden_;

	// JSONで決めた性能を、まとめて反映する(体力、速さ、攻撃力)
	void ApplyParam(const EnemyParam& param);

	// 向いている方向へ、真っすぐ進む(速さが0以下なら動かない)
	void MoveForward(float speed);

	// 敵ごとの動き。判定の前に呼ばれる(怯んでいる間は呼ばれない)
	// 初期では、索敵の状態に応じて UpdateSearch / UpdateChase を呼ぶ
	virtual void UpdateProcess(const VECTOR& targetPos);

	// 索敵中の動き(初期では、索敵時の速さで前へ進む。速さが0ならその場で停止)
	virtual void UpdateSearch(const VECTOR& targetPos);

	// 検知中の動き(初期では、発見時の速さで、相手のほうへ真っすぐ進む)
	virtual void UpdateChase(const VECTOR& targetPos);

	// 相手のほうへ頭を向けて、真っすぐ進む
	void ChaseStraight(const VECTOR& targetPos, float speed);

	// 索敵範囲の描画(子クラスの Draw から呼ぶ)
	void DrawSensor(void) const;

	// 頭が向いている向き(水平方向のベクトル)
	VECTOR GetFrontDir(void) const;

	// 角度から、水平方向の向きのベクトルを求める
	static VECTOR GetDirXZ(float angleY);

	// 前フレームからの経過時間(秒)
	float GetDeltaTime(void) const;

	// 怯んでいるか
	bool IsStun(void) const;

	// 今のモデルの色にかける割合(怯んでいる間は、赤と通常を交互にする)
	// 子クラスの Draw で、MV1SetDifColorScale に渡して使う
	COLOR_F GetColorScale(void) const;

	// 今向かう位置(ドア口では、空いた幅に合わせる)
	VECTOR GetRouteTarget(void) const;

	// 道があれば、道に沿って巡回して true を返す(なければ何もせず false)
	bool UpdatePatrol(void);

	// 追跡中に引っかかったら、道を使って回り込む。回り込んで動かしたときは true
	bool UpdateChaseDetour(const VECTOR& targetPos);

	// 相手が見えるか(違う階の相手や、壁・閉じた扉の向こうの相手は見えない)
	bool CanSeeTarget(const VECTOR& targetPos) const;

	// 追う相手が隠れているか
	bool IsTargetHidden(void) const { return isTargetHidden_; }

private:

	// 生きているか
	bool isAlive_;

	// 体力
	int hp_;

	// 怯んでいる残り時間(秒)
	float stunTimer_;

};