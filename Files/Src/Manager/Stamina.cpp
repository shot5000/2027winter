#include <DxLib.h>
#include "Stamina.h"

Stamina::Stamina(void)
{
	value_ = MAX_VALUE;
	isExhausted_ = false;
	delayTimer_ = 0.0f;
}

void Stamina::Init(void)
{
	value_ = MAX_VALUE;
	isExhausted_ = false;
	delayTimer_ = 0.0f;
}

void Stamina::Update(bool isRunning, float deltaTime)
{
	if (isRunning)
	{
		// 走っている間は減って、回復の待ち時間をやり直す
		value_ -= MAX_VALUE / RUN_TIME_SEC * deltaTime;
		delayTimer_ = RECOVER_DELAY_SEC;

		if (value_ <= MIN_VALUE)
		{
			value_ = MIN_VALUE;
			isExhausted_ = true;
		}
		return;
	}

	// 待ち時間が終わるまでは、回復しない
	if (delayTimer_ > 0.0f)
	{
		delayTimer_ -= deltaTime;
		return;
	}

	// 回復する
	value_ += MAX_VALUE / RECOVER_TIME_SEC * deltaTime;
	if (value_ >= MAX_VALUE)
	{
		value_ = MAX_VALUE;
	}

	// 走れなかったときは、ある程度たまったら、また走れるようにする
	if (isExhausted_ && value_ >= MAX_VALUE * RESTART_RATE)
	{
		isExhausted_ = false;
	}
}

bool Stamina::CanRun(void) const
{
	return !isExhausted_;
}

float Stamina::GetRate(void) const
{
	return value_ / MAX_VALUE;
}

void Stamina::Draw(void) const
{
	// 背景の上に、残りの割合だけ重ねる(走れないときは赤)
	DrawBox(BAR_X, BAR_Y, BAR_X + BAR_W, BAR_Y + BAR_H, BAR_BACK_COLOR, TRUE);
	int fillW_ = static_cast<int>(BAR_W * GetRate());
	unsigned int color_ = isExhausted_ ? BAR_EXHAUST_COLOR : BAR_COLOR;
	DrawBox(BAR_X, BAR_Y, BAR_X + fillW_, BAR_Y + BAR_H, color_, TRUE);
}