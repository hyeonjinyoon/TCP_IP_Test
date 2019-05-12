#pragma once
class UIText : public GameObject
{
public:
	UIText();
	~UIText();

	string text = "";
	D3DXVECTOR2 scale = D3DXVECTOR2(1, 1);

	void SetText(string text, D3DXVECTOR2 scale)
	{
		this->text = text;
		this->scale = scale;
	};
	void Render();
};

