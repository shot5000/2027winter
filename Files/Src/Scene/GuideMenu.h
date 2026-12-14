#pragma once

// 操作説明の画面。タイトル、ショップ、ゲームで共通で使う
class GuideMenu
{

public:

	// 更新の結果
	enum class RESULT
	{
		NONE,  // 開いたまま
		CLOSE, // 閉じた
	};

	// 画面の題名と、操作説明の文字
	static constexpr const char* TITLE_TEXT = "操作説明";
	static constexpr int GUIDE_COUNT = 6;
	static constexpr const char* GUIDE_TEXT[GUIDE_COUNT] =
	{
		"移動　　　　　：W A S D",
		"走る　　　　　：左Shift + 移動",
		"攻撃　　　　　：左クリック",
		"掃除　　　　　：Eの長押し",
		"ドア・拾う　　：E",
		"メニュー　　　：ESC",
	};

	// 文字の色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;

	// 後ろを暗くする色と濃さ
	static constexpr unsigned int DIM_COLOR = 0x000000;
	static constexpr int DIM_ALPHA = 200;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// 表示位置(画面の中心からのずれ)
	static constexpr int TITLE_OFFSET_Y = -170;
	static constexpr int ROW_OFFSET_Y = -90;
	static constexpr int ROW_ADD_Y = 50;

	// コンストラクタ
	GuideMenu(void);

	// デストラクタ
	~GuideMenu(void);

	// 開く
	void Open(void);

	// 開いているか
	bool IsOpen(void) const;

	// 更新(Enter・Space・ESCで閉じる)
	RESULT Update(void);

	// 描画(開いているときだけ描く)
	void Draw(void) const;

private:

	// 開いているか
	bool isOpen_;

};