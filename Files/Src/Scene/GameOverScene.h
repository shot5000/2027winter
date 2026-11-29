#pragma once
#include "SceneBase.h"

class GameOverScene : public SceneBase
{

public:

	// 中央の文字と、その大きさ、色
	static constexpr const char* TITLE_TEXT = "ゲームオーバー";
	static constexpr int TITLE_FONT_SIZE = 64;
	static constexpr unsigned int TITLE_COLOR = 0xff3333;

	// 下の案内の文字と色
	static constexpr const char* HINT_TEXT = "SPACE：タイトルへ";
	static constexpr unsigned int HINT_COLOR = 0xffffff;

	// 画面の高さに対する、案内の位置の割合
	static constexpr float HINT_Y_RATE = 0.8f;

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

	// 文字を左右中央にそろえて描く
	void DrawCenterString(
		int centerX, int posY, const char* text, unsigned int color) const;

};