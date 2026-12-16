#pragma once
#include <string>
#include <vector>
#include "SceneBase.h"
#include "GuideMenu.h"
#include "PauseMenu.h"
#include "PauseScene.h"
#include "SettingMenu.h"
#include "../Object/Item/ItemManager.h"
#include "../Object/Item/ItemParam.h"

class ShopScene : public SceneBase
{

public:

	// 並べるアイテムの数と、列の数
	static constexpr int ITEM_COUNT = 6;
	static constexpr int COLUMN_COUNT = 2;
	static constexpr int ROW_COUNT = ITEM_COUNT / COLUMN_COUNT;

	// 並べるアイテム(入れ替えるときは、ここを変える)
	static constexpr ItemManager::ITEM_ID STOCK[ITEM_COUNT] = {
		ItemManager::ITEM_ID::BROOM,
		ItemManager::ITEM_ID::VACUUM,
		ItemManager::ITEM_ID::SPRAY,
		ItemManager::ITEM_ID::TALISMAN,
		ItemManager::ITEM_ID::BAT,
		ItemManager::ITEM_ID::SPONGE,
	};

	// カートに入れられる数(モップとは別に、スロットに入る数)
	static constexpr int CART_MAX = 3;

	// 選んでいる場所の番号(0~5がアイテム、そのあとにカートの枠、最後に購入ボタン)
	static constexpr int CART_START_INDEX = ITEM_COUNT;
	static constexpr int BUTTON_INDEX = ITEM_COUNT + CART_MAX;

	// ステータスの表示の基準(この値で、ゲージがいっぱいになる)
	static constexpr float ATTACK_POWER_MAX = 10.0f;
	static constexpr float CLEAN_SPEED_MAX = 2.0f;
	static constexpr float ATTACK_REACH_MAX = 60.0f;
	static constexpr float CLEAN_REACH_MAX = 200.0f;
	static constexpr float DURABILITY_MAX = 20.0f;

	// 重さの表示の基準(歩く速さの割合が小さいほど重い)
	static constexpr float MOVE_RATE_MIN = 0.75f;
	static constexpr float MOVE_RATE_MAX = 1.0f;

	// ゲージの割合の、最小と最大
	static constexpr float RATE_MIN = 0.0f;
	static constexpr float RATE_MAX = 1.0f;

	// ステータスの名前(左の列の下から、順に並ぶ)
	static constexpr const char* LABEL_ATTACK = "攻撃力";
	static constexpr const char* LABEL_CLEAN = "掃除力";
	static constexpr const char* LABEL_REACH = "リーチ";
	static constexpr const char* LABEL_WEIGHT = "重さ";
	static constexpr const char* LABEL_DURABILITY = "耐久";

	// 画面の配置
	static constexpr int MARGIN_X = 30;
	static constexpr int TITLE_Y = 16;
	static constexpr int MESSAGE_Y = 40;
	static constexpr int TOP_AREA = 60;
	static constexpr int BOTTOM_AREA = 96;
	static constexpr int CELL_GAP_X = 16;
	static constexpr int CELL_GAP_Y = 8;

	// マスの中の配置
	static constexpr int PADDING = 10;
	static constexpr int ICON_SIZE = 100;
	static constexpr int LINE_H = 20;
	static constexpr int STAT_LINE_H = 18;
	static constexpr int STAT_COLUMN_COUNT = 2;
	static constexpr int LABEL_W = 56;
	static constexpr int GAUGE_H = 10;
	static constexpr int GAUGE_GAP = 8;

	// 下の段の配置(お金、カートの枠、購入ボタン)
	static constexpr int MONEY_W = 240;
	static constexpr int COIN_R = 18;
	static constexpr int COIN_GAP = 10;
	static constexpr int MONEY_FONT_SIZE = 28;
	static constexpr int CART_SIZE = 72;
	static constexpr int CART_GAP = 12;
	static constexpr int CART_BUTTON_GAP = 32;
	static constexpr int BUTTON_W = 200;
	static constexpr int BUTTON_H = 56;

	// 枠の太さ(選んでいるマスは太くする)
	static constexpr int FRAME_THICK = 1;
	static constexpr int SELECT_FRAME_THICK = 3;

	// 金額の区切り(3桁ごとにカンマ)
	static constexpr int DIGIT_GROUP = 3;
	static constexpr char DIGIT_SEPARATOR = ',';

	// 色
	static constexpr unsigned int BACK_COLOR = 0x202020;
	static constexpr unsigned int CELL_COLOR = 0x333333;
	static constexpr unsigned int ICON_COLOR = 0x555555;
	static constexpr unsigned int FRAME_COLOR = 0x888888;
	static constexpr unsigned int SELECT_FRAME_COLOR = 0xffff00;
	static constexpr unsigned int TEXT_COLOR = 0xffffff;
	static constexpr unsigned int PRICE_COLOR = 0xffff00;
	static constexpr unsigned int SHORT_COLOR = 0xff4444;
	static constexpr unsigned int MONEY_COLOR = 0xffff00;
	static constexpr unsigned int MINUS_COLOR = 0xff4444;
	static constexpr unsigned int COIN_COLOR = 0xffcc00;
	static constexpr unsigned int COIN_TEXT_COLOR = 0x202020;
	static constexpr unsigned int CART_EMPTY_COLOR = 0x2a2a2a;
	static constexpr unsigned int DISABLED_COLOR = 0x555555;
	static constexpr unsigned int DISABLED_TEXT_COLOR = 0x999999;
	static constexpr unsigned int GAUGE_BACK_COLOR = 0x444444;
	static constexpr unsigned int GAUGE_COLOR = 0x66ccff;
	static constexpr unsigned int MESSAGE_COLOR = 0xffaa00;

