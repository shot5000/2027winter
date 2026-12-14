#include <cstring>
#include <DxLib.h>
#include "../Manager/InputManager.h"
#include "GuideMenu.h"

GuideMenu::GuideMenu(void)
{
	isOpen_ = false;
}

GuideMenu::~GuideMenu(void)
{
}

void GuideMenu::Open(void)
{
	isOpen_ = true;
}

bool GuideMenu::IsOpen(void) const
{
	return isOpen_;
}

GuideMenu::RESULT GuideMenu::Update(void)
{
	if (!isOpen_)
	{
		return RESULT::NONE;
	}

	InputManager& input_ = InputManager::GetInstance();
	if (input_.IsTrgDown(KEY_INPUT_RETURN) || input_.IsTrgDown(KEY_INPUT_SPACE)
		|| input_.IsTrgDown(KEY_INPUT_ESCAPE))
	{
		isOpen_ = false;
		return RESULT::CLOSE;
	}
	return RESULT::NONE;
}

void GuideMenu::Draw(void) const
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

	// å„ÇÎÇà√Ç≠Ç∑ÇÈ
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, DIM_ALPHA);
	DrawBox(0, 0, screenW_, screenH_, DIM_COLOR, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// ëËñºÇ∆ÅAëÄçÏê‡ñæÇÃï∂éö(ç∂âEíÜâõÇ…ÇªÇÎÇ¶ÇÈ)
	int titleW_ = GetDrawStringWidth(TITLE_TEXT, static_cast<int>(strlen(TITLE_TEXT)));
	DrawString(
		centerX_ - titleW_ / CENTER_DIV, centerY_ + TITLE_OFFSET_Y,
		TITLE_TEXT, NORMAL_COLOR);

	for (int i_ = 0; i_ < GUIDE_COUNT; i_++)
	{
		int textW_ = GetDrawStringWidth(
			GUIDE_TEXT[i_], static_cast<int>(strlen(GUIDE_TEXT[i_])));
		DrawString(
			centerX_ - textW_ / CENTER_DIV,
			centerY_ + ROW_OFFSET_Y + ROW_ADD_Y * i_,
			GUIDE_TEXT[i_], NORMAL_COLOR);
	}
}