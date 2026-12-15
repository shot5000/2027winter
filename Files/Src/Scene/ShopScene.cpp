#include <cstdio>
#include <cstring>
#include <DxLib.h>
#include "../Common/GameResult.h"
#include "../Manager/Camera.h"
#include "../Manager/InputManager.h"
#include "../Manager/ParamManager.h"
#include "../Manager/SceneManager.h"
#include "ShopScene.h"

ShopScene::ShopScene(void)
	: SceneBase(), pauseMenu_(RESUME_TEXT), backMenu_(BACK_TEXT),
	buyMenu_(BUY_QUESTION), emptyMenu_(EMPTY_QUESTION, EMPTY_SUB_TEXT)
{
	selected_ = 0;
	message_ = nullptr;
	messageTimer_ = 0.0f;
}

ShopScene::~ShopScene(void)
{
}

void ShopScene::Init(void)
{
	// アイテムの性能(JSON)を、最新の内容に読み直す
	ParamManager::GetInstance().Load();

	// マウスカーソルを出す
	SceneManager::GetInstance().GetCamera()->ChangeMode(Camera::MODE::FIXED_POINT);

	CreateSlots();
	cart_.clear();
	selected_ = 0;
	message_ = nullptr;
	messageTimer_ = 0.0f;
}

void ShopScene::Update(void)
{
	// メニューが開いている間は、メニューだけ動かす
	if (IsMenuOpen())
	{
		UpdateMenu();
		return;
	}

	// ESCキーで、メニューを開く
	if (InputManager::GetInstance().IsTrgDown(KEY_INPUT_ESCAPE))
	{
		pauseMenu_.Open();
		return;
	}

	// メッセージを出す残り時間を進める
	if (messageTimer_ > 0.0f)
	{
		messageTimer_ -= SceneManager::GetInstance().GetDeltaTime();
	}

	UpdateKey();
}

void ShopScene::Draw(void)
{
	// 背景
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	DrawBox(0, 0, screenW_, screenH_, BACK_COLOR, TRUE);

	// タイトル
	AREA titleArea_ = { 0, TITLE_Y, screenW_, LINE_H };
	DrawCenterString(titleArea_, TITLE_TEXT, TEXT_COLOR);

	// メッセージ(時間の間だけ)
	if (message_ != nullptr && messageTimer_ > 0.0f)
	{
		AREA msgArea_ = { 0, MESSAGE_Y, screenW_, LINE_H };
		DrawCenterString(msgArea_, message_, MESSAGE_COLOR);
	}

	// アイテム
	for (int i_ = 0; i_ < static_cast<int>(slots_.size()); i_++)
	{
		DrawCell(i_);
	}

	// 下の段(お金、カート、購入ボタン)
	DrawBottom();

	// メニュー(出ているときだけ描かれる。いちばん手前)
	pauseMenu_.Draw();
	settingMenu_.Draw();
	guideMenu_.Draw();
	backMenu_.Draw();
	buyMenu_.Draw();
	emptyMenu_.Draw();
}

void ShopScene::Release(void)
{
	slots_.clear();
	cart_.clear();
}

bool ShopScene::IsMenuOpen(void) const
{
	return pauseMenu_.IsOpen() || settingMenu_.IsOpen() || guideMenu_.IsOpen()
		|| backMenu_.IsOpen() || buyMenu_.IsOpen() || emptyMenu_.IsOpen();
}

