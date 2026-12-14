#pragma once
#include "SceneBase.h"
#include "SettingMenu.h"
#include "GuideMenu.h"

class TitleScene : public SceneBase
{

public:

	// 画面の状態
	enum class PAGE
	{
		TITLE,			// タイトル(3つの選択肢)
		EXIT_SELECT,	// ゲーム終了の確認
	};

	// タイトルの選択肢
	enum class MENU
	{
		START,		// ゲーム開始
		SETTING,	// 設定
		GUIDE,		// 操作説明
		EXIT,		// ゲーム終了
		MAX,
	};

	// 終了確認の選択肢
	enum class EXIT_MENU
	{
		YES,
		NO,
		MAX,
	};

	// 選択肢の数
	static constexpr int MENU_COUNT = static_cast<int>(MENU::MAX);
	static constexpr int EXIT_MENU_COUNT = static_cast<int>(EXIT_MENU::MAX);

	// 選択肢の文字
	static constexpr const char* MENU_TEXT[MENU_COUNT] = {
		"ゲーム開始", "設定", "操作説明", "ゲーム終了"
	};
	static constexpr const char* EXIT_MENU_TEXT[EXIT_MENU_COUNT] = {
		"はい", "いいえ"
	};

	// 作っていない選択肢に付ける文字
	static constexpr const char* NOT_READY_TEXT = "(準備中)";

	// 終了確認の問いかけ
	static constexpr const char* EXIT_TEXT = "ゲームを終了しますか？";

	// 操作の案内
	static constexpr const char* HINT_TEXT =
		"W/S・上下キー：選ぶ　Enter/Space：決定";

	// 選んでいる選択肢の左に出す印
	static constexpr const char* CURSOR_TEXT = ">";

	// 終了確認を最初に選んでおく選択肢(いいえ)
	static constexpr int EXIT_DEFAULT_INDEX = static_cast<int>(EXIT_MENU::NO);

	// ゲームの名前と、その文字の大きさ
	static constexpr const char* TITLE_TEXT = "Cruins";
	static constexpr int TITLE_FONT_SIZE = 72;

	// 画面の高さに対する、位置の割合(ゲームの名前、選択肢の先頭、案内)
	static constexpr float TITLE_Y_RATE = 0.2f;
	static constexpr float MENU_Y_RATE = 0.5f;
	static constexpr float HINT_Y_RATE = 0.92f;

	// 選択肢の縦の間隔
	static constexpr int MENU_ADD_Y = 50;

	// 印と、文字の間の距離
	static constexpr int CURSOR_GAP = 12;

	// 終了確認の枠：大きさ、中心からの位置(問いかけ、選択肢の先頭)、選択肢の間隔
	static constexpr int EXIT_BOX_W = 480;
	static constexpr int EXIT_BOX_H = 220;
	static constexpr int EXIT_TEXT_OFFSET_Y = -60;
	static constexpr int EXIT_MENU_OFFSET_Y = 0;
	static constexpr int EXIT_MENU_ADD_Y = 40;

	// 終了確認のとき、後ろを暗くする濃さ(0?255)
	static constexpr int DIM_ALPHA = 160;

	// 色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;
	static constexpr unsigned int HIGHLIGHT_COLOR = 0xffff00;
	static constexpr unsigned int DISABLED_COLOR = 0x888888;
	static constexpr unsigned int BOX_COLOR = 0x222222;
	static constexpr unsigned int BOX_FRAME_COLOR = 0xffffff;
	static constexpr unsigned int DIM_COLOR = 0x000000;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// 選択肢の文字を作るための領域の大きさ
	static constexpr size_t TEXT_BUF_SIZE = 64;

	// コンストラクタ
	TitleScene(void);

	// デストラクタ
	~TitleScene(void) override;

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Release(void) override;

private:

	// 今の画面
	PAGE page_;

	// 設定画面
	SettingMenu settingMenu_;

	// 操作説明画面
	GuideMenu guideMenu_;

	// タイトルで選んでいる選択肢の番号
	int menuIndex_;

	// 終了確認で選んでいる選択肢の番号
	int exitIndex_;

	// タイトルの更新
	void UpdateTitle(void);

	// 選んだ選択肢を実行する
	void DecideMenu(void);

	// 終了確認の更新
	void UpdateExitMenu(void);

	// 上下の入力で、選択肢の番号を動かす(端から端へ回る)
	int MoveCursor(int index, int count) const;

	// 決定のキーが押されたか(EnterかSpace)
	bool IsDecide(void) const;

	// タイトルの描画
	void DrawTitle(void) const;

	// 終了確認の描画
	void DrawExitMenu(void) const;

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

};