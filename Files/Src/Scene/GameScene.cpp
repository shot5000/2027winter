#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include <DxLib.h>
#include "../Common/GameResult.h"
#include "../Manager/Camera.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/ParamManager.h"
#include "../Object/Collision/BodyCollision.h"
#include "../Object/Stage/Stage.h"
#include "../Object/Player.h"
#include "../Object/Noise/NoiseManager.h"
#include "../Manager/Audio/AudioManager.h"
#include "../Manager/ResourceManager.h"
#include "GameScene.h"

GameScene::GameScene(void) : SceneBase(), backMenu_(BACK_TEXT), pauseMenu_(RESUME_TEXT)
{
	grid_ = nullptr;
	stage_ = nullptr;
	player_ = nullptr;
	dirtManager_ = nullptr;
	enemyManager_ = nullptr;
	timeLeft_ = TIME_LIMIT;
	aimedDoor_ = -1;
	preTime_ = 0;
	aimedFloorItem_ = FloorItemManager::NO_ITEM;
	runNoiseTimer_ = 0.0f;
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	// 敵とアイテムの性能(JSON)を、最新の内容に読み直す(ゲームを始めるたびに)
	ParamManager::GetInstance().Load();

	// 稼いだ額を0に戻して、制限時間を最初に戻す(所持金は持ち越す)
	GameResult::ResetEarned();
	timeLeft_ = TIME_LIMIT;

	// 前のゲームの音を消す
	NoiseManager::Reset();

	runNoiseTimer_ = 0.0f;

	// カメラを操作できるモードにして、最初の位置に戻す
	Camera* camera_ = SceneManager::GetInstance().GetCamera();
	camera_->ChangeMode(Camera::MODE::FREE);
	camera_->ResetState();

	// ステージ初期化
	stage_ = new Stage();
	stage_->Init();

	// プレイヤー初期化
	player_ = new Player();
	player_->Init();

	// 汚れの生成
	dirtManager_ = new DirtManager();
	dirtManager_->Init();

	// 敵の生成
	enemyManager_ = new EnemyManager();
	enemyManager_->Init(player_->GetPos());

	// アイテムの初期化
	itemManager_.Init();

	// 購入したアイテムを、購入順にスロットへ入れる。入りきらない分は、昇降口の床に置く
	floorItems_.Init();
	aimedFloorItem_ = FloorItemManager::NO_ITEM;
	int dropCount_ = 0;
	for (int id_ : GameResult::GetPurchased())
	{
		auto item_ = ItemManager::Create(static_cast<ItemManager::ITEM_ID>(id_));
		if (item_ == nullptr || itemManager_.AddItem(item_))
		{
			continue;
		}

		floorItems_.Add(std::move(item_), FloorItemManager::GetStartPos(dropCount_));
		dropCount_++;
	}

	// ドアの初期化
	goal_.Init();

	// 当たり判定にステージのモデルを教える(カメラも敵も共通)
	BodyCollision::SetStageModel(stage_->GetModelId());

	// 扉(ステージのモデルが決まってから)
	doorMng_.Init(stage_->GetModelId());
	aimedDoor_ = -1;
	preTime_ = GetNowHiPerformanceCount();

	// 音の初期化
	gameSound_.Init();
}

void GameScene::Update(void)
{

	InputManager& input_ = InputManager::GetInstance();

	// 設定が開いている間は、設定だけ動かす(閉じたら、設定にカーソルを合わせて戻る)
	if (settingMenu_.IsOpen())
	{
		if (settingMenu_.Update() == SettingMenu::RESULT::CLOSE)
		{
			pauseMenu_.Open(PauseMenu::CHOICE::SETTING);
		}
		return;
	}

	// 操作説明が開いている間も、同じ
	if (guideMenu_.IsOpen())
	{
		if (guideMenu_.Update() == GuideMenu::RESULT::CLOSE)
		{
			pauseMenu_.Open(PauseMenu::CHOICE::GUIDE);
		}
		return;
	}

	// タイトルに戻る確認が出ている間は、選択肢だけ動かす
	if (backMenu_.IsOpen())
	{
		UpdateBackMenu();
		return;
	}

	// ESCメニューが出ている間は、選択肢だけ動かす
	if (pauseMenu_.IsOpen())
	{
		UpdatePauseMenu();
		return;
	}

	// ESCキーで、メニューを開く
	if (input_.IsTrgDown(KEY_INPUT_ESCAPE))
	{
		pauseMenu_.Open();

		// カメラの操作を止めて、マウスカーソルを表示する。足音とハートも止める
		SceneManager::GetInstance().GetCamera()->ChangeMode(Camera::MODE::FIXED_POINT);
		StopFootstep();
		gameSound_.Release();
		return;
	}

#ifdef _DEBUG
	// Zキーでクリアへ
	if (input_.IsTrgDown(KEY_INPUT_Z))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME_CLEAR);
		return;
	}

	// Xキーでゲームオーバーへ
	if (input_.IsTrgDown(KEY_INPUT_X))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME_OVER);
		return;
	}