void ShopScene::UpdateMenu(void)
{
	// 設定が開いているときは、閉じたら設定にカーソルを合わせて戻る
	if (settingMenu_.IsOpen())
	{
		if (settingMenu_.Update() == SettingMenu::RESULT::CLOSE)
		{
			pauseMenu_.Open(PauseMenu::CHOICE::SETTING);
		}
		return;
	}

	// 操作説明も、同じ
	if (guideMenu_.IsOpen())
	{
		if (guideMenu_.Update() == GuideMenu::RESULT::CLOSE)
		{
			pauseMenu_.Open(PauseMenu::CHOICE::GUIDE);
		}
		return;
	}

	// 購入の確認(はいで、お金を払ってゲームへ。いいえは、ショップに戻る)
	if (buyMenu_.IsOpen())
	{
		if (buyMenu_.Update() == PauseScene::RESULT::YES)
		{
			Purchase();
		}
		return;
	}

	// 何も買わずに進む確認(モップだけで始める)
	if (emptyMenu_.IsOpen())
	{
		if (emptyMenu_.Update() == PauseScene::RESULT::YES)
		{
			StartGame();
		}
		return;
	}

	// タイトルに戻る確認
	if (backMenu_.IsOpen())
	{
		switch (backMenu_.Update())
		{
		case PauseScene::RESULT::YES:
			SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::TITLE);
			break;
		case PauseScene::RESULT::NO:
			pauseMenu_.Open(PauseMenu::CHOICE::TITLE);
			break;
		default:
			break;
		}
		return;
	}

	switch (pauseMenu_.Update())
	{
	case PauseMenu::RESULT::SETTING:
		settingMenu_.Open();
		break;
	case PauseMenu::RESULT::GUIDE:
		guideMenu_.Open();
		break;
	case PauseMenu::RESULT::TITLE:
		backMenu_.Open();
		break;
	default:
		break;
	}
}

void ShopScene::UpdateKey(void)
{
	InputManager& input_ = InputManager::GetInstance();

	// 選ぶ(WASDと矢印)
	if (input_.IsTrgDown(KEY_INPUT_W) || input_.IsTrgDown(KEY_INPUT_UP))
	{
		MoveSelect(0, -1);
	}
	if (input_.IsTrgDown(KEY_INPUT_S) || input_.IsTrgDown(KEY_INPUT_DOWN))
	{
		MoveSelect(0, 1);
	}
	if (input_.IsTrgDown(KEY_INPUT_A) || input_.IsTrgDown(KEY_INPUT_LEFT))
	{
		MoveSelect(-1, 0);
	}
	if (input_.IsTrgDown(KEY_INPUT_D) || input_.IsTrgDown(KEY_INPUT_RIGHT))
	{
		MoveSelect(1, 0);
	}

	// 決定
	if (input_.IsTrgDown(KEY_INPUT_RETURN) || input_.IsTrgDown(KEY_INPUT_SPACE))
	{
		Decide();
	}
}

void ShopScene::MoveSelect(int dirX, int dirY)
{
	// アイテムの上にいるとき
	if (selected_ < ITEM_COUNT)
	{
		int col_ = selected_ % COLUMN_COUNT;
		int row_ = selected_ / COLUMN_COUNT;

		// 一番下の行から下に動くと、下の段へ(左の列はカートの先頭、右の列は購入ボタン)
		if (dirY > 0 && row_ == ROW_COUNT - 1)
		{
			selected_ = (col_ == 0) ? CART_START_INDEX : BUTTON_INDEX;
			return;
		}

		col_ += dirX;
		row_ += dirY;
		if (col_ < 0 || col_ >= COLUMN_COUNT || row_ < 0 || row_ >= ROW_COUNT)
		{
			return;
		}
		selected_ = row_ * COLUMN_COUNT + col_;
		return;
	}

	// 下の段にいるとき: 上に動くと、一番下の行のアイテムへ戻る
	if (dirY < 0)
	{
		int col_ = (selected_ == BUTTON_INDEX) ? COLUMN_COUNT - 1 : 0;
		selected_ = (ROW_COUNT - 1) * COLUMN_COUNT + col_;
		return;
	}

	// 左右で、カートの枠と購入ボタンの間を動く
	int next_ = selected_ + dirX;
	if (next_ >= CART_START_INDEX && next_ <= BUTTON_INDEX)
	{
		selected_ = next_;
	}
}

void ShopScene::Decide(void)
{
	if (selected_ < ITEM_COUNT)
	{
		AddToCart(selected_);
	}
	else if (selected_ < BUTTON_INDEX)
	{
		RemoveFromCart(selected_ - CART_START_INDEX);
	}
	else
	{
		PressPurchase();
	}
}

