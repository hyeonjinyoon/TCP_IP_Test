#pragma once
class Player2 : public GameObject
{
public:
	Player2();
	~Player2();

	static Player2* me;

	void Awake();
};

