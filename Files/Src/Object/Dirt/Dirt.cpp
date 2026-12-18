#include "../../Manager/ResourceManager.h"
#include "Dirt.h"

Dirt::Dirt(const VECTOR& pos)
{
	pos_ = pos;
	radius_ = DEFAULT_RADIUS;
}

Dirt::~Dirt(void)
{
}

void Dirt::Draw(void)
{
	int handle_ = ResourceManager::GetInstance().Load(
		ResourceManager::SRC::DIRT).handleId_;
	ErrorLogFmtAdd("確認 Dirt handle:%d\n", handle_);

	//// 今は球体で代用
	//DrawSphere3D(pos_, radius_, SPHERE_DIV_NUM, DIFFUSE_COLOR, SPECULAR_COLOR, false);

	// 汚れの位置を中心に、半径の大きさの四角形を、床に平らに置く
	float y_ = pos_.y + DRAW_OFFSET_Y;
	VECTOR topLeft_ = VGet(pos_.x - radius_, y_, pos_.z + radius_);
	VECTOR topRight_ = VGet(pos_.x + radius_, y_, pos_.z + radius_);
	VECTOR bottomLeft_ = VGet(pos_.x - radius_, y_, pos_.z - radius_);
	VECTOR bottomRight_ = VGet(pos_.x + radius_, y_, pos_.z - radius_);

	VERTEX3D vertices_[VERTEX_NUM] = {
		MakeVertex(topLeft_, UV_MIN, UV_MIN),
		MakeVertex(topRight_, UV_MAX, UV_MIN),
		MakeVertex(bottomLeft_, UV_MIN, UV_MAX),
		MakeVertex(bottomLeft_, UV_MIN, UV_MAX),
		MakeVertex(topRight_, UV_MAX, UV_MIN),
		MakeVertex(bottomRight_, UV_MAX, UV_MAX),
	};

	// ライトを切って、裏面も描く設定にして、PNGの透明を使って描く
	int prevCulling_ = GetUseBackCulling();
	SetUseLighting(FALSE);
	SetUseBackCulling(DX_CULLING_NONE);

	DrawPolygon3D(vertices_, POLYGON_NUM, handle_, TRUE);

	// 設定を元に戻す
	SetUseBackCulling(prevCulling_);
	SetUseLighting(TRUE);
}

bool Dirt::IsHitLine(const VECTOR& start, const VECTOR& end) const
{
	return HitCheck_Line_Sphere(start, end, pos_, radius_) == TRUE;
}

float Dirt::GetDistance(const VECTOR& from) const
{
	return VSize(VSub(pos_, from));
}

const VECTOR& Dirt::GetPos(void) const
{
	return pos_;
}

VERTEX3D Dirt::MakeVertex(const VECTOR& pos, float u, float v)
{
	VERTEX3D vertex_ = {};
	vertex_.pos = pos;
	vertex_.norm = VGet(0.0f, 1.0f, 0.0f);
	vertex_.dif = GetColorU8(COLOR_MAX, COLOR_MAX, COLOR_MAX, COLOR_MAX);
	vertex_.spc = GetColorU8(COLOR_MIN, COLOR_MIN, COLOR_MIN, COLOR_MIN);
	vertex_.u = u;
	vertex_.v = v;
	return vertex_;
}