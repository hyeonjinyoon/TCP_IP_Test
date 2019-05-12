#pragma once
class SceneManager
{
public:
	SceneManager();
	~SceneManager();

	static bool window_active;
	static SOCKET listenSocket;
	static SOCKET linkSocket;
	static int number;

	static enum Scene
	{
		Main,InGame
	};

	static void LoadScene(Scene scene);
};
