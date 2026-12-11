#include "Bullet.h"
#include "Engine\Model.h"
#include "Engine/Input.h"
#include "Engine/SphereCollider.h"
#include "Ground.h"
#include "Engine/Timer.h"

namespace
{
	const float DEREAT_POSITION = 700.0f;
	const float DESTROI_TIME = 0.2f;
	const float EXPLOSION_ENABLE_DELAY_FRAMES = 0.01f;
	const float GRAVITY = 0.005f;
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
	is_exploding_ = false;
	destroyTimer = 0;
	explosionEnableFrameTimer = 0;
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

	if (is_exploding_)
	{
		destroyTimer += Timer::GetDeltaTime();
		if (destroyTimer > DESTROI_TIME)
		{
			KillMe();
		}
		return;
	}
	if (explosionEnableFrameTimer >= EXPLOSION_ENABLE_DELAY_FRAMES)
	{
		if (OnProjectileImpact())
		{
			SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0, 0), 10.0f);
			AddCollider(collision);
			is_exploding_ = true;
		}
		explosionEnableFrameTimer = 0;
	}
	explosionEnableFrameTimer += Timer::GetDeltaTime();
}

void Bullet::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	if (is_exploding_)
	{
		Transform expTransform = transform_;
		expTransform.scale_ = XMFLOAT3(10,10,10);
		Model::SetTransform(hExplosionModel_, expTransform);
		Model::Draw(hExplosionModel_);
	}
}

void Bullet::Release()
{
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

	if (transform_.position_.y < 0 - gGround.dist && not is_exploding_)
	{
		return true;
	}
	return false;
}
