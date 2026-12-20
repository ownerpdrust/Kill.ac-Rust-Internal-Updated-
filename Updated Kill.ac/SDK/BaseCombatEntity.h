#pragma once

class BaseCombatEntity : public BaseEntity {
public:
	OFFSET_FIELD(Offsets::Field::BaseCombatEntity_lifestate, lifestate, BaseCombatEntityLifeState);

};