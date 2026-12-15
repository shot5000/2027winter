#pragma once
#include "SceneBase.h"

class GameOverScene : public SceneBase
{

public:

	// 上の文字と、その大きさ、色
	static constexpr const char* TITLE_TEXT = "業務失敗";
	static constexpr int TITLE_FONT_SIZE = 64;
	static constexpr unsigned int TITLE_COLOR = 0xff3333;

	// 添える一言(この中からランダムに1つ選ぶ。増やすときは数も合わせる)
	static constexpr int MESSAGE_COUNT = 3;
	static constexpr const char* MESSAGE_TEXT[MESSAGE_COUNT] =
	{
		"清掃員は、二度と戻ってこなかった",
		"行方不明者 １名",
		"本日の給料　０円",
	};
	static constexpr unsigned int MESSAGE_COLOR = 0xffffff;

	// 下の案内の文字と色
	static constexpr const char* HINT_TEXT = "SPACE：タイトルへ";
	static constexpr unsigned int HINT_COLOR = 0xffffff;

	// 画面の高さに対する、位置の割合(上の文字、一言、案内)
	static constexpr float TITLE_Y_RATE = 0.35f;
	static constexpr float MESSAGE_Y_RATE = 0.55f;
	static constexpr float HINT_Y_RATE = 0.85f;

	// 表示の時間(秒)
	static constexpr float TITLE_FADE_SEC = 0.5f;     // 上の文字が現れる時間(0 = 最初から出す)
	static constexpr float MESSAGE_DELAY_SEC = 0.7f;  // 一言が出始めるまでの時間
	static constexpr float MESSAGE_FADE_SEC = 1.3f;   // 一言が現れる時間(長いほどゆっくり)
	static constexpr float INPUT_WAIT_SEC = 1.8f;     // 案内を出して、操作を受け付けるまでの時間

	// 透明度の最大
	static constexpr int ALPHA_MAX = 255;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// コンストラクタ
	GameOverScene(void);

	// デストラクタ
	~GameOverScene(void) override;

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Release(void) override;

private:

	// 始まってからの経過時間(秒)
	float timer_;

	// 今回選んだ一言の番号
	int messageIndex_;

	// 時間から、透明度を求める(delay 秒たってから、fade 秒かけて濃くする)
	static int ToAlpha(float elapsed, float delay, float fade);

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

};