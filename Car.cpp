#include "Car.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Debug.h"
#include "Engine/Camera.h"
#include "Engine/ColliderManager.h"

#include "Ground.h"
#include "Landmark.h"
#include "Engine/Timer.h"

namespace
{
	const float EXPLOSION_KNOCKBACK_FORCE = 150;
	// 車との衝突時の反発力
	constexpr float CAR_COLLISION_REPULSION_FORCE = 0.02f;

	// 戦車との衝突時の反発力
	constexpr float TANK_COLLISION_REPULSION_FORCE = 0.02f;
	constexpr int STAET_ANGLE = 5;
	constexpr float MAX_ANGLE = 1.5f;

	constexpr int KNOCKBACK_VERTICAL_OFFSET = 10;
	constexpr float KNOCKBACK_SCALE = 0.1f;
}

Car::Car(GameObject* parent)
    :Vehicle(parent, "Car"), hModel_(-1)
{
}

Car::~Car()
{
}

void Car::Initialize()
{
    hModel_ = Model::Load("Car.fbx");
    assert(hModel_ >= 0);
    SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0, 0), 1.0f);
	ColliderManager::SetCollider(this, collision);

	const float rot = ((rand() % 50) + 10) * 0.001f;
	const float AC = ((rand() % 15) + 1) * 0.001f;
	const float DEC = ((rand() % 15) + 1) * 0.001f;
	const float AC_MAX = ((rand() % 1500) + 3000) * 0.001f;
	const float B_MAX = ((rand() % 500) + 500) * 0.001f;
	const float VW = ((rand() % 500) + 500) * 0.001f;
	settings_ = VehicleSettings(rot, AC, DEC, AC_MAX,B_MAX,VW);

	const float sPosX = (rand() % 40) + 200;
	const float sPosZ = (rand() % 40) + 200;
	transform_.position_ = XMFLOAT3(-sPosX, 0, sPosZ);
	transform_.scale_ = XMFLOAT3(0.5f, 0.5f, 0.5f);

	localVelocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	yawSpeed_ = 0;

	isHitExplosion_ = false;

	hitTarget_ = nullptr;


	gravity_ = 9.8f;
	verticalVelocity_ = 0.0f;
	verticalVelocityMax_ = 40.0f;


	UpdateGroundAlignment(transform_, localVelocity_);
}

void Car::Update()
{
	XMFLOAT3 oldPostion = transform_.position_;

	UpdateSteering();
	UpdateAcceleration();
	if (hitTarget_ != nullptr)
	{
		if (isHitExplosion_)
		{
			XMFLOAT3 tPosF3 = hitTarget_->GetPosition();
			tPosF3.y = tPosF3.y - KNOCKBACK_VERTICAL_OFFSET;
			XMVECTOR tPosVC = XMLoadFloat3(&tPosF3);
			XMVECTOR myPosVC = XMLoadFloat3(&transform_.position_);
			XMVECTOR vecT = myPosVC - tPosVC;
			vecT = XMVector3Normalize(vecT);
			myPosVC = vecT * EXPLOSION_KNOCKBACK_FORCE * Timer::GetDeltaTime();
			myPosVC *= KNOCKBACK_SCALE;
			localVelocity_ += myPosVC;
		}
	}
	transform_.position_ = CalculateNextPosition(transform_, localVelocity_);

	UpdateGroundAlignment(transform_,localVelocity_);
	isHitExplosion_ = false;
}

void Car::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Car::Release()
{
	ColliderManager::DeleteCollider(this);
}

void Car::SetcarNumber(int num)
{
	carNumber_ = num;
}

void Car::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Bullet")
	{
		hitTarget_ = pTarget;
		isHitExplosion_ = true;
		return;
	}
	if (pTarget->GetObjectName() == "LandMark")
	{
		return;
	}
	CalculateSlideVector(pTarget, transform_, localVelocity_,settings_.VEHICLE_WEIGHT);
}

void Car::UpdateSteering()
{
	if (isFlia_)
	{
		return;
	}

	if (GetLandmarkdirection() < -STAET_ANGLE)
	{
		if (yawSpeed_ > -MAX_ANGLE)
		{
			yawSpeed_ -= settings_.ROT_SPEED;
		}
	}
	else if (GetLandmarkdirection() > STAET_ANGLE)
	{
		if (yawSpeed_ < MAX_ANGLE)
		{
			yawSpeed_ += settings_.ROT_SPEED;
		}
	}
	else
	{
		if (yawSpeed_ > 0.01f)
		{
			yawSpeed_ -= settings_.ROT_SPEED;
		}
		else if (yawSpeed_ < -0.01f)
		{
			yawSpeed_ += settings_.ROT_SPEED;
		}
		else
		{
			yawSpeed_ = 0.0f;
		}
	}
	transform_.rotate_.y += yawSpeed_;
}

void Car::UpdateAcceleration()
{
	if (isFlia_)
	{
		return;
	}

	XMFLOAT3 localVelocity_f;
	XMStoreFloat3(&localVelocity_f, localVelocity_);
	if (!isHitExplosion_)
	{
		if (localVelocity_f.z < settings_.ACCELERTION_MAX)
		{
			localVelocity_ += XMVectorSet(0.0f, 0.0f, settings_.ACCELERATION, 0.0f);
		}
	}
	else
	{
		localVelocity_ -= XMVectorSet(0.0f, 0.0f, settings_.DECELERATION, 0.0f);
	}
	XMStoreFloat3(&localVelocity_f, localVelocity_);
	if (localVelocity_f.x > 0.01f)
	{
		localVelocity_ -= XMVectorSet(settings_.DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	else if (localVelocity_f.x < -0.01f)
	{
		localVelocity_ += XMVectorSet(settings_.DECELERATION, 0.0f, 0.0f, 0.0f);
	}
}