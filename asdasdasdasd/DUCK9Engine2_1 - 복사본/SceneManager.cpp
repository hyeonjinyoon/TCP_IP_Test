#include "stdafx.h"
#include "SceneManager.h"
#include "Player.h"
#include "Block.h"
#include "ASD.h"
#include "Text.h"
#include "UIText.h"
#include "Tank.h"
#include "UIImage.h"
#include "Player2.h"

bool SceneManager::window_active = false;

SceneManager::SceneManager()
{
}


SceneManager::~SceneManager()
{
}

void SceneManager::LoadScene(Scene scene)
{
	ObjectManager::Clear();

	switch (scene)
	{
	case Main:
		SoundManager::PlayBGM("Source/test.mp3");

		ObjectManager::Instantiate<UIImage>(D3DXVECTOR2(1200, 660))->texture_layer = 10; //드로우 우선순위 설정

		ObjectManager::Instantiate<Text>(D3DXVECTOR2(0, 300))->SetText("방향키 이동 WASD 카메라 조작\n씬이동 스페이스바", D3DXVECTOR2(0.5, 0.5));
		ObjectManager::Instantiate<UIText>(D3DXVECTOR2(15,0))->SetText("UI 텍스트 이렇게 쓰면됨", D3DXVECTOR2(0.4, 0.4));

		ObjectManager::Instantiate<Block>(D3DXVECTOR2(0, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(100, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(200, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(300, 100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(400, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(-100, 100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(0, -100));

		ObjectManager::Instantiate<Tank>()->position = D3DXVECTOR2(-500, -100);

		ObjectManager::Instantiate<Player>();
		ObjectManager::Instantiate<Player2>();

		ObjectManager::Instantiate<ASD>()->position = D3DXVECTOR2(200, -100);

		break;
	case InGame:
		ObjectManager::Instantiate<Text>(D3DXVECTOR2(0, -100))->SetText("여기는 게임씬", D3DXVECTOR2(0.5, 0.5));
		ObjectManager::Instantiate<ASD>();
		break;
	default:
		break;
	}
}
