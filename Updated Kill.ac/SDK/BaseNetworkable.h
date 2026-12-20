#pragma once
class PlayerItem;

class BaseNetworkable : public Component {
public:
	long long prefabID();
	PlayerItem* worldItem();
};