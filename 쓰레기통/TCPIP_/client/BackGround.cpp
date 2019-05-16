#include "stdafx.h"
#include "BackGround.h"


BackGround::BackGround()
{
}


BackGround::~BackGround()
{
}

void BackGround::Awake()
{
	SetTexture("Source/back.png", D3DXVECTOR2(1280,720));
	texture.camera_on = false;
	texture.color = D3DXCOLOR(1, 1, 1, 0.);
	texture_layer = -100;
}

void BackGround::Update()
{
}

void BackGround::Render()
{
	DrawSelf();
}
