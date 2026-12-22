#pragma once
#include "GameObject.h"

namespace ColliderManager
{
	struct ColliderData
	{
		GameObject* ownerPointer_;
		Collider* colliderPointer_;

		ColliderData(GameObject* owner, Collider* collier)
		{
			ownerPointer_ = owner;
			colliderPointer_ = collier;
		}
	};

	int SetCollider(GameObject* owner, Collider* collider);

	int DeleteCollider(GameObject* owner);

	void Initialize();
	void Update();
	void Draw();
	void Releas();
}