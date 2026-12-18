#include <DxLib.h>
#include "Manager/InputManager.h"
#include "Manager/ResourceManager.h"
#include "Manager/SceneManager.h"
#include "Manager/ParamManager.h"
#include "Manager/Audio/AudioManager.h"
#include "Application.h"

Application* Application::instance_ = nullptr;

const std::string Application::PATH_MODEL = "Data/Model/";
const std::string Application::PATH_IMAGE = "Data/Image/";
const std::string Application::PATH_BGM = "Data/Audio/Music/";
const std::string Application::PATH_SE = "Data/Audio/SE/";

void Application::CreateInstance(void)
{
	if (instance_ == nullptr)
	{
		instance_ = new Application();
	}
	instance_->Init();
}

Application& Application::GetInstance(void)
{
	return *instance_;
}

void Application::Init(void)
{

	// アプリケーションの初期設定
	SetWindowText("3DWorld");

	// ウィンドウサイズ
	SetGraphMode(SCREEN_SIZE_X, SCREEN_SIZE_Y, 32);
	ChangeWindowMode(true);

	// DxLibの初期化
	SetUseDirect3DVersion(DX_DIRECT3D_11);
	isInitFail_ = false;
	if (DxLib_Init() == -1)
	{
		isInitFail_ = true;
		return;
	}

	// 乱数のシード値を設定する
	DATEDATA date;

	// 現在時刻を取得する
	GetDateTime(&date);

	// 乱数の初期値を設定する
	// 設定する数値によって、ランダムの出方が変わる
	SRand(date.Year + date.Mon + date.Day + date.Hour + date.Min + date.Sec);

	// 入力制御初期化
	SetUseDirectInputFlag(true);
	InputManager::CreateInstance();

	// 性能データ(JSON)の管理初期化(敵やアイテムを作る前に、読み込んでおく)
	ParamManager::CreateInstance();
	ParamManager::GetInstance().Load();

	// リソース管理初期化(シーンが読み込みを始める前に作っておく)
	ResourceManager::CreateInstance();
	ResourceManager::GetInstance().Init();

	// 音の管理初期化(リソースの登録が終わった後に、音を読み込んで登録する)
	AudioManager::CreateInstance();
	AudioManager::GetInstance().RegisterAll();

	// シーン管理初期化
	SceneManager::CreateInstance();

	isExit_ = false;

}

void Application::Run(void)
{

	InputManager& inputManager = InputManager::GetInstance();
	SceneManager& sceneManager = SceneManager::GetInstance();

	// ゲームループ
	while (ProcessMessage() == 0 && !isExit_)
	{

		inputManager.Update();
		sceneManager.Update();

		sceneManager.Draw();

		ScreenFlip();

	}

}

void Application::Destroy(void)
{

	// シーン管理解放
	SceneManager::GetInstance().Destroy();

	// 音の管理解放(音のハンドルを持つリソースより先に消す)
	AudioManager::DeleteInstance();

	// リソース解放(シーンが消えたあとに、モデルなどを消す)
	ResourceManager::DeleteInstance();

	// 性能データの解放
	ParamManager::DeleteInstance();

	// 入力制御解放
	InputManager::GetInstance().Destroy();

	// DxLib終了
	if (DxLib_End() == -1)
	{
		isReleaseFail_ = true;
	}

	// インスタンスのメモリ解放
	delete instance_;

}

bool Application::IsInitFail(void) const
{
	return isInitFail_;
}

bool Application::IsReleaseFail(void) const
{
	return isReleaseFail_;
}

void Application::Exit(void)
{
	isExit_ = true;
}

Application::Application(void)
{
	isInitFail_ = false;
	isReleaseFail_ = false;
}