#endif

	// 制限時間を進めて、時間切れになったら、クリアへ
	timeLeft_ -= SceneManager::GetInstance().GetDeltaTime();
	if (timeLeft_ <= 0.0f)
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME_CLEAR);
		return;
	}

	// 音の更新(古い音を消す。確認の選択肢が出ている間は進まない)
	NoiseManager::Update(SceneManager::GetInstance().GetDeltaTime());

	// ステージ更新
	stage_->Update();

	// プレイヤー更新
	player_->Update();

	// 走っている間の音
	UpdateRunNoise();

	// 歩く音、走る音
	UpdateFootstep();

	// アイテムの更新(スロットの選択、左クリックでの攻撃)
	itemManager_.Update();

	// 持っているアイテムによって、歩く速さを変える
	SceneManager::GetInstance().GetCamera()->SetMoveSpeedRate(
		itemManager_.GetMoveSpeedRate());

	// 汚れの掃除(掃除できるアイテムを持っているとき、Eの長押し)。消したらお金を得る
	int reward_ = dirtManager_->Update(
		itemManager_.CanClean(), itemManager_.GetCleanTime(),
		itemManager_.GetCleanReach());
	GameResult::AddMoney(reward_);

	// 汚れを消したら、音を出して、使ったアイテムの耐久力を減らす
	if (reward_ > 0)
	{
		NoiseManager::Emit(
			SceneManager::GetInstance().GetCamera()->GetPos(),
			NoiseManager::CLEAN_BASE_RADIUS * itemManager_.GetCleanVolume());
		itemManager_.ConsumeCleanDurability();
	}

	// ドアをEの長押しで開けたら、クリアへ
	if (goal_.Update())
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME_CLEAR);
		return;
	}

	// 敵の更新(プレイヤーの位置を渡す)
	Camera* camera_ = SceneManager::GetInstance().GetCamera();

	// 閉じたロッカーや個室の中なら、敵は新しく見つけず、遠い敵は追跡が切れる
	const VECTOR& playerPos_ = camera_->GetPos();
	bool isHidden_ = doorMng_.IsHidden(camera_->GetBody(), playerPos_);
	enemyManager_->SetTargetHidden(isHidden_);
	enemyManager_->Update(playerPos_);

	// ゲーム中の音(ドアノック、風、追われているときのハート)
	float chaseDist_ = 0.0f;
	bool isChased_ = enemyManager_->GetNearestChaseDist(playerPos_, chaseDist_);
	gameSound_.Update(playerPos_, isChased_, chaseDist_);

	// 床のアイテムを拾う、捨てる
	UpdateFloorItem();

	// 扉の更新
	UpdateDoor();

	// 敵が扉を開ける
	enemyManager_->OpenDoors(doorMng_, playerPos_);

	// 攻撃に当たった敵に、ダメージを与える
	enemyManager_->DamageHitEnemies(itemManager_);

	// 敵に触れたら、ゲームオーバーへ
	if (enemyManager_->IsHitPlayer(camera_->GetBody(), playerPos_))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME_OVER);
		return;
	}
}

