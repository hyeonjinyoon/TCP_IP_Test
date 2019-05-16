#pragma once
class Player2 : public GameObject
{
public:
	Player2();
	~Player2();

	static Player2* me;
	int number = 0;

	D3DXVECTOR2 posi;
	int hp = 0;
	int real_hp = -1;

	int key_x = 0;
	int key_y = 0;

	char name[20] = { "" };

	float vspeed = 0;
	float hspeed = 0;

	void Awake();
	void Update();
	void Render();
};

