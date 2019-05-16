#include "stdafx.h"
#include "Shot.h"


Shot::Shot()
{
}


Shot::~Shot()
{
}

void Shot::Awake()
{
	SetTexture("Source/player.png", D3DXVECTOR2(100, 100));
	texture.scale = D3DXVECTOR2(1.3, 0.5);
	texture.color = D3DXCOLOR(1,1,1,0.8);
	SetCollider(D3DXVECTOR2(20, 20));
	collider.enable = false;
}
#include "Player.h"
#include "Player2.h"
void Shot::Update()
{
	GameObject* inst = PlaceMeeting(D3DXVECTOR2(0, 0),  1 );
	if (inst != nullptr)
	{
		if (is_player)
		{
			if (inst->tag == 2)
			{
				Camera::scale = 1.8;
				SoundManager::PlaySFX("Source/ang.wav");
				Player2* a = (Player2*)PlaceMeeting(D3DXVECTOR2(0, 0), 1);
				a->hp += 7;
				a->hspeed = a->hp * dire;
				destroy = true;
			}
			else 
			{
				if (inst->tag != 1)
				{
					destroy = true;
				}
			}
		}
		else
		{
			if (inst->tag == 1)
			{
				
				Camera::scale = 1.7;
				SoundManager::PlaySFX("Source/ang.wav");
				Player::me->hp += 7;
				Player::me->hspeed = Player::me->hp * dire;

				Client c;
				c.x = Player::me->position.x;
				c.y = Player::me->position.y;
				c.hspeed = Player::me->hspeed;
				c.vspeed = Player::me->vspeed;
				c.key_x = Player::me->key_x;
				c.number = SceneManager::number;
				c.hp = Player::me->hp;
				c.real_hp = Player::me->real_hp;
				send(SceneManager::linkSocket, (char*)& c, sizeof(c), 0);

				destroy = true;
			}
			else if (inst->tag == 2)
			{
				if (number != ((Player2*)inst)->number)
				{
					/*Camera::scale = 1.8;
					SoundManager::PlaySFX("Source/ang.wav");*/
					Player2* a = (Player2*)PlaceMeeting(D3DXVECTOR2(0, 0), 1);
					a->hp += 5;
					a->hspeed = a->hp * dire;
					destroy = true;
				}
			}
			else
			{
				if (inst->tag != 2)
				{
					destroy = true;
				}
			}
		}
	}
	
	collider.enable = false;

	


	position.x += dire * 40;
	t++;
	if (t > 200)
		destroy = true;
	/*if (position.y < -600)
	{
		destroy = true;
	}*/
}
