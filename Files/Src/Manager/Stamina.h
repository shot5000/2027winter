#pragma once

// 走るためのスタミナ
class Stamina
{

public:

	// スタミナの最大値と最小値(割合で扱う)
	static constexpr float MAX_VALUE = 1.0f;
	static constexpr float MIN_VALUE = 0.0f;

	// 満タンから、走り続けて0になるまでの時間(秒)
	static constexpr float RUN_TIME_SEC = 4.0f;

	// 0から満タンまで、回復する時間(秒)
	static constexpr float RECOVER_TIME_SEC = 6.0f;

	// 走るのをやめてから、回復が始まるまでの待ち時間(秒)
	static constexpr float RECOVER_DELAY_SEC = 0.0f;

	// 0になったあと、また走れるようになる割合
	static constexpr float RESTART_RATE = 0.35f;

	// 仮の表示(UIができるまで)：位置、大きさ、色
	static constexpr int BAR_X = 40;
	static constexpr int BAR_Y = 40;
	static constexpr int BAR_W = 200;
	static constexpr int BAR_H = 12;
	static constexpr unsigned int BAR_BACK_COLOR = 0x444444;
	static constexpr unsigned int BAR_COLOR = 0xffffff;
	static constexpr unsigned int BAR_EXHAUST_COLOR = 0xff4444;

	// コンストラクタ
	Stamina(void);

	// 初期化(満タンにする)
	void Init(void);

	// 更新(isRunning は、実際に走っているか)
	void Update(bool isRunning, float deltaTime);

	// 走れるか(0になってから、少し回復するまでは走れない)
	bool CanRun(void) const;

	// 残りの割合(0.0?1.0)
	float GetRate(void) const;

	// 仮の表示(UIができたら、置き換える)
	void Draw(void) const;

private:

	// スタミナの残り(0.0?1.0)
	float value_;

	// 0になって、走れない状態か
	bool isExhausted_;

	// 回復が始まるまでの、残りの待ち時間(秒)
	float delayTimer_;

};