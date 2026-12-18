#include <DxLib.h>
#include "../Application.h"
#include "Resource.h"

Resource::Resource(TYPE type, const std::string& path)
{
	type_ = type;

	// 種類ごとの置き場所を、パスの前につなげる
	switch (type_)
	{
	case Resource::TYPE::MODEL:
		path_ = Application::PATH_MODEL + path;
		break;
	case Resource::TYPE::IMAGE:
		path_ = Application::PATH_IMAGE + path;
		break;
	}
}

Resource::Resource(TYPE type, const std::string& path, float volumeMult, bool playLoop)
{
	type_ = type;

	// BGMとSEで、置き場所が違う
	switch (type_)
	{
	case Resource::TYPE::MUSIC:
		path_ = Application::PATH_BGM + path;
		break;
	case Resource::TYPE::SE:
		path_ = Application::PATH_SE + path;
		break;
	}

	volumeMult_ = volumeMult;

	// ループするときはループ再生、しないときはバックグラウンドで1回だけ
	playType_ = playLoop ? DX_PLAYTYPE_LOOP : DX_PLAYTYPE_BACK;
}

Resource::~Resource(void)
{
}

void Resource::Load(void)
{
	switch (type_)
	{
	case Resource::TYPE::MODEL:
		handleId_ = MV1LoadModel(path_.c_str());
		break;
	case Resource::TYPE::IMAGE:
		handleId_ = LoadGraph(path_.c_str());
		break;
	case Resource::TYPE::MUSIC:
	case Resource::TYPE::SE:
		handleId_ = LoadSoundMem(path_.c_str());
		break;
	}
}

void Resource::Release(void)
{
	switch (type_)
	{
	case Resource::TYPE::MODEL:
		// 複製したモデルを消してから、元のモデルを消す
		for (int duplicateId_ : duplicateModelIds_)
		{
			MV1DeleteModel(duplicateId_);
		}
		duplicateModelIds_.clear();
		MV1DeleteModel(handleId_);
		break;
	case Resource::TYPE::IMAGE:
		DeleteGraph(handleId_);
		break;
	case Resource::TYPE::MUSIC:
	case Resource::TYPE::SE:
		DeleteSoundMem(handleId_);
		break;
	}

	// 読み込み直したときに、古いIDが残らないようにする
	handleId_ = INVALID_HANDLE;
}