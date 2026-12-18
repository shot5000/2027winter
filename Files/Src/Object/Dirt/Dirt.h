#pragma once
#include <DxLib.h>

class Dirt
{

public:

	// 汚れの半径
	static constexpr float DEFAULT_RADIUS = 50.0f;

	// 球体の分割数
	static constexpr int SPHERE_DIV_NUM = 16;

	// 球体の色
	static constexpr unsigned int DIFFUSE_COLOR = 0x606060;
	static constexpr unsigned int SPECULAR_COLOR = 0x606060;

	// 描画する高さのずれ(床と重なって、ちらつくときに、少し浮かせる)
	static constexpr float DRAW_OFFSET_Y = 1.0f;

	// 四角形を、三角形2枚で描く
	static constexpr int POLYGON_NUM = 2;
	static constexpr int VERTEX_NUM = 6;

	// 画像の座標の、最小と最大
	static constexpr float UV_MIN = 0.0f;
	static constexpr float UV_MAX = 1.0f;

	// 頂点の色(白で、透明にしない)
	static constexpr int COLOR_MAX = 255;
	static constexpr int COLOR_MIN = 0;

	// コンストラクタ(置く座標を受け取る)
	Dirt(const VECTOR& pos);

	// デストラクタ
	~Dirt(void);

	// 描画
	void Draw(void);

	// 線と当たっているか
	bool IsHitLine(const VECTOR& start, const VECTOR& end) const;

	// 指定した座標からの距離
	float GetDistance(const VECTOR& from) const;

	// 座標の取得
	const VECTOR& GetPos(void) const;

private:

	// 座標
	VECTOR pos_;

	// 半径
	float radius_;

	// 頂点を1つ作る(真上を向いた面)
	static VERTEX3D MakeVertex(const VECTOR& pos, float u, float v);

};