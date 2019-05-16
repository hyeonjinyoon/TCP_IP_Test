#include "stdafx.h"
#include "Player.h"

Player* Player::me = nullptr;

Player::Player()
{
}


Player::~Player()
{
}
#include "NIckName.h"
void Player::Render()
{
	if (!(real_hp == -1 || real_hp == 0))
	{
		DrawSelf();
		GrapicManager::TextRender(NIckName::Get()->name, position + D3DXVECTOR2(-40, 40), D3DXVECTOR2(0.6, 0.6));
		GrapicManager::TextRender(to_string(hp), position + D3DXVECTOR2(-10, -96), D3DXVECTOR2(0.7, 0.7));
		GrapicManager::TextRender(to_string(real_hp), position + D3DXVECTOR2(40, 0), D3DXVECTOR2(0.5, 0.5));
	}
	
	//to_string(SceneManager::number) + "\n
}


void Player::Awake()
{
	tag = 1;
	me = this;
	SetTexture("Source/player.png",D3DXVECTOR2(100,100));
	SetCollider(D3DXVECTOR2(80,80));
	Camera::scale = 1.8;

	Camera::position = D3DXVECTOR2(550, -150);
}

void Player::Update()
{
	static int yi = 0;
	if (GetAsyncKeyState('R'))
	{
		if (yi <= 0)
		{
			Client c;
			c.id = 91;
			yi = 60;
			send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
		}
	}
	yi--;
	

	Camera::scale += (1.9 - Camera::scale) / 10;
	if (real_hp == -1 || real_hp == 0)
	{
		position = D3DXVECTOR2(550, -2000);
		Camera::position = D3DXVECTOR2(550, -150);
		return;
	}

	if (position.y > 1000)
	{
		SoundManager::PlaySFX("Source/explode4.wav");
		//Sleep(1000);
		hp = 0;
		position.x = 550;
		position.y = -2000;
		vspeed = 0;
		hspeed = 0;

		Camera::scale = 1.5;

		if (SceneManager::start_time == 0)
		{
			if (real_hp > 0)
				real_hp--;

			Client c;
			c.x = Player::me->position.x;
			c.y = Player::me->position.y;
			c.hspeed = Player::me->hspeed;
			c.vspeed = Player::me->vspeed;
			c.key_x = key_x;
			c.key_y = key_y;
			c.number = SceneManager::number;
			c.real_hp = real_hp;
			send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
		}
	}
	GetKey();
	Hspeed();
	Gravity();
	CameraMove();
	shot_delay--;
		
}

#include "Shot.h"

