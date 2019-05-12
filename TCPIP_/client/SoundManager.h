#pragma once
class SoundManager
{
public:
	SoundManager();
	~SoundManager();

	static void PlayBGM(std::string path)
	{
		std::string strTemp;

		mciSendString("close BGM", NULL, NULL, NULL);
		strTemp = "open " + path + " type mpegvideo alias BGM";
		mciSendString(strTemp.c_str(), NULL, NULL, NULL);
		mciSendString("play BGM notify repeat", NULL, NULL, NULL);
	}

	static void PlaySFX(std::string path)
	{
		PlaySound(path.c_str(), NULL, SND_ASYNC);
	}
};