void ShopScene::AddToCart(int index)
{
	// 同じアイテムも入れられるが、数には限りがある
	if (static_cast<int>(cart_.size()) >= CART_MAX)
	{
		SetMessage(MSG_FULL);
		return;
	}
	cart_.push_back(index);
}

void ShopScene::RemoveFromCart(int slot)
{
	if (slot < 0 || slot >= static_cast<int>(cart_.size()))
	{
		return;
	}
	cart_.erase(cart_.begin() + slot);
}

void ShopScene::PressPurchase(void)
{
	// お金が足りないときは、進めない
	if (GetRemainMoney() < 0)
	{
		SetMessage(MSG_SHORT);
		return;
	}

	// カートが空のときは、何も買わずに進む確認
	if (cart_.empty())
	{
		emptyMenu_.Open();
		return;
	}

	// 買うものがあるときは、金額を見せて確認する
	char sub_[SUB_BUF_SIZE];
	snprintf(sub_, sizeof(sub_), BUY_SUB_TEXT,
		FormatMoney(GetCartTotal()).c_str(), FormatMoney(GetRemainMoney()).c_str());
	buyMenu_.SetSubText(sub_);
	buyMenu_.Open();
}

void ShopScene::Purchase(void)
{
	// お金を払うのは、ここ(購入を確定したとき)
	if (!GameResult::SpendMoney(GetCartTotal()))
	{
		SetMessage(MSG_SHORT);
		return;
	}

	// 購入したアイテムを、入れた順に、一覧へ足す(ゲームの最初に、スロットへ入る)
	for (int index_ : cart_)
	{
		GameResult::AddPurchased(static_cast<int>(STOCK[index_]));
	}
	StartGame();
}

void ShopScene::StartGame(void)
{
	SceneManager::GetInstance().ChangeScene(SceneManager::SCENE_ID::GAME);
}

void ShopScene::SetMessage(const char* message)
{
	message_ = message;
	messageTimer_ = MESSAGE_TIME;
}

int ShopScene::GetCartTotal(void) const
{
	int total_ = 0;
	for (int index_ : cart_)
	{
		total_ += slots_[index_].param_.price_;
	}
	return total_;
}

int ShopScene::GetRemainMoney(void) const
{
	return GameResult::GetMoney() - GetCartTotal();
}

std::string ShopScene::FormatMoney(int value)
{
	bool isMinus_ = value < 0;
	std::string digits_ = std::to_string(isMinus_ ? -value : value);

	// 下の桁から数えて、3桁ごとにカンマを入れる
	std::string result_;
	int count_ = 0;
	for (int i_ = static_cast<int>(digits_.size()) - 1; i_ >= 0; i_--)
	{
		result_.insert(result_.begin(), digits_[i_]);
		count_++;
		if (count_ % DIGIT_GROUP == 0 && i_ > 0)
		{
			result_.insert(result_.begin(), DIGIT_SEPARATOR);
		}
	}

	if (isMinus_)
	{
		result_.insert(result_.begin(), '-');
	}
	return result_;
}

