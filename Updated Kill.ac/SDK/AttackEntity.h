#pragma once

class AttackEntity : public BaseEntity {
public:
	float GetRepeatDelay();
	bool IsFullyDeployed();
	bool HasAttackCooldown();
	void StartAttackCooldown(float cooldown);
};