void GameScene::Draw(void)
{

	// ステージ描画
	stage_->Draw();

	// プレイヤー描画
	player_->Draw();

	// 汚れの描画
	dirtManager_->Draw();

	// 床のアイテムの描画
	floorItems_.Draw();

	// ドアの描画
	goal_.Draw();

	// 敵の描画
	enemyManager_->Draw();

	// 攻撃の描画
	itemManager_.DrawAttack();

#ifdef _DEBUG
	// 仮の表示
	DrawString(0, 100, "GameScene", 0xffffff);
#endif

	// 掃除した数、所持金、残り時間の表示
	DrawCleanCount();
	DrawMoney();
	DrawTime();

	// アイテムスロット
	itemManager_.DrawSlot();

	// 照準と操作表示は、ゲームが動いているときだけ(最後に描いて手前に出す)
	if (!IsMenuOpen())
	{
		DrawCrosshair();
		DrawPrompt();
		DrawDoorPrompt();
	}

	// メニュー(出ているときだけ描かれる。いちばん手前)
	pauseMenu_.Draw();
	settingMenu_.Draw();
	guideMenu_.Draw();
	backMenu_.Draw();
}

void GameScene::Release(void)
{
	// 今回の結果を記録する(クリア画面の評価に使う)
	GameResult::SetStats(
		enemyManager_->GetDefeatCount(), dirtManager_->GetCleanCount());

	// 扉(ステージを消す前に)
	doorMng_.Release();

	// ステージ解放
	stage_->Release();
	delete stage_;

	// プレイヤー解放
	player_->Release();
	delete player_;

	// 汚れ解放
	delete dirtManager_;

	// 敵解放
	enemyManager_->Release();
	delete enemyManager_;

	// アイテム解放
	itemManager_.Release();

	// 床のアイテム解放
	floorItems_.Release();

	// 購入したアイテムは、持ち越せない
	GameResult::ClearPurchased();

	// 音を消す
	NoiseManager::Reset();

	// ゲームの音を解放
	StopFootstep();
	gameSound_.Release();

	// ステージを消した後に、当たり判定から外す
	BodyCollision::SetStageModel(BodyCollision::NO_MODEL);

	// ゲームシーンの外では、カメラを自由に動かさない
	SceneManager::GetInstance().GetCamera()->ChangeMode(Camera::MODE::FIXED_POINT);
}

void GameScene::DrawCrosshair(void)
{
	// 画面の中心を求める
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;

#ifdef _DEBUG
	// 中心に塗りつぶしの円(点)を描く
	DrawCircle(centerX_, centerY_, CROSSHAIR_RADIUS, CROSSHAIR_COLOR, TRUE);
#endif
}

void GameScene::DrawPrompt(void)
{
	// ドアを狙っているときは、ドアを開ける案内(どのアイテムでも開けられる)
	if (goal_.IsAiming())
	{
		DrawPromptText(GOAL_PROMPT_TEXT);
		DrawGoalGauge();
		return;
	}

	// 床のアイテムを狙っているときは、拾う案内(スロットがいっぱいなら、その案内)
	if (aimedFloorItem_ != FloorItemManager::NO_ITEM)
	{
		if (!itemManager_.HasEmptySlot())
		{
			DrawPromptText(FULL_PROMPT_TEXT);
			return;
		}

		char text_[TEXT_BUF_SIZE];
		snprintf(text_, sizeof(text_), FLOOR_PROMPT_TEXT,
			floorItems_.GetName(aimedFloorItem_));
		DrawPromptText(text_);
		return;
	}

	// 掃除できるアイテムを持っていて、汚れを狙っているときは、掃除の案内
	if (itemManager_.CanClean() && dirtManager_->IsAiming(itemManager_.GetCleanReach()))
	{
		DrawPromptText(PROMPT_TEXT);
	}
}

void GameScene::DrawCleanCount(void)
{
	// 画面左の、縦の真ん中に出す
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int posY_ = screenH_ / CENTER_DIV;

	DrawFormatString(
		COUNT_POS_X, posY_, COUNT_COLOR,
		COUNT_TEXT,
		dirtManager_->GetCleanCount(), DirtManager::DIRT_COUNT
	);
}

void GameScene::DrawMoney(void)
{
	// 所持金の文字を作る
	char text_[TEXT_BUF_SIZE];
	snprintf(text_, sizeof(text_), MONEY_TEXT, GameResult::GetMoney());

	// 文字の幅を測って、画面の右上にそろえる
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int textW_ = GetDrawStringWidth(text_, static_cast<int>(strlen(text_)));
	DrawString(screenW_ - MONEY_MARGIN_X - textW_, MONEY_POS_Y, text_, MONEY_COLOR);
}

