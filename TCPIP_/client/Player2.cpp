#include "stdafx.h"
#include "Player2.h"

Player2* Player2::me = nullptr;

Player2::Player2()
{
}


Player2::~Player2()
{
}
#include "NIckName.h"
void Player2::Render()
{
	
	if (real_hp == -1 || real_hp == 0)
	{

	}
	else
	{
		DrawSelf();

		GrapicManager::TextRender(name, position + D3DXVECTOR2(-40, 40), D3DXVECTOR2(0.6, 0.6));
		GrapicManager::TextRender(to_string(hp), position + D3DXVECTOR2(-10, -96), D3DXVECTOR2(0.7, 0.7));
		GrapicManager::TextRender(to_string(real_hp), position + D3DXVECTOR2(40, 0), D3DXVECTOR2(0.5, 0.5));
	}
	
}

void Player2::Awake()
{
	tag = 2;
	me = this;
	SetTexture("Source/player.png", D3DXVECTOR2(100, 100));
	texture.color = D3DXCOLOR(0, 1, 1, 0.6);
	SetCollider(D3DXVECTOR2(80, 80));
	collider.enable = false;
}

void Player2::Update()
{
	if (real_hp == -1 || real_hp == 0)
	{
		position = D3DXVECTOR2(550, -2000);
		return;
	}

	if (position.y > 900)
	{
		SoundManager::PlaySFX("Source/explode4.wav");
		Camera::scale = 1.5;
		hp = 0;
		position.x = 550;
		position.y = -2000;
		vspeed = 0;
		hspeed = 0;
	}
	if (key_y == 1)
	{
		if (!PlaceMeeting(D3DXVECTOR2(0, 30), 1 << 2))
		{
			position.y += 30;
		}
		else
		{
			while (!PlaceMeeting(D3DXVECTOR2(0, 1), 1 << 2))
			{
				position.y += 1;
			}
		}
	}
	else if (key_y == -1)
	{
		if (vspeed > 0)
		{
			vspeed = 1;
		}
	}

	/*if (position.y > 800)
	{
		destroy = true;
	}*/
	if (PlaceMeeting(D3DXVECTOR2(hspeed, 0), 1 << 2) != nullptr)
	{
		hspeed = 0;
	}
	else
	{
		position.x += hspeed;
	}

	vspeed += 0.7;

	if (PlaceMeeting(D3DXVECTOR2(0, vspeed), 1 << 2) != nullptr)
	{
		if (vspeed > 0)
		{
			while (PlaceMeeting(D3DXVECTOR2(0, 1), 1 << 2) == nullptr)
			{
				position.y++;
			}
		}
		vspeed = 0;
	}
	else
	{
		position.y += vspeed;
	}

	position.y = (int)position.y;

	if (key_x == 0)
	{
		if (abs(hspeed) > 1)
			hspeed -= hspeed / 20;
		else
			hspeed = 0;
	}
	else if (key_x == 1)
	{
		texture.scale.x = -1;
		if (hspeed < 10)
			hspeed += 2;
	}
	else if (key_x == -1)
	{
		texture.scale.x = 1;
		if (hspeed > -10)
			hspeed -= 2;
	}

	if (PlaceMeeting(D3DXVECTOR2(0, 30), 1 << 2) == nullptr)
	{
		texture.rotation -= 80;
	}
	else
	{
		texture.rotation = 0;
	}
}