void Player::GetKey()
{
	
	if (SceneManager::window_active)
	{
		if (SceneManager::start_time == 0)
		{
			if (GetAsyncKeyState('A'))
			{
				if (shot_delay <= 0)
				{
					Camera::scale = 1.85;
					hspeed = 6;
					SoundManager::PlaySFX("Source/BOW.wav");
					Shot* s = (Shot*)ObjectManager::Instantiate<Shot>(position);
					s->dire = -1;
					s->is_player = true;
					shot_delay = 35;

					Client c;
					c.x = Player::me->position.x;
					c.y = Player::me->position.y;
					c.hspeed = Player::me->hspeed;
					c.vspeed = Player::me->vspeed;
					c.key_x = key_x;
					c.shot = -1;
					c.number = SceneManager::number;
					send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
				}
			}
			if (GetAsyncKeyState('D'))
			{
				if (shot_delay <= 0)
				{
					Camera::scale = 1.85;
					SoundManager::PlaySFX("Source/BOW.wav");
					hspeed = -6;
					Shot* s = (Shot*)ObjectManager::Instantiate<Shot>(position);
					s->dire = 1;
					s->is_player = true;
					shot_delay = 35;

					Client c;
					c.x = Player::me->position.x;
					c.y = Player::me->position.y;
					c.hspeed = Player::me->hspeed;
					c.vspeed = Player::me->vspeed;
					c.key_x = key_x;
					c.shot = 1;
					c.number = SceneManager::number;
					send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
				}
			}
		}


		if (GetAsyncKeyState(VK_LEFT))
		{
			texture.scale.x = 1;
			if (hspeed > -10)
				hspeed -= 2;

			if (key_x != -1)
			{
				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = -1;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}

			key_x = -1;
			
		}
		else if (GetAsyncKeyState(VK_RIGHT))
		{
			texture.scale.x = -1;
			if (hspeed < 10)
				hspeed += 2;

			if (key_x != 1)
			{
				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = 1;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}

			key_x = 1;
		}


		if (GetAsyncKeyState(VK_DOWN) || GetAsyncKeyState('S'))
		{
			if (key_y != 1)
			{
				key_y = 1;

				Client c;
				c.x = position.x;
				c.y = position.y;
				c.hspeed = hspeed;
				c.vspeed = vspeed;
				c.key_x = key_x;
				c.key_y = key_y;
				c.shot = 0;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}
			
			if (!PlaceMeeting(D3DXVECTOR2(0, 30),1 << 2))
			{
				position.y += 30;
			}
			else
			{
				while (!PlaceMeeting(D3DXVECTOR2(0, 1),1 << 2))
				{
					position.y += 1;
				}
			}
		}
		else if (GetAsyncKeyState('W'))
		{
			/*if (vspeed > 0)
			{
				vspeed = 1;
			}

			if (key_y != -1)
			{
				key_y = -1;

				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = key_x;
				c.key_y = key_y;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}*/
		}
		else
		{
			if (key_y != 0)
			{
				key_y = 0;

				Client c;
				c.x = position.x;
				c.y = position.y;
				c.hspeed = hspeed;
				c.vspeed = vspeed;
				c.key_x = key_x;
				c.key_y = key_y;
				c.shot = 0;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}
		}

		if (!GetAsyncKeyState(VK_LEFT))
		if (!GetAsyncKeyState(VK_RIGHT))
		{
			if (key_x != 0)
			{
				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = 0;
				c.shot = 0;
				c.number = SceneManager::number;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}
			key_x = 0;
		}
		
		if (!GetAsyncKeyState(VK_DOWN))
		if (GetAsyncKeyState(VK_UP))
		{
			if (PlaceMeeting(D3DXVECTOR2(0, 20),1 << 2))
			{
				//SoundManager::PlaySFX("Source/jump.wav");
				double_jump = 1;
				
				vspeed = -20;
				position.y -= 21;

				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = Player::me->key_x;
				c.number = SceneManager::number;
				c.shot = 0;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}
			if (vspeed > -5 && double_jump == 1)
			{
				double_jump = 0;
				vspeed = -20;
				//SoundManager::PlaySFX("Source/step_3.wav");

				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = Player::me->key_x;
				c.number = SceneManager::number;
				c.shot = 0;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);
			}
			
		}
	}
}

void Player::Hspeed()
{
	if (PlaceMeeting(D3DXVECTOR2(hspeed, 0), 1 << 2) != nullptr)
	{
		hspeed = 0;
	}
	else
	{
		position.x += hspeed;
	}

	//°¨¼Ó
	if (key_x == 0)
	{
		if (abs(hspeed) > 1)
			hspeed -= hspeed / 20;
		else
			hspeed = 0;
	}
			
}

void Player::Gravity()
{
	vspeed += 0.7;

	if (PlaceMeeting(D3DXVECTOR2(0, vspeed),1<<2) != nullptr)
	{
		if (vspeed > 0)
		{
			double_jump = 1;

			while (PlaceMeeting(D3DXVECTOR2(0, 1), 1 << 2) == nullptr)
			{
				position.y ++;
			}
		}

		vspeed = 0;
	}
	else
	{
		position.y += vspeed;
	}

	position.y = (int)position.y;

	if (PlaceMeeting(D3DXVECTOR2(0, 30), 1 << 2) == nullptr)
	{
		texture.rotation -= 80;
	}
	else
	{
		texture.rotation = 0;
	}
}

void Player::CameraMove()
{
	Camera::position += (position - Camera::position) / 30;
	if (Camera::position.x < 300)
		Camera::position.x = 300;

	if (Camera::position.x > 800)
		Camera::position.x = 800;

	
}