void GameScene::DrawTime(void)
{
	if (!IS_DRAW_TIME)
	{
		return;
	}

	// 残りの秒数を、分と秒に分ける(端数は切り上げる)
	int totalSec_ = static_cast<int>(ceilf(timeLeft_));
	char text_[TEXT_BUF_SIZE];
	snprintf(text_, sizeof(text_), TIME_TEXT, totalSec_ / SEC_PER_MIN, totalSec_ % SEC_PER_MIN);

	// 文字の幅を測って、画面の上の中央にそろえる
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int textW_ = GetDrawStringWidth(text_, static_cast<int>(strlen(text_)));
	DrawString((screenW_ - textW_) / CENTER_DIV, TIME_POS_Y, text_, TIME_COLOR);
}

void GameScene::UpdateDoor(void)
{
	// 経過時間
	LONGLONG nowTime_ = GetNowHiPerformanceCount();
	float deltaTime_ = static_cast<float>(nowTime_ - preTime_) / MICRO_SEC_TO_SEC;
	preTime_ = nowTime_;
	if (deltaTime_ > DELTA_TIME_MAX)
	{
		deltaTime_ = DELTA_TIME_MAX;
	}

	Camera* camera_ = SceneManager::GetInstance().GetCamera();

	doorMng_.Update(deltaTime_);

	// 視線の向き(カメラの角度から作る)
	const VECTOR& angles_ = camera_->GetAngles();
	MATRIX mat_ = MMult(MGetRotX(angles_.x), MGetRotY(angles_.y));
	VECTOR dir_ = VTransform(VGet(0.0f, 0.0f, 1.0f), mat_);

	// 汚れやゴールを狙っているときは、そちらを優先する
	aimedDoor_ = -1;
	bool isAimDirt_ = itemManager_.CanClean()
		&& dirtManager_->IsAiming(itemManager_.GetCleanReach());
	if (isAimDirt_ || goal_.IsAiming() || aimedFloorItem_ != FloorItemManager::NO_ITEM)
	{
		return;
	}
	aimedDoor_ = doorMng_.FindAimed(camera_->GetPos(), dir_);

	// Eキーで開け閉め
	if (aimedDoor_ >= 0 && InputManager::GetInstance().IsTrgDown(KEY_INPUT_E))
	{
		doorMng_.Toggle(aimedDoor_);
	}
}

void GameScene::DrawDoorPrompt(void)
{
	if (aimedDoor_ < 0)
	{
		return;
	}

	// 画面の中心に文字をそろえて、照準の少し下に出す
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;

	int textW_ = GetDrawStringWidth(
		DOOR_PROMPT_TEXT, static_cast<int>(strlen(DOOR_PROMPT_TEXT)));
	DrawString(centerX_ - textW_ / CENTER_DIV, centerY_ + PROMPT_OFFSET_Y,
		DOOR_PROMPT_TEXT, PROMPT_COLOR);
}

void GameScene::UpdateFloorItem(void)
{
	Camera* camera_ = SceneManager::GetInstance().GetCamera();
	InputManager& input_ = InputManager::GetInstance();

	// 視線の向き(カメラの角度から作る)
	const VECTOR& angles_ = camera_->GetAngles();
	MATRIX mat_ = MMult(MGetRotX(angles_.x), MGetRotY(angles_.y));
	VECTOR dir_ = VTransform(VGet(0.0f, 0.0f, 1.0f), mat_);

	// 狙っているアイテムを、Eで拾う
	aimedFloorItem_ = floorItems_.FindAimed(camera_->GetPos(), dir_);
	if (aimedFloorItem_ != FloorItemManager::NO_ITEM
		&& input_.IsTrgDown(FloorItemManager::PICK_KEY))
	{
		floorItems_.PickUp(aimedFloorItem_, itemManager_);
	}

	// 持っているアイテムを、Gで床に置く
	if (input_.IsTrgDown(FloorItemManager::DROP_KEY))
	{
		floorItems_.DropSelected(itemManager_, camera_->GetPos(), dir_);
	}
}

void GameScene::UpdateBackMenu(void)
{
	switch (backMenu_.Update())
	{
	case PauseScene::RESULT::YES:
		// タイトルへ
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
		break;
	case PauseScene::RESULT::NO:
		// ESCメニューに戻る(タイトルに戻るにカーソルを合わせる)
		pauseMenu_.Open(PauseMenu::CHOICE::TITLE);
		break;
	default:
		break;
	}
}

