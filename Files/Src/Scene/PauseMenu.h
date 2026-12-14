#pragma once
#include <string>

// ESCで開く、3つの選択肢のメニュー(ゲームに戻る、設定、タイトルに戻る)
class PauseMenu
{

public:

	// 選んだ結果
	enum class RESULT
	{
		NONE,    // まだ選んでいない
		RESUME,  // 戻る
		SETTING, // 設定
		GUIDE,   // 操作説明
		TITLE,   // タイトルに戻る
	};

	// 選択肢
	enum class CHOICE { RESUME, SETTING, GUIDE, TITLE, MAX };
	static constexpr int CHOICE_COUNT = static_cast<int>(CHOICE::MAX);

	// 戻る以外の選択肢の文字
	static constexpr const char* SETTING_TEXT = "設定";
	static constexpr const char* TITLE_TEXT = "タイトルに戻る";
	static constexpr const char* GUIDE_TEXT = "操作説明";

	// 文字の色
	static constexpr unsigned int NORMAL_COLOR = 0xffffff;
	static constexpr unsigned int HIGHLIGHT_COLOR = 0xffff00;

	// 後ろを暗くする色と濃さ
	static constexpr unsigned int DIM_COLOR = 0x000000;
	static constexpr int DIM_ALPHA = 150;

	// 画面の中心の計算用
	static constexpr int CENTER_DIV = 2;

	// 表示位置(画面の中心からのずれ)
	static constexpr int CHOICE_OFFSET_Y = -85;
	static constexpr int CHOICE_ADD_Y = 50;

	// コンストラクタ(1つ目の選択肢の文字を受け取る)
	PauseMenu(const std::string& resumeText);

	// デストラクタ
	~PauseMenu(void);

	// 開く(カーソルの開始位置を決められる。何も渡さなければ1つ目)
	void Open(CHOICE start = CHOICE::RESUME);

	// 開いているか
	bool IsOpen(void) const;

	// 更新(選んだら、その結果を返して閉じる)
	RESULT Update(void);

	// 描画(開いているときだけ描く)
	void Draw(void) const;

private:

	// 選択肢の文字
	std::string choiceText_[CHOICE_COUNT];

	// 開いているか
	bool isOpen_;

	// カーソルの位置
	int index_;

};