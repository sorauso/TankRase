#include "Bullet.h"
#include "Engine\Model.h"
#include "Engine/Input.h"
#include "Engine/ColliderManager.h"
#include "Ground.h"
#include "Engine/Timer.h"

namespace
{
	const float DEREAT_POSITION = 700.0f;
	const float DESTROI_TIME = 0.2f;
	const float EXPLOSION_ENABLE_DELAY_FRAMES = 0.01f;
	const float GRAVITY = 0.005f;
	const float EXPLOSION_RADIUS = 10.0f;
	const float EXPLOSION_MODEL_SCALE = 10.0f;
}

Bullet::Bullet(GameObject* parent)
	:GameObject(parent, "Bullet"), hModel_(-1), hExplosionModel_(-1)
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
	hModel_ = Model::Load("Bullet.fbx");
	hExplosionModel_ = Model::Load("DebugCollision/SphereCollider.fbx");
	assert(hExplosionModel_ >= 0);
	move_ = XMFLOAT3(0, 0, 0);
	isExploding_ = false;
	destroyTimer_ = 0;
	explosionEnableFrameTimer_ = 0;
}

void Bullet::Update()
{

	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMVECTOR vMove = XMLoadFloat3(&move_);
	vMove -= XMVECTOR{ 0,GRAVITY,0,0 };
	vPos = vPos + vMove;
	XMStoreFloat3(&move_, vMove);
	XMStoreFloat3(&transform_.position_, vPos);
	if (transform_.position_.z > DEREAT_POSITION ||
		transform_.position_.z < -DEREAT_POSITION ||
		transform_.position_.x > DEREAT_POSITION ||
		transform_.position_.x < -DEREAT_POSITION ||
		transform_.position_.y < -DEREAT_POSITION)
	{
		KillMe();
	}

	if (isExploding_)
	{
		destroyTimer_ += Timer::GetDeltaTime();
		if (destroyTimer_ > DESTROI_TIME)
		{
			KillMe();
		}
		return;
	}
	if (explosionEnableFrameTimer_ >= EXPLOSION_ENABLE_DELAY_FRAMES)
	{
		if (OnProjectileImpact())
		{
			SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0, 0), EXPLOSION_RADIUS);
			ColliderManager::SetCollider(this, collision);
			isExploding_ = true;
		}
		explosionEnableFrameTimer_ = 0;
	}
	explosionEnableFrameTimer_ += Timer::GetDeltaTime();
}

void Bullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	if (isExploding_)
	{
		Transform expTransform = transform_;
		expTransform.scale_ = XMFLOAT3(EXPLOSION_MODEL_SCALE, EXPLOSION_MODEL_SCALE, EXPLOSION_MODEL_SCALE);
		Model::SetTransform(hExplosionModel_, expTransform);
		Model::Draw(hExplosionModel_);
	}
}

void Bullet::Release()
{
	ColliderManager::DeleteCollider(this);
}

void Bullet::SetMoveVector(XMFLOAT3 mv)
{
	move_ = mv;
}

void Bullet::OnCollision(GameObject* pTarget)
{
}

bool Bullet::OnProjectileImpact()
{
	Ground* pGround = (Ground*)FindObject("Ground");    //ステージオブジェクトを探す
	GroundHit gGround = pGround->SampleSurface(transform_.position_, XMFLOAT3(0, -1, 0));

	if (transform_.position_.y < 0 - gGround.dist && not isExploding_)
	{
		return true;
	}
	return false;
}
