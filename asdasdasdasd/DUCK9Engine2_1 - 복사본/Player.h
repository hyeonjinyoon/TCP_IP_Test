#pragma once
class Player : public GameObject
{
public:
	Player();
	~Player();

	static Player* me;

	float vspeed = 0;
	float hspeed = 0;


	void Awake();
	void Update();

	void GetKey();
	void Hspeed();
	void Gravity();
	void CameraMove();
};

