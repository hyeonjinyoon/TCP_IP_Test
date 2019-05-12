#include "stdafx.h"
#include "Player.h"

Player* Player::me = nullptr;

Player::Player()
{
}


Player::~Player()
{
}

void Player::Awake()
{
	me = this;
	SetTexture("Source/player.png",D3DXVECTOR2(100,100));
	SetCollider(D3DXVECTOR2(80,80));
}

void Player::Update()
{
	GetKey();
	Hspeed();
	Gravity();
	CameraMove();
}

void Player::GetKey()
{
	if (SceneManager::window_active)
	{
		if (GetAsyncKeyState(VK_SPACE))
		{
			//ObjectManager::Clear();
			SceneManager::LoadScene(SceneManager::InGame);
		}

		if (GetAsyncKeyState(VK_LEFT))
		{
			if (hspeed > -5)
				hspeed -= 0.5f;
		}

		if (GetAsyncKeyState(VK_RIGHT))
		{
			if (hspeed < 5)
				hspeed += 0.5f;
		}

		if (GetAsyncKeyState(VK_UP))
		{
			if (PlaceMeeting(D3DXVECTOR2(0, 10)))
			{
				SoundManager::PlaySFX("Source/Jump.wav");
				vspeed = -15;
			}
		}
	}
	

	

	if (GetAsyncKeyState('W'))
		Camera::scale -= Camera::scale * 0.02;
	if (GetAsyncKeyState('S'))
		Camera::scale += Camera::scale * 0.02;
	if (GetAsyncKeyState('D'))
		Camera::rotation += 5;
	if (GetAsyncKeyState('A'))
		Camera::rotation -= 5;
}

void Player::Hspeed()
{
	if (PlaceMeeting(D3DXVECTOR2(hspeed, 0)) != nullptr)
	{
		hspeed = 0;
	}
	else
	{
		position.x += hspeed;
	}

	//°¨¼Ó
	if (!GetAsyncKeyState(VK_LEFT))
		if (!GetAsyncKeyState(VK_RIGHT))
			if (hspeed != 0)
				hspeed -= hspeed / 20;
}

void Player::Gravity()
{
	vspeed += 0.5f;

	if (PlaceMeeting(D3DXVECTOR2(0, vspeed)) != nullptr)
	{
		vspeed = 0;
	}
	else
	{
		position.y += vspeed;
	}
}

void Player::CameraMove()
{
	Camera::position += (position - Camera::position) / 30;
}

