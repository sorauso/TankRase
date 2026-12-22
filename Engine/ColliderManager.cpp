#include "ColliderManager.h"
#include <vector>
#include "Debug.h"
#include "global.h"

namespace
{
	std::vector<ColliderManager::ColliderData>	colliderList_;
}

void ColliderManager::Initialize()
{
	colliderList_.clear();
}

void ColliderManager::Update()
{
	int count = 0;
	for (auto i = colliderList_.begin(); i != colliderList_.end(); i++)
	{
		for (auto j = i + 1; j != colliderList_.end(); j++)
		{
			if ((i->colliderPointer_)->IsHit(j->colliderPointer_))
			{
				//当たった
				i->ownerPointer_->OnCollision(j->ownerPointer_);
				j->ownerPointer_->OnCollision(i->ownerPointer_);
			}
			count++;
		}
	}
	Debug::Log(count);
	Debug::Log("\n");
}


void ColliderManager::Draw()
{
	Direct3D::SetShader(Direct3D::SHADER_UNLIT);

	for (auto i = colliderList_.begin(); i != colliderList_.end(); i++)
	{
		XMFLOAT3 pos = i->ownerPointer_->GetWorldPosition();
		i->colliderPointer_->Draw(pos);
	}
	Direct3D::SetShader(Direct3D::SHADER_3D);
}
void ColliderManager::Releas()
{

}

int ColliderManager::SetCollider(GameObject* owner, Collider* collider)
{
	ColliderData pushData = ColliderData( owner , collider);
	collider->SetGameObject(owner);
	colliderList_.push_back(pushData);
	return 1;
}

int ColliderManager::DeleteCollider(GameObject* owner)
{
	for (auto i = colliderList_.begin(); i != colliderList_.end();)
	{
		if (i->ownerPointer_ == owner)
		{
			i = colliderList_.erase(i);
		}
		else
		{
			++i;
		}
	}
	return 1;
}
