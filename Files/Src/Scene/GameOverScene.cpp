#include <cstring>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "GameOverScene.h"

GameOverScene::GameOverScene(void) : SceneBase()
{
}

GameOverScene::~GameOverScene(void)
{
}

void GameOverScene::Init(void)
{
}

void GameOverScene::Update(void)
{
	// スペースキーでタイトルへ
	if (InputManager::GetInstance().IsTrgDown(KEY_INPUT_SPACE))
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
	int centerY_ = screenH_ / CENTER_DIV;

	// 中央に、大きい文字でゲームオーバー(あとで元の大きさに戻す)
	int oldFontSize_ = GetFontSize();
	SetFontSize(TITLE_FONT_SIZE);
	DrawCenterString(
		centerX_, centerY_ - TITLE_FONT_SIZE / CENTER_DIV,
		TITLE_TEXT, TITLE_COLOR);
	SetFontSize(oldFontSize_);

	// 下に、タイトルへ戻る案内
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * HINT_Y_RATE),
		HINT_TEXT, HINT_COLOR);
}

void GameOverScene::Release(void)
{
}

void GameOverScene::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	// 文字の幅を測って、左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}