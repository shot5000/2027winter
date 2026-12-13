#pragma once
#include <map>
#include "../ResourceManager.h"

// BGMとSEの再生と、音量を管理する
class AudioManager
{

public:

	// 登録した音のデータ
	struct SOUND_DATA
	{
		int handle_;
		Resource::TYPE type_;
		float volMult_;		// 音ごとの音量の倍率
		int playType_;		// 再生の仕方(ループなど)
		bool isBgmGroup_;	// BGMの音量で調整するか(BGMと風)
	};

	// 音のリソース番号の範囲(ResourceManager の BGM・SE の番号に合わせる)
	static constexpr int SOUND_ID_FIRST = 301;
	static constexpr int SOUND_ID_LAST = 499;

	// 音量の段階の数と、1段階あたりの音量
	static constexpr int MAX_VOLUME_LEVEL = 8;
	static constexpr float VOLUME_LEVEL_STEP = 1.0f / MAX_VOLUME_LEVEL;

	// 明示的にインスタンスを生成する
	static void CreateInstance(void);

	// インスタンスの取得
	static AudioManager& GetInstance(void);

	// インスタンスの破棄
	static void DeleteInstance(void);

	// 読み込み済みのリソースから、1つ登録する
	void Register(ResourceManager::SRC src);

	// 読み込み済みの音を、すべて登録する
	void RegisterAll(void);

	// 再生する(BGMは再生中なら何もしない)
	void Play(ResourceManager::SRC src, bool playFromTop = true);

	// 再生中の音を止める
	void Stop(ResourceManager::SRC src);

	// 再生中か
	bool IsPlaying(ResourceManager::SRC src) const;

	// 音量(0.0?1.0)
	float GetBGMVolume(void) const;
	void SetBGMVolume(float value);
	float GetSEVolume(void) const;
	void SetSEVolume(float value);

	// 音量の段階(0?MAX_VOLUME_LEVEL。設定画面用)
	int GetBGMVolumeLevel(void) const;
	void SetBGMVolumeLevel(int level);
	int GetSEVolumeLevel(void) const;
	void SetSEVolumeLevel(int level);

	// 音量を、初期の音量に戻す
	void ResetVolume(void);

private:

	// DxLibの音量の最大値
	static constexpr float MAX_DX_VOLUME = 255.0f;

	// 音量の範囲
	static constexpr float MIN_VOLUME = 0.0f;
	static constexpr float MAX_VOLUME = 1.0f;

	// 起動したときの音量(音量の段階の真ん中)
	static constexpr float DEFAULT_VOLUME = 0.5f;

	// 静的インスタンス
	static AudioManager* instance_;

	// 登録した音
	std::map<ResourceManager::SRC, SOUND_DATA> soundMap_;

	// 設定している音量
	float volumeBGM_;
	float volumeSE_;

	// 外から生成・コピーできないようにする
	AudioManager(void);
	~AudioManager(void);
	AudioManager(const AudioManager&) = delete;
	AudioManager& operator=(const AudioManager&) = delete;

	// 設定音量と音ごとの倍率から、DxLibの音量(0?255)を求める
	int ToDxVolume(float volume, float volMult) const;

	// 登録済みの音に、今の音量を反映する
	void ApplyBGMVolume(void);
	void ApplySEVolume(void);

	// 音量と段階の変換
	int ValueToLevel(float value) const;
	float LevelToValue(int level) const;

};