void ShopScene::CreateSlots(void)
{
	slots_.clear();
	for (int i_ = 0; i_ < ITEM_COUNT; i_++)
	{
		SLOT slot_;
		slot_.def_ = &ItemManager::ITEM_TABLE[static_cast<int>(STOCK[i_])];
		slot_.param_ = ParamManager::GetInstance().GetItem(slot_.def_->paramId_);

		// ステータス(増やすときは、ここに足す。左の列の下から、順に並ぶ)
		const ItemParam& p_ = slot_.param_;
		bool isCleanOnly_ = slot_.def_->param_.kind_ == ItemBase::KIND::CLEAN;
		float reachRate_ = isCleanOnly_
			? ToRate(p_.cleanReach_, CLEAN_REACH_MAX)
			: ToRate(p_.attackReach_, ATTACK_REACH_MAX);
		float weightRate_ = ToRate(
			MOVE_RATE_MAX - p_.moveSpeedRate_, MOVE_RATE_MAX - MOVE_RATE_MIN);

		// 耐久が0のものは、使える回数に限りがない(ゲージはいっぱい)
		float durabilityRate_ = (p_.durability_ <= 0)
			? RATE_MAX
			: ToRate(static_cast<float>(p_.durability_), DURABILITY_MAX);

		slot_.stats_.push_back({ LABEL_ATTACK, ToRate(
			static_cast<float>(p_.attackPower_), ATTACK_POWER_MAX) });
		slot_.stats_.push_back({ LABEL_REACH, reachRate_ });
		slot_.stats_.push_back({ LABEL_CLEAN, ToRate(
			p_.cleanSpeed_, CLEAN_SPEED_MAX) });
		slot_.stats_.push_back({ LABEL_WEIGHT, weightRate_ });
		slot_.stats_.push_back({ LABEL_DURABILITY, durabilityRate_ });

		slots_.push_back(slot_);
	}
}

float ShopScene::ToRate(float value, float maxValue)
{
	float rate_ = value / maxValue;
	if (rate_ < RATE_MIN)
	{
		rate_ = RATE_MIN;
	}
	if (rate_ > RATE_MAX)
	{
		rate_ = RATE_MAX;
	}
	return rate_;
}

ShopScene::AREA ShopScene::GetCellArea(int index) const
{
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);

	// 画面の大きさから、マス1つの大きさを決める
	int cellW_ = (screenW_ - MARGIN_X * 2 - CELL_GAP_X * (COLUMN_COUNT - 1)) / COLUMN_COUNT;
	int gridH_ = screenH_ - TOP_AREA - BOTTOM_AREA;
	int cellH_ = (gridH_ - CELL_GAP_Y * (ROW_COUNT - 1)) / ROW_COUNT;

	int col_ = index % COLUMN_COUNT;
	int row_ = index / COLUMN_COUNT;
	AREA area_;
	area_.x_ = MARGIN_X + (cellW_ + CELL_GAP_X) * col_;
	area_.y_ = TOP_AREA + (cellH_ + CELL_GAP_Y) * row_;
	area_.w_ = cellW_;
	area_.h_ = cellH_;
	return area_;
}

ShopScene::AREA ShopScene::GetCartArea(int slot) const
{
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);

	// 購入ボタンの左に、少し間をあけて、右端をそろえて並べる
	int buttonX_ = GetButtonArea().x_;
	int fromRight_ = CART_MAX - slot;

	AREA area_;
	area_.x_ = buttonX_ - CART_BUTTON_GAP
		- CART_SIZE * fromRight_ - CART_GAP * (fromRight_ - 1);
	area_.y_ = screenH_ - BOTTOM_AREA + (BOTTOM_AREA - CART_SIZE) / CENTER_DIV;
	area_.w_ = CART_SIZE;
	area_.h_ = CART_SIZE;
	return area_;
}

ShopScene::AREA ShopScene::GetButtonArea(void) const
{
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);

	// 右端に、購入ボタン
	AREA area_;
	area_.w_ = BUTTON_W;
	area_.h_ = BUTTON_H;
	area_.x_ = screenW_ - MARGIN_X - BUTTON_W;
	area_.y_ = screenH_ - BOTTOM_AREA + (BOTTOM_AREA - BUTTON_H) / CENTER_DIV;
	return area_;
}

