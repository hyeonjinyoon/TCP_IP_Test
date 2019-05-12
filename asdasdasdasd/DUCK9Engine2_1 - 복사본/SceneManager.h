#pragma once
class SceneManager
{
public:
	SceneManager();
	~SceneManager();

	static bool window_active;

	static enum Scene
	{
		Main,InGame
	};

	static void LoadScene(Scene scene);
};
