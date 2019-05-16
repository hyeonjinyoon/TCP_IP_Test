#pragma once
class Player : public GameObject
{
public:
	Player();
	~Player();

	static Player* me;

	float vspeed = 0;
	float hspeed = 0;

	int double_jump = 0;

	int key_x = 0;
	int key_y = 0;
	int shot_delay = 0;
	int hp = 0;

	int real_hp = -1;

	//char name[20];


	void Awake();
	void Update();

	void GetKey();
	void Hspeed();
	void Gravity();
	void CameraMove();
	void Render();
};

