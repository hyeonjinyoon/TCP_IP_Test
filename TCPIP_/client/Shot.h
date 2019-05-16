#pragma once
class Shot : public GameObject
{
public:
	Shot();
	~Shot();

	int dire = 0;
	int t = 0;
	bool is_player = false;
	int number = 0;

	void Awake();
	void Update();
};

