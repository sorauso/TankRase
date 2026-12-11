#include "Car.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Debug.h"
#include "Engine/Camera.h"
#include "Engine/SphereCollider.h"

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
    AddCollider(collision);

	const float rot = ((rand() % 50) + 10) * 0.001f;
	const float AC = ((rand() % 15) + 1) * 0.001f;
	const float DEC = ((rand() % 15) + 1) * 0.001f;
	const float AC_MAX = ((rand() % 1500) + 3500) * 0.001f;
	const float B_MAX = ((rand() % 500) + 500) * 0.001f;
	const float VW = ((rand() % 500) + 500) * 0.001f;
	settings_ = VehicleSettings(rot, AC, DEC, AC_MAX,B_MAX,VW);

	const float sPosX = (rand() % 40) + 200;
	const float sPosZ = (rand() % 40) + 200;
	transform_.position_ = XMFLOAT3(-sPosX, 0, sPosZ);
	transform_.scale_ = XMFLOAT3(0.5f, 0.5f, 0.5f);

	local_velocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	yaw_speed_ = 0;

	isHitExplosion = false;

	hit_target_ = nullptr;


	gravity = 9.8f;
	verticalVelocity = 0.0f;
	verticalVelocityMax = 40.0f;


	Ground* pGround = (Ground*)FindObject("Ground");    //ステージオブジェクトを探す
	int hGroundModel = pGround->GetModelHundle();    //モデル番号を取得
	RayCastData data1;
	XMFLOAT3 startPos;
	startPos = transform_.position_;
	startPos.y = 0;
	data1.start = startPos;           //レイの発射位置
	data1.dir = XMFLOAT3(0, -1, 0);    //レイの方向
	Model::BVHRayCast(hGroundModel, &data1); //レイを発射
	transform_.position_.y = 0 - data1.dist;
}

void Car::Update()
{
	XMFLOAT3 oldPostion = transform_.position_;

	UpdateSteering();
	UpdateAcceleration();
	if (hit_target_ != nullptr)
	{
		if (isHitExplosion)
		{
			XMFLOAT3 tPosF3 = hit_target_->GetPosition();
			tPosF3.y = tPosF3.y - 10;
			XMVECTOR tPosVC = XMLoadFloat3(&tPosF3);
			XMVECTOR myPosVC = XMLoadFloat3(&transform_.position_);
			XMVECTOR vecT = myPosVC - tPosVC;
			vecT = XMVector3Normalize(vecT);
			myPosVC = vecT * EXPLOSION_KNOCKBACK_FORCE * Timer::GetDeltaTime();
			myPosVC *= 0.1f;
			local_velocity_ += myPosVC;
		}
	}
	transform_.position_ = CalculateNextPosition(transform_, local_velocity_);

	UpdateGroundAlignment(transform_,local_velocity_);
	isHitExplosion = false;
}

void Car::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Car::Release()
{
}

void Car::Setcar_number_(int num)
{
	car_number_ = num;
}

void Car::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Bullet")
	{
		hit_target_ = pTarget;
		isHitExplosion = true;
		return;
	}
	if (pTarget->GetObjectName() == "LandMark")
	{
		return;
	}
	CalculateSlideVector(pTarget, transform_, local_velocity_,settings_.VEHICLE_WEIGHT);
}

void Car::UpdateSteering()
{
	if (GetLandmarkdirection() < -STAET_ANGLE)
	{
		if (yaw_speed_ > -MAX_ANGLE)
		{
			yaw_speed_ -= settings_.rotSpeed;
		}
	}
	else if (GetLandmarkdirection() > STAET_ANGLE)
	{
		if (yaw_speed_ < MAX_ANGLE)
		{
			yaw_speed_ += settings_.rotSpeed;
		}
	}
	else
	{
		if (yaw_speed_ > 0.01f)
		{
			yaw_speed_ -= settings_.rotSpeed;
		}
		else if (yaw_speed_ < -0.01f)
		{
			yaw_speed_ += settings_.rotSpeed;
		}
		else
		{
			yaw_speed_ = 0.0f;
		}
	}
	transform_.rotate_.y += yaw_speed_;
}

void Car::UpdateAcceleration()
{
	XMFLOAT3 local_velocity_f;
	XMStoreFloat3(&local_velocity_f, local_velocity_);
	if (!isHitExplosion)
	{
		if (local_velocity_f.z < settings_.ACCELERTION_MAX)
		{
			local_velocity_ += XMVectorSet(0.0f, 0.0f, settings_.ACCELERATION, 0.0f);
		}
	}
	else
	{
		local_velocity_ -= XMVectorSet(0.0f, 0.0f, settings_.DECELERATION, 0.0f);
	}
	XMStoreFloat3(&local_velocity_f, local_velocity_);
	if (local_velocity_f.x > 0.01f)
	{
		local_velocity_ -= XMVectorSet(settings_.DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	else if (local_velocity_f.x < -0.01f)
	{
		local_velocity_ += XMVectorSet(settings_.DECELERATION, 0.0f, 0.0f, 0.0f);
	}
}