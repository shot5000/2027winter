#include <algorithm>
#include <cstdio>
#include <cstring>
#include <DxLib.h>
#include "../Common/GameResult.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "GameClearScene.h"

GameClearScene::GameClearScene(void) : SceneBase()
{
	step_ = STEP::HAVE;
	timer_ = 0.0f;
	have_ = 0;
	earned_ = 0;
	total_ = 0;
	rank_ = RANK::C;
}

GameClearScene::~GameClearScene(void)
{
}

void GameClearScene::Init(void)
{
	// 金額(今のGetMoneyは、稼いだお金も含んだ合計)
	earned_ = GameResult::GetEarned();
	total_ = GameResult::GetMoney();
	have_ = total_ - earned_;

	// 評価は、倒した数と掃除した数から決める
	rank_ = JudgeRank(GameResult::GetDefeatCount(), GameResult::GetCleanCount());

	step_ = STEP::HAVE;
	timer_ = 0.0f;
}

void GameClearScene::Update(void)
{
	InputManager& input_ = InputManager::GetInstance();
	bool isDecide_ = input_.IsTrgDown(KEY_INPUT_SPACE)
		|| input_.IsTrgDown(KEY_INPUT_RETURN);

	// すべて表示し終わったら、決定でショップへ
	if (step_ == STEP::DONE)
	{
		if (isDecide_)
		{
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::SHOP);
		}
		return;
	}

	// 表示の途中で押したら、最後まで一気に出す
	if (isDecide_)
	{
		step_ = STEP::DONE;
		return;
	}

	// 時間がたったら、次の行へ
	timer_ += SceneManager::GetInstance().GetDeltaTime();
	if (timer_ >= GetStepSec())
	{
		timer_ = 0.0f;
		step_ = static_cast<STEP>(static_cast<int>(step_) + 1);
	}
}

void GameClearScene::Draw(void)
{
	// 画面の大きさと中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;

	// 上に、大きい文字で業務終了(あとで元の大きさに戻す)
	int oldFontSize_ = GetFontSize();
	SetFontSize(TITLE_FONT_SIZE);
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * TITLE_Y_RATE),
		TITLE_TEXT, TITLE_COLOR);
	SetFontSize(oldFontSize_);

	// 上から順に、行を並べる
	int rowTop_ = static_cast<int>(screenH_ * ROW_Y_RATE);
	int haveY_ = rowTop_;
	int earnedY_ = rowTop_ + ROW_ADD_Y;
	int totalY_ = rowTop_ + ROW_ADD_Y * 2;
	int rankY_ = rowTop_ + ROW_ADD_Y * 3 + RANK_GAP_Y;

	DrawMoneyRow(centerX_, haveY_, HAVE_LABEL,
		GetShowMoney(STEP::HAVE, have_), NORMAL_COLOR);
	DrawMoneyRow(centerX_, earnedY_, EARNED_LABEL,
		GetShowMoney(STEP::EARNED, earned_), NORMAL_COLOR);

	// 合計の行が出ているときだけ、上に線を引く
	if (GetShowMoney(STEP::TOTAL, total_) >= 0)
	{
		DrawLine(
			centerX_ - ROW_W / CENTER_DIV, totalY_ + LINE_OFFSET_Y,
			centerX_ + ROW_W / CENTER_DIV, totalY_ + LINE_OFFSET_Y, LINE_COLOR);
	}
	DrawMoneyRow(centerX_, totalY_, TOTAL_LABEL,
		GetShowMoney(STEP::TOTAL, total_), TOTAL_COLOR);

	DrawRankRow(centerX_, rankY_);

	// すべて表示し終わったら、ショップへ進む案内を出す
	if (step_ == STEP::DONE)
	{
		DrawCenterString(
			centerX_, static_cast<int>(screenH_ * HINT_Y_RATE),
			HINT_TEXT, NORMAL_COLOR);
	}
}

void GameClearScene::Release(void)
{
}

GameClearScene::RANK GameClearScene::JudgeRank(int defeatCount, int cleanCount)
{
	int point_ = defeatCount * DEFEAT_POINT + cleanCount * CLEAN_POINT;

	// 点数が足りる、いちばん上のランクにする
	RANK rank_ = RANK::C;
	for (int i_ = 0; i_ < RANK_COUNT; i_++)
	{
		if (point_ >= RANK_BORDER[i_])
		{
			rank_ = static_cast<RANK>(i_);
		}
	}
	return rank_;
}

float GameClearScene::GetStepSec(void) const
{
	if (step_ == STEP::RANK)
	{
		return RANK_FADE_SEC;
	}
	return COUNT_SEC + ROW_WAIT_SEC;
}

int GameClearScene::GetShowMoney(STEP row, int target) const
{
	int rowNo_ = static_cast<int>(row);
	int nowNo_ = static_cast<int>(step_);

	// まだ出さない行
	if (rowNo_ > nowNo_)
	{
		return -1;
	}

	// 出し終わった行
	if (rowNo_ < nowNo_)
	{
		return target;
	}

	// 今の行は、0から少しずつ増やす
	float rate_ = (std::min)(timer_ / COUNT_SEC, 1.0f);
	return static_cast<int>(target * rate_);
}

void GameClearScene::DrawMoneyRow(
	int centerX, int posY, const char* label, int money,
	unsigned int color) const
{
	// まだ出さない行は、何も描かない
	if (money < 0)
	{
		return;
	}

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

void GameClearScene::DrawRankRow(int centerX, int posY) const
{
	int rowNo_ = static_cast<int>(STEP::RANK);
	int nowNo_ = static_cast<int>(step_);

	// まだ出さない
	if (rowNo_ > nowNo_)
	{
		return;
	}

	// 出し始めは、少しずつ濃くする
	int alpha_ = ALPHA_MAX;
	if (rowNo_ == nowNo_)
	{
		float rate_ = (std::min)(timer_ / RANK_FADE_SEC, 1.0f);
		alpha_ = static_cast<int>(ALPHA_MAX * rate_);
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);

	int left_ = centerX - ROW_W / CENTER_DIV;
	int right_ = centerX + ROW_W / CENTER_DIV;
	int rankNo_ = static_cast<int>(rank_);

	// 名前は普通の大きさ、評価は大きい文字で、右端にそろえる
	int oldFontSize_ = GetFontSize();
	DrawString(
		left_, posY + (RANK_FONT_SIZE - oldFontSize_) / CENTER_DIV,
		RANK_LABEL, NORMAL_COLOR);

	SetFontSize(RANK_FONT_SIZE);
	int textW_ = GetDrawStringWidth(
		RANK_TEXT[rankNo_], static_cast<int>(strlen(RANK_TEXT[rankNo_])));
	DrawString(right_ - textW_, posY, RANK_TEXT[rankNo_], RANK_COLOR[rankNo_]);
	SetFontSize(oldFontSize_);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameClearScene::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	// 文字を左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}