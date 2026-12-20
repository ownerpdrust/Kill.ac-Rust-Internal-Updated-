#pragma once
class Texture2D;
class BasePlayer;


class Sprite
{
public:
	Texture2D* GetTexture();
	Rect GetRect();
};
class Phrase
{
public:

	UnityString* Translated();
};
class ItemDefinition
{
public:
	//OFFSET_FIELD2("ItemDefinition", "category", "", category, int);

	ItemDefinition() {};

	UnityString* GetDisplayName();
	int category();

	unsigned int itemid();

	Sprite* GetIconSprite(int lol);
};


class HeldEntity : public BaseEntity {
public:
	ItemDefinition* GetOwnerItemDefinition();
	BasePlayer* GetOwnerPlayer();
};