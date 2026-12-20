#pragma once

class PatrolWeakSpot {
public:
	OFFSET_FIELD2("PatrolHelicopter/weakspot", "health", "", health, float);
	OFFSET_FIELD2("PatrolHelicopter/weakspot", "maxHealth", "", maxHealth, float);

	//float health();
	//float maxhealth();
};

class PatrolHelicopter {
public:
	OFFSET_FIELD(Offsets::Field::PatrolHelicopter_weakspots, weakspots, Array< PatrolWeakSpot*>*);

	//Array< PatrolWeakSpot*>* weakspots();
};

namespace DrawVehicle
{
	void Draw();
}