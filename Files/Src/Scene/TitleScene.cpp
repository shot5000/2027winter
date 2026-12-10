#include <cstring>
#include <DxLib.h>
#include "../Application.h"
#include "../Common/GameResult.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "../Manager/Audio/AudioManager.h"
#include "../Manager/ResourceManager.h"
#include "TitleScene.h"

TitleScene::TitleScene(void) : SceneBase()
{
	page_ = PAGE::TITLE;
	menuIndex_ = static_cast<int>(MENU::START);
	exitIndex_ = EXIT_DEFAULT_INDEX;
}

TitleScene::~TitleScene(void)
{
}

void TitleScene::Init(void)
{
	// 最初は、タイトル画面の、いちばん上の選択肢
	page_ = PAGE::TITLE;
	menuIndex_ = static_cast<int>(MENU::START);
	exitIndex_ = EXIT_DEFAULT_INDEX;
}

void TitleScene::Update(void)
{
	// 表示中の画面ごとの更新
	switch (page_)
	{
	case PAGE::TITLE:
		UpdateTitle();
		break;
	case PAGE::EXIT_SELECT:
		UpdateExitMenu();
		break;
	}
}

void TitleScene::Draw(void)
{
	DrawTitle();

	// 終了確認は、タイトルの表示の上に重ねて出す
	if (page_ == PAGE::EXIT_SELECT)
	{
		DrawExitMenu();
	}
}

void TitleScene::Release(void)
{
}

void TitleScene::UpdateTitle(void)
{
	InputManager& input_ = InputManager::GetInstance();

	// 上下で、選択肢を動かす
	menuIndex_ = MoveCursor(menuIndex_, MENU_COUNT);

	// 決定
	if (IsDecide())
	{
		DecideMenu();
		return;
	}

	// ESCキーで、終了確認へ
	if (input_.IsTrgDown(KEY_INPUT_ESCAPE))
	{
		page_ = PAGE::EXIT_SELECT;
		exitIndex_ = EXIT_DEFAULT_INDEX;
	}
}

void TitleScene::DecideMenu(void)
{
	switch (static_cast<MENU>(menuIndex_))
	{
	case MENU::START:
		// 所持金などを最初に戻して、ショップへ
		GameResult::Reset();
		SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::SHOP);
		break;

	case MENU::SETTING:
		// 設定は、あとで作る(今は何もしない)
		break;

	case MENU::EXIT:
		// 終了確認へ
		page_ = PAGE::EXIT_SELECT;
		exitIndex_ = EXIT_DEFAULT_INDEX;
		break;

	default:
		break;
	}
}

void TitleScene::UpdateExitMenu(void)
{
	InputManager& input_ = InputManager::GetInstance();

	// 上下で、選択肢を動かす
	exitIndex_ = MoveCursor(exitIndex_, EXIT_MENU_COUNT);

	// 決定
	if (IsDecide())
	{
		switch (static_cast<EXIT_MENU>(exitIndex_))
		{
		case EXIT_MENU::YES:
			// ゲームを終了する
			Application::GetInstance().Exit();
			break;
		case EXIT_MENU::NO:
			// タイトル画面に戻る
			page_ = PAGE::TITLE;
			break;
		default:
			break;
		}
		return;
	}

	// もう一度ESCを押したら、「いいえ」と同じ
	if (input_.IsTrgDown(KEY_INPUT_ESCAPE))
	{
		page_ = PAGE::TITLE;
	}
}

int TitleScene::MoveCursor(int index, int count) const
{
	InputManager& input_ = InputManager::GetInstance();

	if (input_.IsTrgDown(KEY_INPUT_UP) || input_.IsTrgDown(KEY_INPUT_W))
	{
		return (index + count - 1) % count;
	}
	if (input_.IsTrgDown(KEY_INPUT_DOWN) || input_.IsTrgDown(KEY_INPUT_S))
	{
		return (index + 1) % count;
	}
	return index;
}

bool TitleScene::IsDecide(void) const
{
	InputManager& input_ = InputManager::GetInstance();
	return input_.IsTrgDown(KEY_INPUT_RETURN) || input_.IsTrgDown(KEY_INPUT_SPACE);
}

