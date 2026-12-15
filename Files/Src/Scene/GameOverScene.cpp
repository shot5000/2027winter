#include <algorithm>
#include <cstring>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "GameOverScene.h"

GameOverScene::GameOverScene(void) : SceneBase()
{
	timer_ = 0.0f;
	messageIndex_ = 0;
}

GameOverScene::~GameOverScene(void)
{
}

void GameOverScene::Init(void)
{
	timer_ = 0.0f;

	// 添える一言を、ランダムに選ぶ
	messageIndex_ = GetRand(MESSAGE_COUNT - 1);
}

void GameOverScene::Update(void)
{
	timer_ += SceneManager::GetInstance().GetDeltaTime();

	// 表示が出そろうまでは、押してもタイトルへ進まない(押しっぱなしで消えないように)
	if (timer_ < INPUT_WAIT_SEC)
	{
		return;
	}

	// スペースキーでタイトルへ
	InputManager& input_ = InputManager::GetInstance();
	if (input_.IsTrgDown(KEY_INPUT_SPACE) || input_.IsTrgDown(KEY_INPUT_RETURN))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
	}
}

void GameOverScene::Draw(void)
{
	// 画面の大きさと中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;

	// 上に、大きい文字で業務失敗(少しずつ濃くする。あとで元の大きさに戻す)
	int oldFontSize_ = GetFontSize();
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, ToAlpha(timer_, 0.0f, TITLE_FADE_SEC));
	SetFontSize(TITLE_FONT_SIZE);
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * TITLE_Y_RATE),
		TITLE_TEXT, TITLE_COLOR);
	SetFontSize(oldFontSize_);

	// その下に、一言(少し遅れて、少しずつ濃くする)
	SetDrawBlendMode(DX_BLENDMODE_ALPHA,
		ToAlpha(timer_, MESSAGE_DELAY_SEC, MESSAGE_FADE_SEC));
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * MESSAGE_Y_RATE),
		MESSAGE_TEXT[messageIndex_], MESSAGE_COLOR);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 下に、タイトルへ戻る案内(操作を受け付けるようになってから出す)
	if (timer_ >= INPUT_WAIT_SEC)
	{
		DrawCenterString(
			centerX_, static_cast<int>(screenH_ * HINT_Y_RATE),
			HINT_TEXT, HINT_COLOR);
	}
}

void GameOverScene::Release(void)
{
}

int GameOverScene::ToAlpha(float elapsed, float delay, float fade)
{
	// 時間が0なら、最初から最大の濃さにする
	if (fade <= 0.0f)
	{
		return ALPHA_MAX;
	}

	float rate_ = (elapsed - delay) / fade;
	rate_ = (std::min)((std::max)(rate_, 0.0f), 1.0f);
	return static_cast<int>(ALPHA_MAX * rate_);
}

void GameOverScene::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	// 文字の幅を測って、左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}