	// 文字
	static constexpr const char* TITLE_TEXT = "ショップ";
	static constexpr const char* MONEY_UNIT = "円";
	static constexpr const char* COIN_TEXT = "￥";
	static constexpr const char* PRICE_TEXT = "%d円";
	static constexpr const char* ICON_TEXT = "ICON";
	static constexpr const char* PURCHASE_TEXT = "購入する";
	static constexpr const char* MSG_FULL = "カートがいっぱいです";
	static constexpr const char* MSG_SHORT = "お金が足りません";
	static constexpr const char* RESUME_TEXT = "ショップに戻る";
	static constexpr const char* BACK_TEXT = "タイトルに戻りますか？";

	// 購入の確認の文字(2行目の %s には、金額が入る)
	static constexpr const char* BUY_QUESTION = "購入してゲームを始めますか？";
	static constexpr const char* BUY_SUB_TEXT = "合計 %s円　購入後の所持金 %s円";
	static constexpr const char* EMPTY_QUESTION = "何も買わずにゲームを始めますか？";
	static constexpr const char* EMPTY_SUB_TEXT = "モップが1本支給されます。";

	// メッセージを出す時間(秒)
	static constexpr float MESSAGE_TIME = 1.5f;

	// 文字を作るバッファの大きさ
	static constexpr int TEXT_BUF_SIZE = 32;
	static constexpr int SUB_BUF_SIZE = 96;

	// 画面中心の計算用
	static constexpr int CENTER_DIV = 2;

	// コンストラクタ
	ShopScene(void);

	// デストラクタ
	~ShopScene(void) override;

	void Init(void) override;
	void Update(void) override;
	void Draw(void) override;
	void Release(void) override;

private:

	// ステータス1つ(名前と、ゲージの割合)
	struct STAT
	{
		const char* label_;
		float rate_;
	};

	// ショップに並ぶアイテム1つ
	struct SLOT
	{
		const ItemManager::ITEM_DEF* def_;
		ItemParam param_;
		std::vector<STAT> stats_;
	};

	// 長方形の範囲
	struct AREA
	{
		int x_;
		int y_;
		int w_;
		int h_;
	};

	// 並んでいるアイテム
	std::vector<SLOT> slots_;

	// カートに入っているアイテム(slots_ の番号を、入れた順に持つ)
	std::vector<int> cart_;

	// 選んでいる場所
	int selected_;

	// 画面に出すメッセージと、残り時間
	const char* message_;
	float messageTimer_;

	// ESCのメニュー、設定、操作説明、タイトルに戻る確認
	PauseMenu pauseMenu_;
	SettingMenu settingMenu_;
	GuideMenu guideMenu_;
	PauseScene backMenu_;

	// 購入の確認、何も買わずに進む確認
	PauseScene buyMenu_;
	PauseScene emptyMenu_;

	// メニューの更新
	bool IsMenuOpen(void) const;
	void UpdateMenu(void);

	// キー操作
	void UpdateKey(void);
	void MoveSelect(int dirX, int dirY);

	// 決定(アイテムならカートへ、カートの枠なら取り出す、ボタンなら購入へ)
	void Decide(void);
	void AddToCart(int index);
	void RemoveFromCart(int slot);
	void PressPurchase(void);
	void Purchase(void);
	void StartGame(void);
	void SetMessage(const char* message);

	// カートの合計金額と、カートを引いた所持金
	int GetCartTotal(void) const;
	int GetRemainMoney(void) const;

	// 金額を、3桁ごとのカンマ区切りの文字にする(マイナスにも対応)
	static std::string FormatMoney(int value);

	// 並べるアイテムを作る
	void CreateSlots(void);
	static float ToRate(float value, float maxValue);

	// マスと、カートの枠と、ボタンの範囲
	AREA GetCellArea(int index) const;
	AREA GetCartArea(int slot) const;
	AREA GetButtonArea(void) const;

	// 描画
	void DrawCell(int index) const;
	void DrawStats(const SLOT& slot, const AREA& cell, int textX, int textW) const;
	void DrawBottom(void) const;
	void DrawMoney(int centerY) const;
	void DrawCartSlot(int slot) const;
	void DrawButton(void) const;
	void DrawFrame(const AREA& area, bool isSelected) const;
	void DrawCenterString(
		const AREA& area, const char* text, unsigned int color) const;
	int DrawWrapped(
		const std::string& text, int x, int y, int maxWidth, unsigned int color) const;

};