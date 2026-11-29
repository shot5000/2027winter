#pragma once
#include "SceneBase.h"

class GameClearScene : public SceneBase
{

public:

	// 上の文字と、その大きさ、色
	static constexpr const char* TITLE_TEXT = "業務終了";
	static constexpr int TITLE_FONT_SIZE = 64;
	static constexpr unsigned int TITLE_COLOR = 0xffff66;

	// 金額の行の文字(左側の名前)
	static constexpr const char* EARNED_LABEL = "今回のお給料";
	static constexpr const char* HAVE_LABEL = "これまでの所持金";
	static constexpr const char* TOTAL_LABEL = "合計";

	// 金額の書き方
	static constexpr const char* MONEY_TEXT = "%d円";

	// 下の案内の文字
	static constexpr const char* HINT_TEXT = "SPACE：次の職場へ";

	// 色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;
	static constexpr unsigned int TOTAL_COLOR = 0xffff00;
	static constexpr unsigned int LINE_COLOR = 0xaaaaaa;

	// 画面の高さに対する、位置の割合(上の文字、金額の先頭の行、案内)
	static constexpr float TITLE_Y_RATE = 0.2f;
	static constexpr float ROW_Y_RATE = 0.45f;
	static constexpr float HINT_Y_RATE = 0.85f;

	// 金額の行の幅(名前の左端から、金額の右端まで)と、行の間隔
	static constexpr int ROW_W = 500;
	static constexpr int ROW_ADD_Y = 50;

	// 合計の上に引く線の、行の位置からのずれ
	static constexpr int LINE_OFFSET_Y = -8;

	// 文字を作るための領域の大きさ
	static constexpr size_t TEXT_BUF_SIZE = 64;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// コンストラクタ
	GameClearScene(void);

	// デストラクタ
	~GameClearScene(void) override;

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Release(void) override;

private:

	// 金額の行を描く(左に名前、右に金額をそろえる)
	void DrawMoneyRow(
		int centerX, int posY, const char* label, int money,
		unsigned int color) const;

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

};