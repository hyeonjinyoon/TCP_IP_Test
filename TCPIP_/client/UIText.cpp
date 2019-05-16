#include "stdafx.h"
#include "UIText.h"
#include "Player.h"
#include "Player2.h"
UIText::UIText()
{
}


UIText::~UIText()
{
}
#include "NIckName.h"
void UIText::Render()
{
	int able_player = 1;
	int live_player = 0;
	bool restart = false;
	Player2* winner;
	for (Player2* player : NIckName::Get()->client_list)
	{
		if (!(player->hp == -100))
		{
			able_player++;

			if (player->real_hp != -1)
			if (player->real_hp != 0)
			{
				live_player++;
				winner = player;
			}
		}
	}

	if (!(Player::me->real_hp == 0 || Player::me->real_hp == -1))
	{
		live_player++;
	}
	/*printf("live player : %d \n", live_player);
	printf("able_player : %d \n", able_player);*/
	if (live_player == 1 && able_player >= 2)
		restart = true;

	
	if (restart == true)
	{
		if (!(Player::me->real_hp == 0 || Player::me->real_hp == -1))
		{
			GrapicManager::TextUIRender("우승ㅊㅋ\n경기가 종료되었습니다\n다시 시작은 R키를 눌러주세요", position, D3DXVECTOR2(0.7, 0.7));
		}
		else
		{
			GrapicManager::TextUIRender("우승 : " + (string)(winner->name) + "\n경기가 종료되었습니다\n다시 시작은 R키를 눌러주세요", position, D3DXVECTOR2(0.7, 0.7));
		}
	}
	else if (SceneManager::start_time == -1 || Player::me->real_hp == 0 || NIckName::Get()->client_list.size() == 0)
	{
		GrapicManager::TextUIRender("게임 대기중", position, D3DXVECTOR2(0.7, 0.7));
	}
	else if (SceneManager::start_time != 0)
	{
		GrapicManager::TextUIRender(to_string(SceneManager::start_time) + "초 후에 게임이 시작합니다", position, D3DXVECTOR2(0.7, 0.7));
	}
	else if (SceneManager::start_time == 0)
		GrapicManager::TextUIRender("남은 라이프 : "+to_string(Player::me->real_hp), position, D3DXVECTOR2(0.7,0.7));
}