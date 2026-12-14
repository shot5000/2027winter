#pragma once
#include "SceneBase.h"

class GameClearScene : public SceneBase
{

public:

	// 上の文字と、その大きさ、色
	static constexpr const char* TITLE_TEXT = "業務終了";
	static constexpr int TITLE_FONT_SIZE = 64;
	static constexpr unsigned int TITLE_COLOR = 0xffff66;

	// 行の名前
	static constexpr const char* HAVE_LABEL = "これまでの所持金";
	static constexpr const char* EARNED_LABEL = "今回の給料";
	static constexpr const char* TOTAL_LABEL = "合計";
	static constexpr const char* RANK_LABEL = "今回の評価";

	// 金額の書き方
	static constexpr const char* MONEY_TEXT = "%d円";

	// 下の案内の文字(すべて表示し終わったら出す)
	static constexpr const char* HINT_TEXT = "SPACE：次の職場へ";

	// 表示の進み方
	enum class STEP
	{
		HAVE,   // これまでの所持金
		EARNED, // 今回の給料
		TOTAL,  // 合計
		RANK,   // 今回の評価
		DONE,   // すべて表示し終わった
	};

	// 数字が0から増えていく時間と、次の行を出すまでの待ち時間(秒)
	static constexpr float COUNT_SEC = 1.0f;
	static constexpr float ROW_WAIT_SEC = 0.4f;

	// 評価の文字が現れる時間(秒)
	static constexpr float RANK_FADE_SEC = 0.6f;

	// 評価の段階(下ほど上のランク)
	enum class RANK
	{
		C,
		B,
		A,
		S,
		S_PLUS,
		MAX,
	};
	static constexpr int RANK_COUNT = static_cast<int>(RANK::MAX);
	static constexpr const char* RANK_TEXT[RANK_COUNT] =
	{ "C", "B", "A", "S", "S+" };
	static constexpr unsigned int RANK_COLOR[RANK_COUNT] =
	{ 0xaaaaaa, 0xffffff, 0x66ccff, 0xffcc33, 0xff6666 };

	// 評価の点数の計算(仮の基準。あとで調整する)
	static constexpr int DEFEAT_POINT = 3;
	static constexpr int CLEAN_POINT = 1;

	// 各ランクになるのに必要な点数(C は 0 点から)
	static constexpr int RANK_BORDER[RANK_COUNT] = { 0, 5, 10, 18, 28 };

	// 色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;
	static constexpr unsigned int TOTAL_COLOR = 0xffff00;
	static constexpr unsigned int LINE_COLOR = 0xaaaaaa;

	// 画面の高さに対する、位置の割合(上の文字、金額の先頭の行、案内)
	static constexpr float TITLE_Y_RATE = 0.2f;
	static constexpr float ROW_Y_RATE = 0.40f;
	static constexpr float HINT_Y_RATE = 0.88f;

	// 行の幅(名前の左端から、数字の右端まで)と、行の間隔
	static constexpr int ROW_W = 500;
	static constexpr int ROW_ADD_Y = 50;

	// 評価の行は、合計の行から少し離す
	static constexpr int RANK_GAP_Y = 20;

	// 評価の文字の大きさ
	static constexpr int RANK_FONT_SIZE = 48;

	// 合計の上に引く線の、行の位置からのずれ
	static constexpr int LINE_OFFSET_Y = -8;

	// 透明度の最大
	static constexpr int ALPHA_MAX = 255;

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

	// 表示の進み具合と、今の段階の経過時間(秒)
	STEP step_;
	float timer_;

	// 表示する金額と評価
	int have_;
	int earned_;
	int total_;
	RANK rank_;

	// 点数から、評価を決める
	static RANK JudgeRank(int defeatCount, int cleanCount);

	// 今の段階が終わるまでの時間(秒)
	float GetStepSec(void) const;

	// 数字の行を描く(表示する数字は、増えている途中の値)
	void DrawMoneyRow(
		int centerX, int posY, const char* label, int money,
		unsigned int color) const;

	// 行 row の、いま表示する金額(まだ出さない行は -1)
	int GetShowMoney(STEP row, int target) const;

	// 評価の行を描く
	void DrawRankRow(int centerX, int posY) const;

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

};