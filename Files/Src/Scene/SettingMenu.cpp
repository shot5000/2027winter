#include <cstring>
#include <DxLib.h>
#include "../Manager/Audio/AudioManager.h"
#include "../Manager/Camera.h"
#include "../Manager/InputManager.h"
#include "../Manager/SceneManager.h"
#include "SettingMenu.h"

SettingMenu::SettingMenu(void)
{
	isOpen_ = false;
	page_ = PAGE::TOP;
	index_ = 0;
}

SettingMenu::~SettingMenu(void)
{
}

void SettingMenu::Open(void)
{
	isOpen_ = true;
	ChangePage(PAGE::TOP, 0);
}

bool SettingMenu::IsOpen(void) const
{
	return isOpen_;
}

SettingMenu::RESULT SettingMenu::Update(void)
{
	if (!isOpen_)
	{
		return RESULT::NONE;
	}

	switch (page_)
	{
	case PAGE::TOP:
		return UpdateTop();
	case PAGE::VOLUME:
		UpdateVolume();
		break;
	case PAGE::SENS:
		UpdateSens();
		break;
	case PAGE::GUIDE:
		UpdateGuide();
		break;
	}
	return RESULT::NONE;
}

SettingMenu::RESULT SettingMenu::UpdateTop(void)
{
	index_ = MoveCursor(index_, TOP_COUNT);

	// ESCか「戻る」で閉じる
	if (IsCancel())
	{
		isOpen_ = false;
		return RESULT::CLOSE;
	}

	if (IsDecide())
	{
		switch (static_cast<TOP>(index_))
		{
		case TOP::VOLUME:
			ChangePage(PAGE::VOLUME, 0);
			break;
		case TOP::SENS:
			ChangePage(PAGE::SENS, 0);
			break;
		case TOP::GUIDE:
			ChangePage(PAGE::GUIDE, 0);
			break;
		case TOP::BACK:
			isOpen_ = false;
			return RESULT::CLOSE;
		default:
			break;
		}
	}
	return RESULT::NONE;
}

void SettingMenu::UpdateVolume(void)
{
	AudioManager& audio_ = AudioManager::GetInstance();
	index_ = MoveCursor(index_, VOL_COUNT);

	// 左右で、BGMとSEの音量を変える(SEは確認の音を鳴らす)
	int dir_ = GetHorizontal();
	if (dir_ != 0)
	{
		if (index_ == static_cast<int>(VOL::BGM))
		{
			audio_.SetBGMVolumeLevel(audio_.GetBGMVolumeLevel() + dir_);
		}
		else if (index_ == static_cast<int>(VOL::SE))
		{
			audio_.SetSEVolumeLevel(audio_.GetSEVolumeLevel() + dir_);
			audio_.Play(TEST_SE);
		}
	}

	if (IsDecide())
	{
		if (index_ == static_cast<int>(VOL::RESET))
		{
			audio_.ResetVolume();
		}
		else if (index_ == static_cast<int>(VOL::DECIDE))
		{
			ChangePage(PAGE::TOP, static_cast<int>(TOP::VOLUME));
			return;
		}
	}

	// ESCも「決定」と同じ(今の音量のまま戻る)
	if (IsCancel())
	{
		ChangePage(PAGE::TOP, static_cast<int>(TOP::VOLUME));
	}
}

void SettingMenu::UpdateSens(void)
{
	Camera* camera_ = SceneManager::GetInstance().GetCamera();
	index_ = MoveCursor(index_, SENS_COUNT);

	int dir_ = GetHorizontal();
	if (dir_ != 0 && index_ == static_cast<int>(SENS::SENS))
	{
		camera_->SetSensLevel(camera_->GetSensLevel() + dir_);
	}

	if (IsDecide())
	{
		if (index_ == static_cast<int>(SENS::RESET))
		{
			camera_->SetSensLevel(Camera::DEFAULT_SENS_LEVEL);
		}
		else if (index_ == static_cast<int>(SENS::DECIDE))
		{
			ChangePage(PAGE::TOP, static_cast<int>(TOP::SENS));
			return;
		}
	}

	if (IsCancel())
	{
		ChangePage(PAGE::TOP, static_cast<int>(TOP::SENS));
	}
}

void SettingMenu::UpdateGuide(void)
{
	if (IsDecide() || IsCancel())
	{
		ChangePage(PAGE::TOP, static_cast<int>(TOP::GUIDE));
	}
}

void SettingMenu::ChangePage(PAGE page, int index)
{
	page_ = page;
	index_ = index;
}

int SettingMenu::MoveCursor(int index, int count) const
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

int SettingMenu::GetHorizontal(void) const
{
	InputManager& input_ = InputManager::GetInstance();
	if (input_.IsTrgDown(KEY_INPUT_LEFT) || input_.IsTrgDown(KEY_INPUT_A))
	{
		return -1;
	}
	if (input_.IsTrgDown(KEY_INPUT_RIGHT) || input_.IsTrgDown(KEY_INPUT_D))
	{
		return 1;
	}
	return 0;
}

bool SettingMenu::IsDecide(void) const
{
	InputManager& input_ = InputManager::GetInstance();
	return input_.IsTrgDown(KEY_INPUT_RETURN) || input_.IsTrgDown(KEY_INPUT_SPACE);
}

bool SettingMenu::IsCancel(void) const
{
	return InputManager::GetInstance().IsTrgDown(KEY_INPUT_ESCAPE);
}

