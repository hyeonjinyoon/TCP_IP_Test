#include "stdafx.h"
#include "Block.h"


Block::Block()
{
}


Block::~Block()
{
}

void Block::Awake()
{
	layer = 1 << 2;
	SetTexture("Source/block.png",D3DXVECTOR2(100, 100));
	SetCollider(D3DXVECTOR2(100, 100));
	texture.color = D3DCOLOR_ARGB(180, 255, 30, 0);
	//texture.color = D3DCOLOR_ARGB(180, 255, 30, 0);
	
}

void Block::Update()
{
}