void TitleScene::DrawTitle(void) const
{
	// 画面の大きさと中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;

	// ゲームの名前(大きい文字で描いて、あとで元の大きさに戻す)
	int oldFontSize_ = GetFontSize();
	SetFontSize(TITLE_FONT_SIZE);
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * TITLE_Y_RATE),
		TITLE_TEXT, NORMAL_COLOR);
	SetFontSize(oldFontSize_);

	// 選択肢(選んでいるものだけ強調色にして、左に印を出す)
	int menuTop_ = static_cast<int>(screenH_ * MENU_Y_RATE);
	for (int i_ = 0; i_ < MENU_COUNT; i_++)
	{
		int posY_ = menuTop_ + MENU_ADD_Y * i_;
		bool isSelected_ = (i_ == menuIndex_ && page_ == PAGE::TITLE);
		bool isNotReady_ = (static_cast<MENU>(i_) == MENU::SETTING);

		// まだ作っていない選択肢は、灰色にして、準備中と書く
		unsigned int color_ = NORMAL_COLOR;
		if (isNotReady_)
		{
			color_ = DISABLED_COLOR;
		}
		if (isSelected_)
		{
			color_ = HIGHLIGHT_COLOR;
		}

		// 準備中の選択肢は、文字のあとに、準備中を足す
		char text_[TEXT_BUF_SIZE];
		strcpy_s(text_, sizeof(text_), MENU_TEXT[i_]);
		if (isNotReady_)
		{
			strcat_s(text_, sizeof(text_), NOT_READY_TEXT);
		}
		DrawCenterString(centerX_, posY_, text_, color_);

		// 選んでいるときは、文字の左に印を出す
		if (isSelected_)
		{
			int textW_ = GetDrawStringWidth(text_, static_cast<int>(strlen(text_)));
			int cursorW_ = GetDrawStringWidth(
				CURSOR_TEXT, static_cast<int>(strlen(CURSOR_TEXT)));
			DrawString(
				centerX_ - textW_ / CENTER_DIV - CURSOR_GAP - cursorW_,
				posY_, CURSOR_TEXT, HIGHLIGHT_COLOR);
		}
	}

	// 操作の案内(画面の下)
	DrawCenterString(
		centerX_, static_cast<int>(screenH_ * HINT_Y_RATE),
		HINT_TEXT, NORMAL_COLOR);
}

void TitleScene::DrawExitMenu(void) const
{
	// 画面の大きさと中心
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;

	// 後ろを暗くする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, DIM_ALPHA);
	DrawBox(0, 0, screenW_, screenH_, DIM_COLOR, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 確認の枠
	int left_ = centerX_ - EXIT_BOX_W / CENTER_DIV;
	int top_ = centerY_ - EXIT_BOX_H / CENTER_DIV;
	DrawBox(left_, top_, left_ + EXIT_BOX_W, top_ + EXIT_BOX_H, BOX_COLOR, TRUE);
	DrawBox(left_, top_, left_ + EXIT_BOX_W, top_ + EXIT_BOX_H, BOX_FRAME_COLOR, FALSE);

	// 問いかけの文字
	DrawCenterString(
		centerX_, centerY_ + EXIT_TEXT_OFFSET_Y, EXIT_TEXT, NORMAL_COLOR);

	// 選択肢(選んでいるものだけ強調色にして、左に印を出す)
	for (int i_ = 0; i_ < EXIT_MENU_COUNT; i_++)
	{
		int posY_ = centerY_ + EXIT_MENU_OFFSET_Y + EXIT_MENU_ADD_Y * i_;
		unsigned int color_ = NORMAL_COLOR;
		if (i_ == exitIndex_)
		{
			color_ = HIGHLIGHT_COLOR;
		}
		DrawCenterString(centerX_, posY_, EXIT_MENU_TEXT[i_], color_);

		if (i_ == exitIndex_)
		{
			int textW_ = GetDrawStringWidth(
				EXIT_MENU_TEXT[i_], static_cast<int>(strlen(EXIT_MENU_TEXT[i_])));
			int cursorW_ = GetDrawStringWidth(
				CURSOR_TEXT, static_cast<int>(strlen(CURSOR_TEXT)));
			DrawString(
				centerX_ - textW_ / CENTER_DIV - CURSOR_GAP - cursorW_,
				posY_, CURSOR_TEXT, HIGHLIGHT_COLOR);
		}
	}
}

void TitleScene::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	// 文字の幅を測って、左右中央にそろえる
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}