void GameScene::DrawPromptText(const char* text)
{
	// 画面の中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;

	// 文字の幅を測って、左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	int drawX_ = centerX_ - textW_ / CENTER_DIV;

	// 照準の少し下に表示
	DrawString(drawX_, centerY_ + PROMPT_OFFSET_Y, text, PROMPT_COLOR);
}

void GameScene::DrawGoalGauge(void)
{
	// 長押しを始めていないときは出さない
	float rate_ = goal_.GetHoldRate();
	if (rate_ <= 0.0f)
	{
		return;
	}

	// 操作表示の下に、横長のゲージを出す
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;
	int left_ = centerX_ - GAUGE_W / CENTER_DIV;
	int top_ = centerY_ + PROMPT_OFFSET_Y + GAUGE_OFFSET_Y;

	DrawBox(left_, top_, left_ + GAUGE_W, top_ + GAUGE_H, GAUGE_BACK_COLOR, TRUE);
	DrawBox(
		left_, top_,
		left_ + static_cast<int>(GAUGE_W * rate_), top_ + GAUGE_H,
		GAUGE_COLOR, TRUE);
}

void GameScene::UpdateRunNoise(void)
{
	InputManager& input_ = InputManager::GetInstance();

	// 走っているか(左Shiftと、移動キーのどれかを押している)
	bool isRun_ = input_.IsNew(RUN_KEY) && IsMoveKeyDown();

	// 走っていないときは、次に走ったとき、すぐに音が出るようにする
	if (!isRun_)
	{
		runNoiseTimer_ = 0.0f;
		return;
	}

	// 一定の間隔で、音を出す
	runNoiseTimer_ -= SceneManager::GetInstance().GetDeltaTime();
	if (runNoiseTimer_ <= 0.0f)
	{
		NoiseManager::Emit(
			SceneManager::GetInstance().GetCamera()->GetPos(),
			NoiseManager::RUN_RADIUS);
		runNoiseTimer_ = NoiseManager::RUN_INTERVAL;
	}
}

bool GameScene::IsMoveKeyDown(void) const
{
	InputManager& input_ = InputManager::GetInstance();
	for (int key_ : MOVE_KEYS)
	{
		if (input_.IsNew(key_))
		{
			return true;
		}
	}
	return false;
}

void GameScene::UpdateFootstep(void)
{
	// 動いていないときは、止める
	if (!IsMoveKeyDown())
	{
		StopFootstep();
		return;
	}

	// 左Shiftを押していれば走る音、押していなければ歩く音
	bool isRun_ = InputManager::GetInstance().IsNew(RUN_KEY);
	ResourceManager::SRC use_ = isRun_
		? ResourceManager::SRC::DUSH : ResourceManager::SRC::WALK;
	ResourceManager::SRC other_ = isRun_
		? ResourceManager::SRC::WALK : ResourceManager::SRC::DUSH;

	AudioManager& audio_ = AudioManager::GetInstance();
	audio_.Stop(other_);
	if (!audio_.IsPlaying(use_))
	{
		audio_.Play(use_);
	}
}

void GameScene::StopFootstep(void)
{
	AudioManager::GetInstance().Stop(ResourceManager::SRC::WALK);
	AudioManager::GetInstance().Stop(ResourceManager::SRC::DUSH);
}

void GameScene::UpdatePauseMenu(void)
{
	switch (pauseMenu_.Update())
	{
	case PauseMenu::RESULT::RESUME:
		// ゲームに戻る(カメラの操作を再開する)
		SceneManager::GetInstance().GetCamera()->ChangeMode(Camera::MODE::FREE);
		break;
	case PauseMenu::RESULT::SETTING:
		settingMenu_.Open();
		break;
	case PauseMenu::RESULT::GUIDE:
		guideMenu_.Open();
		break;
	case PauseMenu::RESULT::TITLE:
		backMenu_.Open();
		break;
	default:
		break;
	}
}

bool GameScene::IsMenuOpen(void) const
{
	return pauseMenu_.IsOpen()
		|| settingMenu_.IsOpen()
		|| guideMenu_.IsOpen()
		|| backMenu_.IsOpen();
}