void ShopScene::DrawCell(int index) const
{
	const SLOT& slot_ = slots_[index];
	AREA cell_ = GetCellArea(index);

	// 背景
	DrawBox(cell_.x_, cell_.y_, cell_.x_ + cell_.w_, cell_.y_ + cell_.h_, CELL_COLOR, TRUE);

	// アイコン(画像ができるまでは仮の四角)
	AREA icon_ = { cell_.x_ + PADDING, cell_.y_ + PADDING, ICON_SIZE, ICON_SIZE };
	DrawBox(icon_.x_, icon_.y_, icon_.x_ + icon_.w_, icon_.y_ + icon_.h_, ICON_COLOR, TRUE);
	DrawCenterString(icon_, ICON_TEXT, TEXT_COLOR);

	// 名前、値段、説明文
	int textX_ = icon_.x_ + ICON_SIZE + PADDING;
	int textW_ = cell_.x_ + cell_.w_ - PADDING - textX_;
	DrawString(textX_, cell_.y_ + PADDING, slot_.def_->param_.name_, TEXT_COLOR);

	// 値段は、カートに入れた分を引いた所持金で、買えるかどうかを見る
	char priceText_[TEXT_BUF_SIZE];
	snprintf(priceText_, sizeof(priceText_), PRICE_TEXT, slot_.param_.price_);
	unsigned int priceColor_ = (GetRemainMoney() >= slot_.param_.price_)
		? PRICE_COLOR : SHORT_COLOR;
	DrawString(textX_, cell_.y_ + PADDING + LINE_H, priceText_, priceColor_);

	DrawWrapped(
		slot_.param_.description_, textX_, cell_.y_ + PADDING + LINE_H * 2,
		textW_, TEXT_COLOR);

	// ステータス
	DrawStats(slot_, cell_, textX_, textW_);

	DrawFrame(cell_, index == selected_);
}

void ShopScene::DrawStats(
	const SLOT& slot, const AREA& cell, int textX, int textW) const
{
	// マスの下から、ステータスを2列で並べる
	int statCount_ = static_cast<int>(slot.stats_.size());
	int rowCount_ = (statCount_ + STAT_COLUMN_COUNT - 1) / STAT_COLUMN_COUNT;
	int top_ = cell.y_ + cell.h_ - PADDING - rowCount_ * STAT_LINE_H;
	int statW_ = textW / STAT_COLUMN_COUNT;
	int gaugeW_ = statW_ - LABEL_W - GAUGE_GAP;

	for (int i_ = 0; i_ < statCount_; i_++)
	{
		int x_ = textX + statW_ * (i_ % STAT_COLUMN_COUNT);
		int y_ = top_ + STAT_LINE_H * (i_ / STAT_COLUMN_COUNT);

		DrawString(x_, y_, slot.stats_[i_].label_, TEXT_COLOR);

		// ゲージ(背景の上に、割合だけ重ねる)
		int gaugeX_ = x_ + LABEL_W;
		int gaugeY_ = y_ + (STAT_LINE_H - GAUGE_H) / CENTER_DIV;
		DrawBox(gaugeX_, gaugeY_, gaugeX_ + gaugeW_, gaugeY_ + GAUGE_H, GAUGE_BACK_COLOR, TRUE);
		int fillW_ = static_cast<int>(gaugeW_ * slot.stats_[i_].rate_);
		DrawBox(gaugeX_, gaugeY_, gaugeX_ + fillW_, gaugeY_ + GAUGE_H, GAUGE_COLOR, TRUE);
	}
}

void ShopScene::DrawBottom(void) const
{
	int screenW_ = 0;
	int screenH_ = 0;
	GetDrawScreenSize(&screenW_, &screenH_);
	int rowTop_ = screenH_ - BOTTOM_AREA;
	int centerY_ = rowTop_ + BOTTOM_AREA / CENTER_DIV;

	DrawMoney(centerY_);
	for (int i_ = 0; i_ < CART_MAX; i_++)
	{
		DrawCartSlot(i_);
	}
	DrawButton();
}

void ShopScene::DrawMoney(int centerY) const
{
	// カートの分を引いた所持金(足りないときはマイナスで、赤くなる)
	int remain_ = GetRemainMoney();
	unsigned int color_ = (remain_ < 0) ? MINUS_COLOR : MONEY_COLOR;

	// 左に、コインの絵
	int coinX_ = MARGIN_X + COIN_R;
	DrawCircle(coinX_, centerY, COIN_R, COIN_COLOR, TRUE);
	AREA coinArea_ = { coinX_ - COIN_R, centerY - COIN_R, COIN_R * 2, COIN_R * 2 };
	DrawCenterString(coinArea_, COIN_TEXT, COIN_TEXT_COLOR);

	// その右に、金額(大きい文字で、あとで元の大きさに戻す)
	std::string text_ = FormatMoney(remain_) + MONEY_UNIT;
	int oldFontSize_ = GetFontSize();
	SetFontSize(MONEY_FONT_SIZE);
	DrawString(
		MARGIN_X + COIN_R * 2 + COIN_GAP, centerY - MONEY_FONT_SIZE / CENTER_DIV,
		text_.c_str(), color_);
	SetFontSize(oldFontSize_);
}

