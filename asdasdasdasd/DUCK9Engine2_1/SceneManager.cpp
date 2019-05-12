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
#include <time.h>
#include "BackGround.h"

bool SceneManager::window_active = false;
SOCKET SceneManager::listenSocket;
SOCKET SceneManager::linkSocket;
int SceneManager::number = 0;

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
		SoundManager::PlayBGM("Source/sans.mp3");

		//ObjectManager::Instantiate<UIImage>(D3DXVECTOR2(1200, 660))->texture_layer = 10; //드로우 우선순위 설정
		//ObjectManager::Instantiate<BackGround>(D3DXVECTOR2(1280/2,720/2));
		ObjectManager::Instantiate<Text>(D3DXVECTOR2(480, 100))->SetText("←↑→↓ 이동 \n A,D 공격", D3DXVECTOR2(0.5, 0.5));
		ObjectManager::Instantiate<UIText>(D3DXVECTOR2(15,0))->SetText("앙 기모띠", D3DXVECTOR2(0.4, 0.4));

		/*ObjectManager::Instantiate<Block>(D3DXVECTOR2(0, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(100, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(200, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(300, 200));*/

		ObjectManager::Instantiate<Block>(D3DXVECTOR2(400, -200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(500, -200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(600, -200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(700, -200));

		ObjectManager::Instantiate<Block>(D3DXVECTOR2(900, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1000, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(800, 200));




		ObjectManager::Instantiate<Block>(D3DXVECTOR2(300, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(200, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(100, 200));
		/*ObjectManager::Instantiate<Block>(D3DXVECTOR2(800, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(900, 200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1000,200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1100, 200));*/

		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1100, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1200, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1300, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(1400, -100));
		//ObjectManager::Instantiate<Block>(D3DXVECTOR2(1300, -400));


		ObjectManager::Instantiate<Block>(D3DXVECTOR2(0, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(-100, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(-200, -100));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(-300, -100));
		//ObjectManager::Instantiate<Block>(D3DXVECTOR2(-200, -400));
		/*ObjectManager::Instantiate<Block>(D3DXVECTOR2(600, -200));
		ObjectManager::Instantiate<Block>(D3DXVECTOR2(900, -200));*/

		//ObjectManager::Instantiate<Block>(D3DXVECTOR2(0, -100));

		//ObjectManager::Instantiate<Tank>()->position = D3DXVECTOR2(-500, -100);
		srand((unsigned int)time(0));
		ObjectManager::Instantiate<Player>(D3DXVECTOR2(550, -1000));
		//ObjectManager::Instantiate<Player2>(D3DXVECTOR2(200, 0));

		ObjectManager::Instantiate<ASD>()->position = D3DXVECTOR2(550, -500);

		break;
	case InGame:
		ObjectManager::Instantiate<Text>(D3DXVECTOR2(0, -100))->SetText("여기는 게임씬", D3DXVECTOR2(0.5, 0.5));
		ObjectManager::Instantiate<ASD>();
		break;
	default:
		break;
	}
}
