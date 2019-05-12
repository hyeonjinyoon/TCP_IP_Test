#include "stdafx.h"
#include "Player2.h"

Player2* Player2::me = nullptr;

Player2::Player2()
{
}


Player2::~Player2()
{
}

void Player2::Awake()
{
	me = this;
	SetTexture("Source/player.png", D3DXVECTOR2(100, 100));
	texture.color = D3DXCOLOR(1, 1, 1, 0.6);
	//SetCollider(D3DXVECTOR2(80, 80));
}