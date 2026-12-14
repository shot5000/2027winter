#include <cstring>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "PauseMenu.h"

PauseMenu::PauseMenu(const std::string& resumeText)
{
	choiceText_[static_cast<int>(CHOICE::RESUME)] = resumeText;
	choiceText_[static_cast<int>(CHOICE::SETTING)] = SETTING_TEXT;
	choiceText_[static_cast<int>(CHOICE::TITLE)] = TITLE_TEXT;
	choiceText_[static_cast<int>(CHOICE::GUIDE)] = GUIDE_TEXT;
	isOpen_ = false;
	index_ = 0;
}

PauseMenu::~PauseMenu(void)
{
}

void PauseMenu::Open(CHOICE start)
{
	isOpen_ = true;
	index_ = static_cast<int>(start);
}

bool PauseMenu::IsOpen(void) const
{
	return isOpen_;
}

PauseMenu::RESULT PauseMenu::Update(void)
{
	if (!isOpen_)
	{
		return RESULT::NONE;
	}

	InputManager& input_ = InputManager::GetInstance();

	// カーソル移動(上下で、端から端へ回る)
	if (input_.IsTrgDown(KEY_INPUT_UP) || input_.IsTrgDown(KEY_INPUT_W))
	{
		index_ = (index_ + CHOICE_COUNT - 1) % CHOICE_COUNT;
	}
	if (input_.IsTrgDown(KEY_INPUT_DOWN) || input_.IsTrgDown(KEY_INPUT_S))
	{
		index_ = (index_ + 1) % CHOICE_COUNT;
	}

	// ESCは、1つ目(戻る)と同じ
	if (input_.IsTrgDown(KEY_INPUT_ESCAPE))
	{
		isOpen_ = false;
		return RESULT::RESUME;
	}

	if (input_.IsTrgDown(KEY_INPUT_RETURN) || input_.IsTrgDown(KEY_INPUT_SPACE))
	{
		isOpen_ = false;
		switch (static_cast<CHOICE>(index_))
		{
		case CHOICE::SETTING:
			return RESULT::SETTING;
		case CHOICE::TITLE:
			return RESULT::TITLE;
		case CHOICE::GUIDE:
			return RESULT::GUIDE;
		default:
			return RESULT::RESUME;
		}
	}

	return RESULT::NONE;
}

void PauseMenu::Draw(void) const
{
	if (!isOpen_)
	{
		return;
	}

	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int centerX_ = screenW_ / CENTER_DIV;
	int centerY_ = screenH_ / CENTER_DIV;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, DIM_ALPHA);
	DrawBox(0, 0, screenW_, screenH_, DIM_COLOR, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 選んでいるものだけ強調色にする
	for (int i_ = 0; i_ < CHOICE_COUNT; i_++)
	{
		unsigned int color_ = (i_ == index_) ? HIGHLIGHT_COLOR : NORMAL_COLOR;
		const char* text_ = choiceText_[i_].c_str();
		int textW_ = GetDrawStringWidth(text_, static_cast<int>(strlen(text_)));
		DrawString(
			centerX_ - textW_ / CENTER_DIV,
			centerY_ + CHOICE_OFFSET_Y + CHOICE_ADD_Y * i_,
			text_, color_);
	}
}