void SettingMenu::Draw(void) const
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

	// 後ろを暗くする
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, DIM_ALPHA);
	DrawBox(0, 0, screenW_, screenH_, DIM_COLOR, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	switch (page_)
	{
	case PAGE::TOP:
		DrawTop(centerX_, centerY_);
		break;
	case PAGE::VOLUME:
		DrawVolume(centerX_, centerY_);
		break;
	case PAGE::SENS:
		DrawSens(centerX_, centerY_);
		break;
	case PAGE::GUIDE:
		DrawGuide(centerX_, centerY_);
		break;
	}
}

void SettingMenu::DrawTop(int centerX, int centerY) const
{
	DrawCenterString(centerX, centerY + TITLE_OFFSET_Y, SETTING_TITLE_TEXT, NORMAL_COLOR);
	for (int i_ = 0; i_ < TOP_COUNT; i_++)
	{
		DrawTextRow(centerX, centerY + ROW_OFFSET_Y + ROW_ADD_Y * i_, i_, TOP_TEXT[i_]);
	}
	DrawCenterString(centerX, centerY + HINT_OFFSET_Y, HINT_SELECT_TEXT, NORMAL_COLOR);
}

void SettingMenu::DrawVolume(int centerX, int centerY) const
{
	AudioManager& audio_ = AudioManager::GetInstance();
	int maxLevel_ = AudioManager::MAX_VOLUME_LEVEL;

	DrawCenterString(centerX, centerY + TITLE_OFFSET_Y, TOP_TEXT[0], NORMAL_COLOR);
	for (int i_ = 0; i_ < VOL_COUNT; i_++)
	{
		int posY_ = centerY + ROW_OFFSET_Y + ROW_ADD_Y * i_;
		if (i_ == static_cast<int>(VOL::BGM))
		{
			DrawBarRow(centerX, posY_, i_, VOL_TEXT[i_],
				audio_.GetBGMVolumeLevel(), maxLevel_);
		}
		else if (i_ == static_cast<int>(VOL::SE))
		{
			DrawBarRow(centerX, posY_, i_, VOL_TEXT[i_],
				audio_.GetSEVolumeLevel(), maxLevel_);
		}
		else
		{
			DrawTextRow(centerX, posY_, i_, VOL_TEXT[i_]);
		}
	}
	DrawCenterString(centerX, centerY + HINT_OFFSET_Y, HINT_ADJUST_TEXT, NORMAL_COLOR);
}

void SettingMenu::DrawSens(int centerX, int centerY) const
{
	Camera* camera_ = SceneManager::GetInstance().GetCamera();

	DrawCenterString(centerX, centerY + TITLE_OFFSET_Y, TOP_TEXT[1], NORMAL_COLOR);
	for (int i_ = 0; i_ < SENS_COUNT; i_++)
	{
		int posY_ = centerY + ROW_OFFSET_Y + ROW_ADD_Y * i_;
		if (i_ == static_cast<int>(SENS::SENS))
		{
			DrawBarRow(centerX, posY_, i_, SENS_TEXT[i_],
				camera_->GetSensLevel(), Camera::MAX_SENS_LEVEL);
		}
		else
		{
			DrawTextRow(centerX, posY_, i_, SENS_TEXT[i_]);
		}
	}
	DrawCenterString(centerX, centerY + HINT_OFFSET_Y, HINT_ADJUST_TEXT, NORMAL_COLOR);
}

void SettingMenu::DrawGuide(int centerX, int centerY) const
{
	DrawCenterString(centerX, centerY + TITLE_OFFSET_Y, GUIDE_TITLE_TEXT, NORMAL_COLOR);
	for (int i_ = 0; i_ < GUIDE_COUNT; i_++)
	{
		DrawCenterString(
			centerX, centerY + ROW_OFFSET_Y + ROW_ADD_Y * i_,
			GUIDE_TEXT[i_], NORMAL_COLOR);
	}
	DrawCenterString(centerX, centerY + HINT_OFFSET_Y, HINT_GUIDE_TEXT, NORMAL_COLOR);
}

void SettingMenu::DrawBarRow(
	int centerX, int posY, int row, const char* label,
	int level, int maxLevel) const
{
	unsigned int color_ = (row == index_) ? HIGHLIGHT_COLOR : NORMAL_COLOR;
	if (row == index_)
	{
		DrawString(centerX + CURSOR_OFFSET_X, posY, CURSOR_TEXT, HIGHLIGHT_COLOR);
	}

	// 名前、バー、数字の順に並べる
	DrawString(centerX + LABEL_OFFSET_X, posY, label, color_);
	int barX_ = centerX + BAR_OFFSET_X;
	int barY_ = posY + BAR_ADJUST_Y;
	DrawBox(barX_, barY_, barX_ + BAR_W, barY_ + BAR_H, BAR_BACK_COLOR, TRUE);
	DrawBox(
		barX_, barY_, barX_ + BAR_W * level / maxLevel, barY_ + BAR_H,
		BAR_COLOR, TRUE);
	DrawFormatString(centerX + LEVEL_OFFSET_X, posY, color_, LEVEL_TEXT, level);
}

void SettingMenu::DrawTextRow(int centerX, int posY, int row, const char* text) const
{
	unsigned int color_ = (row == index_) ? HIGHLIGHT_COLOR : NORMAL_COLOR;
	if (row == index_)
	{
		DrawString(centerX + CURSOR_OFFSET_X, posY, CURSOR_TEXT, HIGHLIGHT_COLOR);
	}
	DrawCenterString(centerX, posY, text, color_);
}

void SettingMenu::DrawCenterString(
	int centerX, int posY, const char* text, unsigned int color) const
{
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	DrawString(centerX - textW_ / CENTER_DIV, posY, text, color);
}