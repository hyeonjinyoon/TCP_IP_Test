#include "stdafx.h"
#include "GameObject.h"


GameObject::GameObject()
{
}


GameObject::~GameObject()
{
}

GameObject * GameObject::PlaceMeeting(D3DXVECTOR2 vector,int layer)
{
	collider.enable = false;

	GameObject * inst = ObjectManager::CollidCheck(collider.size, position + vector - collider.size/2,layer);

	collider.enable = true;

	return inst;
}

void GameObject::SetTexture(string path, D3DXVECTOR2 texture_size)
{
	texture.texture = TextureManager::LoadTexture(path);
	texture.size = texture_size;
	texture.center = texture_size / 2;
}

void GameObject::SetCollider(D3DXVECTOR2 size, D3DXVECTOR2 center)
{
	collider.size = size;
	collider.center = center;

	ObjectManager::collid_list.push_back(this);
}