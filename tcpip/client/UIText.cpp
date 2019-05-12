#include "stdafx.h"
#include "UIText.h"
#include "Player.h"

UIText::UIText()
{
}


UIText::~UIText()
{
}

void UIText::Render()
{
	GrapicManager::TextUIRender("남은 라이프 : "+to_string(Player::me->real_hp), position, D3DXVECTOR2(0.7,0.7));
}