void ShopScene::DrawCartSlot(int slot) const
{
	AREA area_ = GetCartArea(slot);
	bool isFilled_ = slot < static_cast<int>(cart_.size());

	DrawBox(
		area_.x_, area_.y_, area_.x_ + area_.w_, area_.y_ + area_.h_,
		isFilled_ ? ICON_COLOR : CART_EMPTY_COLOR, TRUE);

	// 入っているときは、アイコン(画像ができるまでは仮の文字)
	if (isFilled_)
	{
		DrawCenterString(area_, ICON_TEXT, TEXT_COLOR);
	}

	DrawFrame(area_, selected_ == CART_START_INDEX + slot);
}

void ShopScene::DrawButton(void) const
{
	AREA button_ = GetButtonArea();

	// お金が足りないときは、灰色にする
	bool isDisabled_ = GetRemainMoney() < 0;
	DrawBox(
		button_.x_, button_.y_, button_.x_ + button_.w_, button_.y_ + button_.h_,
		isDisabled_ ? DISABLED_COLOR : CELL_COLOR, TRUE);
	DrawCenterString(
		button_, PURCHASE_TEXT, isDisabled_ ? DISABLED_TEXT_COLOR : TEXT_COLOR);
	DrawFrame(button_, selected_ == BUTTON_INDEX);
}

void ShopScene::DrawFrame(const AREA& area, bool isSelected) const
{
	unsigned int color_ = isSelected ? SELECT_FRAME_COLOR : FRAME_COLOR;
	int thick_ = isSelected ? SELECT_FRAME_THICK : FRAME_THICK;
	for (int t_ = 0; t_ < thick_; t_++)
	{
		DrawBox(
			area.x_ + t_, area.y_ + t_,
			area.x_ + area.w_ - t_, area.y_ + area.h_ - t_,
			color_, FALSE);
	}
}

void ShopScene::DrawCenterString(
	const AREA& area, const char* text, unsigned int color) const
{
	// 文字の幅を測って、範囲の左右中央にそろえる(縦は、範囲の中央)
	int textW_ = GetDrawStringWidth(text, static_cast<int>(strlen(text)));
	int x_ = area.x_ + (area.w_ - textW_) / CENTER_DIV;
	int y_ = area.y_ + (area.h_ - LINE_H) / CENTER_DIV;
	DrawString(x_, y_, text, color);
}

int ShopScene::DrawWrapped(
	const std::string& text, int x, int y, int maxWidth, unsigned int color) const
{
	// 1文字ずつ足していって、幅を超えたら次の行にする
	std::string line_;
	int lineCount_ = 0;
	size_t pos_ = 0;
	while (pos_ < text.size())
	{
		int bytes_ = GetCharBytes(GetUseCharCodeFormat(), text.c_str() + pos_);
		if (bytes_ <= 0)
		{
			bytes_ = 1;
		}
		std::string ch_ = text.substr(pos_, bytes_);
		std::string next_ = line_ + ch_;

		if (!line_.empty()
			&& GetDrawStringWidth(next_.c_str(), static_cast<int>(next_.size())) > maxWidth)
		{
			DrawString(x, y + LINE_H * lineCount_, line_.c_str(), color);
			lineCount_++;
			next_ = ch_;
		}
		line_ = next_;
		pos_ += bytes_;
	}

	if (!line_.empty())
	{
		DrawString(x, y + LINE_H * lineCount_, line_.c_str(), color);
		lineCount_++;
	}
	return lineCount_;
}