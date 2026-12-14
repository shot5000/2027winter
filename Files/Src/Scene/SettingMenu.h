#pragma once
#include "../Manager/ResourceManager.h"

// 設定画面(音量、感度、操作説明)。タイトル、ショップ、ゲームで共通で使う
class SettingMenu
{

public:

	// 更新の結果
	enum class RESULT
	{
		NONE,  // 開いたまま
		CLOSE, // 閉じた
	};

	// 表示中の画面
	enum class PAGE
	{
		TOP,
		VOLUME,
		SENS,
	};

	// トップの選択肢
	enum class TOP { VOLUME, SENS, BACK, MAX };
	static constexpr int TOP_COUNT = static_cast<int>(TOP::MAX);
	static constexpr const char* TOP_TEXT[TOP_COUNT] =
	{ "音量", "感度", "戻る" };

	// 音量の選択肢
	enum class VOL { BGM, SE, RESET, DECIDE, MAX };
	static constexpr int VOL_COUNT = static_cast<int>(VOL::MAX);
	static constexpr const char* VOL_TEXT[VOL_COUNT] =
	{ "BGM", "SE", "リセット", "決定" };

	// 感度の選択肢
	enum class SENS { SENS, RESET, DECIDE, MAX };
	static constexpr int SENS_COUNT = static_cast<int>(SENS::MAX);
	static constexpr const char* SENS_TEXT[SENS_COUNT] =
	{ "感度", "リセット", "決定" };

	// 画面の題名の文字
	static constexpr const char* SETTING_TITLE_TEXT = "設定";

	// 選んでいる行の印
	static constexpr const char* CURSOR_TEXT = ">";

	// 数字を出す書式
	static constexpr const char* LEVEL_TEXT = "%d";

	// SEの音量を変えたときに鳴らす確認の音
	static constexpr ResourceManager::SRC TEST_SE = ResourceManager::SRC::DOOR_KNOCK_A;

	// 色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;
	static constexpr unsigned int HIGHLIGHT_COLOR = 0xffff00;
	static constexpr unsigned int BAR_BACK_COLOR = 0x444444;
	static constexpr unsigned int BAR_COLOR = 0x66ccff;

	// 後ろを暗くする色と濃さ
	static constexpr unsigned int DIM_COLOR = 0x000000;
	static constexpr int DIM_ALPHA = 200;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// 表示位置(画面の中心からのずれ)
	static constexpr int TITLE_TO_ROW_Y = 80;
	static constexpr int ROW_ADD_Y = 50;
	static constexpr int CURSOR_OFFSET_X = -260;
	static constexpr int LABEL_OFFSET_X = -220;
	static constexpr int BAR_OFFSET_X = -100;
	static constexpr int LEVEL_OFFSET_X = 160;

	// 音量、感度のバー
	static constexpr int BAR_W = 240;
	static constexpr int BAR_H = 16;
	static constexpr int BAR_ADJUST_Y = 2;

	// コンストラクタ
	SettingMenu(void);

	// デストラクタ
	~SettingMenu(void);

	// 開く(トップから始める)
	void Open(void);

	// 開いているか
	bool IsOpen(void) const;

	// 更新(閉じたときに CLOSE を返す)
	RESULT Update(void);

	// 描画(開いているときだけ描く)
	void Draw(void) const;

private:

	// 開いているか
	bool isOpen_;

	// 表示中の画面
	PAGE page_;

	// カーソルの位置
	int index_;

	// 画面ごとの更新(閉じたときに CLOSE を返す)
	RESULT UpdateTop(void);
	void UpdateVolume(void);
	void UpdateSens(void);

	// 画面を切り替える(カーソルは先頭に戻す)
	void ChangePage(PAGE page, int index);

	// キー入力の判定
	int MoveCursor(int index, int count) const;
	int GetHorizontal(void) const;
	bool IsDecide(void) const;
	bool IsCancel(void) const;

	// 画面ごとの描画
	void DrawTop(int centerX, int centerY) const;
	void DrawVolume(int centerX, int centerY) const;
	void DrawSens(int centerX, int centerY) const;

	// 1行の描画(印つき)
	void DrawBarRow(
		int centerX, int posY, int row, const char* label,
		int level, int maxLevel) const;
	void DrawTextRow(int centerX, int posY, int row, const char* text) const;

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

	// 題名のY座標を求める(題名と行を合わせた全体が、画面の縦の中央に来るようにする)
	int GetTitleY(int centerY, int rowCount) const;
};