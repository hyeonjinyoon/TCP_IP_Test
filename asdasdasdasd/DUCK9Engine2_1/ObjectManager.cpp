#include "stdafx.h"
#include "ObjectManager.h"

list<GameObject*> ObjectManager::object_list = list<GameObject*>();
list<GameObject*> ObjectManager::collid_list = list<GameObject*>();

bool SortObject(const GameObject*  a, const GameObject*  b)
{
	return a->texture_layer < b->texture_layer;
};

ObjectManager::ObjectManager()
{
}


ObjectManager::~ObjectManager()
{
}




void ObjectManager::sort()
{
	object_list.sort(SortObject);
}

void ObjectManager::Update()
{
	list<GameObject*>::iterator it = object_list.begin();

	while (it != object_list.end())
	{
		GameObject * inst = it._Ptr->_Myval;

		if (inst->destroy)
		{
			collid_list.remove(inst);
			object_list.erase(it++);
			delete(inst);
			continue;
		}

		inst->Update();
		it++;
	}

	
}

void ObjectManager::LateUpdate()
{
	for (GameObject* inst : object_list)
	{
		inst->LateUpdate();
	}
}

void ObjectManager::Render()
{
	for (GameObject* inst : object_list)
	{
		inst->Render();
	}
}

void ObjectManager::Clear()
{
	for (GameObject* inst : object_list)
	{
		inst->destroy = true;
	}
}

GameObject * ObjectManager::CollidCheck(D3DXVECTOR2 collid, D3DXVECTOR2 position,int layer)
{
	for (GameObject* inst : collid_list)
	{
		if (inst->collider.enable == false)
			continue;

		if ((layer & inst->layer) == 0)
			continue;

		if (position.x < inst->position.x + inst->collider.size.x - inst->collider.size.x / 2)
			if (position.x + collid.x > inst->position.x - inst->collider.size.x / 2)
				if (position.y < inst->position.y + inst->collider.size.y - inst->collider.size.y / 2)
					if (position.y + collid.y > inst->position.y - inst->collider.size.y / 2)
					{
						return inst;
					}
	}
	return nullptr;
}
