#pragma once
#include "Player2.h"
class NIckName
{
public:
	NIckName();
	~NIckName();

	static NIckName* me;

	char name[20];
	list<Player2*> client_list;

	static NIckName* Get()
	{
		if (me == nullptr)
		{
			me = new NIckName();
		}
		return me;
	};

};

