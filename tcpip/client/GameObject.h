#pragma once
#include <string>

#include "BoxCollider.h"

class GameObject
{
public:
	GameObject();
	~GameObject();

	TextureInfo texture;
	D3DXVECTOR2 position = D3DXVECTOR2(0, 0);
	BoxCollider collider;
	int tag = 0;
	int layer = 1;
	int texture_layer = 0;
	bool destroy = false;


	virtual void Awake()
	{

	};
	virtual void Update()
	{

	};
	virtual void LateUpdate()
	{

	};
	virtual void Render()
	{
		DrawSelf();
	};

	void DrawSelf()
	{
		GrapicManager::TextureRender(texture, position);
	};

	/*template <class T>
	T* Instantiate(D3DXVECTOR2 position)
	{
		return ObjectManager::Instantiate<T>(position);
	}
*/
	GameObject* PlaceMeeting(D3DXVECTOR2 vector, int layer = 0);

	void SetTexture(string path, D3DXVECTOR2 texture_size);
	void SetCollider(D3DXVECTOR2 size, D3DXVECTOR2 center = D3DXVECTOR2(0, 0));

	bool operator < (const GameObject & other)
	{
		return texture_layer < other.texture_layer;
	}

};

