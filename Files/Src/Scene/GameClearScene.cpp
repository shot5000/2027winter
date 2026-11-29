#include <cstdio>
#include <cstring>
#include <DxLib.h>
#include "../Common/GameResult.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "GameClearScene.h"

GameClearScene::GameClearScene(void) : SceneBase()
{
}

GameClearScene::~GameClearScene(void)
{
}

void GameClearScene::Init(void)
{
}

void GameClearScene::Update(void)
{
	// スペースキーでショップへ
	if (InputManager::GetInstance().IsTrgDown(KEY_INPUT_SPACE))
	{
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::SHOP);
	}
}

void GameClearScene::Draw(void)
{
	// 画面の大きさと中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;

	// 上に、大きい文字でゲームクリア(あとで元の大きさに戻す)
	int oldFontSize_ = GetFontSize();
	SetFontSize(TITLE_FONT_SIZE);
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * TITLE_Y_RATE),
		TITLE_TEXT, TITLE_COLOR);
	SetFontSize(oldFontSize_);

	// 金額(今のGetMoneyは、稼いだお金も含んだ合計)
	int earned_ = GameResult::GetEarned();
	int total_ = GameResult::GetMoney();
	int have_ = total_ - earned_;

	// 稼いだお金、現在の所持金、合わせた金額を、縦に並べる
	int rowTop_ = static_cast<int>(screenH_ * ROW_Y_RATE);
	DrawMoneyRow(centerX_, rowTop_, EARNED_LABEL, earned_, NORMAL_COLOR);
	DrawMoneyRow(centerX_, rowTop_ + ROW_ADD_Y, HAVE_LABEL, have_, NORMAL_COLOR);

	// 合計の上に、線を引く
	int totalY_ = rowTop_ + ROW_ADD_Y * 2;
	DrawLine(
		centerX_ - ROW_W / CENTER_DIV, totalY_ + LINE_OFFSET_Y,
		centerX_ + ROW_W / CENTER_DIV, totalY_ + LINE_OFFSET_Y, LINE_COLOR);
	DrawMoneyRow(centerX_, totalY_, TOTAL_LABEL, total_, TOTAL_COLOR);

	// 下に、ショップへ進む案内
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * HINT_Y_RATE),
		HINT_TEXT, NORMAL_COLOR);
}

void GameClearScene::Release(void)
{
}

void GameClearScene::DrawMoneyRow(
	int centerX, int posY, const char* label, int money,
	unsigned int color) const
{
	int left_ = centerX - ROW_W / CENTER_DIV;
	int right_ = centerX + ROW_W / CENTER_DIV;

	// 左に名前
	DrawString(left_, posY, label, color);

	// 右に金額(右端にそろえる)
	char text_[TEXT_BUF_SIZE];
	snprintf(text_, sizeof(text_), MONEY_TEXT, money);
	int textW_ = GetDrawStringWidth(text_, static_cast<int>(strlen(text_)));
	DrawString(right_ - textW_, posY, text_, color);
}

void GameClearScene::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	// 文字を左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}