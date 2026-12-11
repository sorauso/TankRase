#include "Tank.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Debug.h"
#include "Engine/Camera.h"
#include "Engine/SphereCollider.h"
#include "Engine/Timer.h"

#include "Bullet.h"
#include "Ground.h"
#include "Landmark.h"

namespace
{


	const float BULLET_SPEED = 1.0f;
	const float rotSpeed = 0.05f;

	const float ACCELERATION = 0.01f;
	const float DECELERATION = 0.01f;
	const float ACCELERTION_MAX = 4.0f;
	const float BACK_ACCELERTION_MAX = 0.8f;
	const float ROTATE_ROTATION_Y_MAX_SPEED = 1.5f;
	const float CAMERA_PITH_ANGLE = 0.8f;
	const float BOOST_ANGLE = 4;
	const float BOOST_TIME = 1.0f;
	const float RELOAD_TIME = 5.0f;
	const float WEIGHT = 20;

	// 砲身の仰俯角の回転速度
	const float BARREL_ELEVATION_SPEED = 0.5f;

	// 最大仰角
	const float MAX_BARREL_ELEVATION_ANGLE = 20.0f;

	// 最大俯角
	const float MAX_BARREL_DEPRESSION_ANGLE = 10.0f;

	// 砲塔の旋回速度
	const float TURRET_ROTATION_SPEED = 0.5f;

	const float floatMAX_TURRET_TRAVERSE_ANGLE = 180;
}

TankBody::TankBody(GameObject* parent)
    :Vehicle(parent, "TankBody"), hModel_(-1)
{
}

TankBody::~TankBody()
{
}

void TankBody::Initialize()
{
    hModel_ = Model::Load("CrusaderV.fbx");
	//hModel_ = Model::Load("TankBody.fbx");
    assert(hModel_ >= 0);
   // Instantiate<TankHead>(this);
	transform_.position_ = XMFLOAT3(-220,0,220);
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0, 0), 2.0f);
	AddCollider(collision);
	gravity = 9.8f;
	verticalVelocity = 0.0f;
	verticalVelocityMax = 10.0f;
	transform_.scale_ = XMFLOAT3(0.02, 0.02, 0.02);
	turret_rotation_ = XMFLOAT3(0,0,0);
	local_velocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	yaw_speed_ = 0;
	settings_ = VehicleSettings(ROTATE_ROTATION_Y_MAX_SPEED, ACCELERATION, DECELERATION, ACCELERTION_MAX, BACK_ACCELERTION_MAX, WEIGHT);

	Ground* pGround = (Ground*)FindObject("Ground");    //ステージオブジェクトを探す
	int hGroundModel = pGround->GetModelHundle();    //モデル番号を取得
	RayCastData data1;
	XMFLOAT3 startPos;
	startPos = transform_.position_;
	startPos.y = 0;
	data1.start = startPos;           //レイの発射位置
	data1.dir = XMFLOAT3(0, -1, 0);    //レイの方向
	Model::RayCast(hGroundModel, &data1); //レイを発射
	transform_.position_.y = 0 - data1.dist;
}

void TankBody::Update()
{
	if (isReloading)
	{
		reloadTimer += Timer::GetDeltaTime();
		if (reloadTimer > RELOAD_TIME)
		{
			isReloading = false;
		}
	}
	else
	{
		reloadTimer = 0;
	}

	UpdateGroundAlignment(transform_,local_velocity_);

	UpdateTurret();

	UpdateCamera();

	UpdateMove();

	if (Input::IsKeyDown(DIK_SPACE))
	{
		if (!isReloading)
		{
			isReloading = true;
			Fire();
		}
	}

}

void TankBody::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void TankBody::Release()
{
}



void TankBody::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "LandMark")
	{
		return;
	}
	if (pTarget->GetObjectName() == "Bullet")
	{
		return;
	}
	CalculateSlideVector(pTarget, transform_, local_velocity_, WEIGHT);
}

void TankBody::UpdateCamera()
{
	const float pitch = XMConvertToRadians(turret_rotation_.x * CAMERA_PITH_ANGLE);
	const float yaw = XMConvertToRadians(transform_.rotate_.y + turret_rotation_.y);
	const float roll = XMConvertToRadians(turret_rotation_.z);
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMFLOAT3 camPos;
	XMFLOAT3 teagetPos;
	XMVECTOR vCam = { 0.0f,3.0f,-5.0f,0 };
	vCam = XMVector3TransformCoord(vCam, matRot);
	XMStoreFloat3(&camPos, vPos + vCam);
	Camera::SetPosition(camPos);
	XMVECTOR local_velocity_eaget = { 0.0f,1.0f,5.0f,0 };
	local_velocity_eaget = XMVector3TransformCoord(local_velocity_eaget, matRot);
	XMStoreFloat3(&teagetPos, vPos + local_velocity_eaget);
	Camera::SetTarget(teagetPos);
}

void TankBody::UpdateTurret()
{

	if (Input::IsKey(DIK_LEFT))
	{
		turret_rotation_.y -= TURRET_ROTATION_SPEED;
		if (turret_rotation_.y <= -floatMAX_TURRET_TRAVERSE_ANGLE)
		{
			turret_rotation_.y = -floatMAX_TURRET_TRAVERSE_ANGLE;
		}
	}
	else if (Input::IsKey(DIK_RIGHT))
	{
		turret_rotation_.y += TURRET_ROTATION_SPEED;
		if (turret_rotation_.y >= floatMAX_TURRET_TRAVERSE_ANGLE)
		{
			turret_rotation_.y = floatMAX_TURRET_TRAVERSE_ANGLE;
		}
	}
	else
	{
		if (turret_rotation_.y >= 0.1f)
		{
			turret_rotation_.y -= TURRET_ROTATION_SPEED;
		}
		else if (turret_rotation_.y <= -0.1f)
		{
			turret_rotation_.y += TURRET_ROTATION_SPEED;
		}
		else
		{
			turret_rotation_.y = 0.0;
		}
	}
	if (Input::IsKey(DIK_DOWN))
	{
		turret_rotation_.x -= BARREL_ELEVATION_SPEED;
		if (turret_rotation_.x <= -MAX_BARREL_ELEVATION_ANGLE)
		{
			turret_rotation_.x = -MAX_BARREL_ELEVATION_ANGLE;
		}
	}
	else if (Input::IsKey(DIK_UP))
	{
		turret_rotation_.x += BARREL_ELEVATION_SPEED;
		if (turret_rotation_.x >= MAX_BARREL_DEPRESSION_ANGLE)
		{
			turret_rotation_.x = MAX_BARREL_DEPRESSION_ANGLE;
		}
	}
	else
	{
		if (turret_rotation_.x >= 0.1f)
		{
			turret_rotation_.x -= BARREL_ELEVATION_SPEED;
		}
		else if (turret_rotation_.x <= -0.1f)
		{
			turret_rotation_.x += BARREL_ELEVATION_SPEED;
		}
		else
		{
			turret_rotation_.x = 0.0;
		}
	}
	Model::RotationBonePosition(hModel_, "Under", XMFLOAT3(turret_rotation_.x, 0, 0));
	Model::RotationBonePosition(hModel_, "Head", XMFLOAT3(0, turret_rotation_.y, 0));
}

void TankBody::Fire()
{
	XMFLOAT3 position = transform_.position_;
	XMFLOAT3 cannonTip = Model::GetBonePosition(hModel_, "Tip");
	XMFLOAT3 cannonTop = Model::GetBonePosition(hModel_, "Top");
	XMFLOAT3 cannonRoot = Model::GetBonePosition(hModel_, "Under");
	XMVECTOR vPosition = XMLoadFloat3(&position);
	XMVECTOR vCannonTip = XMLoadFloat3(&cannonTip);
	XMVECTOR vCannonTpo = XMLoadFloat3(&cannonTop);
	XMVECTOR vCannonRoot = XMLoadFloat3(&cannonRoot);
	XMVECTOR vMove = vCannonTpo - vCannonRoot;
	vMove = XMVector3Normalize(vMove);
	vMove = XMVectorScale(vMove, BULLET_SPEED);
	XMFLOAT3 fMove;
	XMStoreFloat3(&fMove, vMove);
	Bullet* pBullet = Instantiate<Bullet>(this->GetParent());
	pBullet->SetMoveVector(fMove);
	pBullet->SetPosition(cannonTip);
}

void TankBody::UpdateMove()
{
	
	if (Input::IsKey(DIK_A))
	{
		if (yaw_speed_ > -ROTATE_ROTATION_Y_MAX_SPEED)
		{
			yaw_speed_ -= rotSpeed;
		}
	}
	else if (Input::IsKey(DIK_D))
	{
		if (yaw_speed_ < ROTATE_ROTATION_Y_MAX_SPEED)
		{
			yaw_speed_ += rotSpeed;
		}
	}
	else
	{
		if (yaw_speed_ > 0.01f)
		{
			yaw_speed_ -= rotSpeed;
		}
		else if (yaw_speed_ < -0.01f)
		{
			yaw_speed_ += rotSpeed;
		}
		else
		{
			yaw_speed_ = 0.0f;
		}
	}
	transform_.rotate_.y += yaw_speed_;

	XMFLOAT3 local_velocity_f;
	XMStoreFloat3(&local_velocity_f, local_velocity_);

	if (Input::IsKey(DIK_W))
	{
		if (local_velocity_f.z < ACCELERTION_MAX)
		{
			local_velocity_ += XMVectorSet(0.0f, 0.0f, ACCELERATION, 0.0f);
		}
	}
	else if (Input::IsKey(DIK_S))
	{
		if (local_velocity_f.z > -BACK_ACCELERTION_MAX)
		{
			local_velocity_ -= XMVectorSet(0.0f, 0.0f, ACCELERATION, 0.0f);
		}
	}
	else
	{
		if (local_velocity_f.z > 0.01f)
		{
			local_velocity_ -= XMVectorSet(0.0f, 0.0f, DECELERATION, 0.0f);
		}
		else if (local_velocity_f.z < -0.01f)
		{
			local_velocity_ += XMVectorSet(0.0f, 0.0f, DECELERATION, 0.0f);
		}
		else
		{
			local_velocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
	XMStoreFloat3(&local_velocity_f, local_velocity_);
	if (local_velocity_f.x > 0.01f)
	{
		local_velocity_ -= XMVectorSet(DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	else if (local_velocity_f.x < -0.01f)
	{
		local_velocity_ += XMVectorSet(DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	if (Input::IsKey(DIK_LSHIFT))
	{
		if (!isBoost && !isReloading)
		{
			isBoost = true;
			isReloading = true;
		}
	}
	if (isBoost)
	{
		local_velocity_ += XMVectorSet(0.0f, 0.0f, ACCELERATION * BOOST_ANGLE, 0.0f);
		boostTimer += Timer::GetDeltaTime();
		if (boostTimer > BOOST_TIME)
		{
			isBoost = false;
			boostTimer = 0;
		}
	}
	else
	{
		XMStoreFloat3(&local_velocity_f, local_velocity_);
		if (local_velocity_f.z > ACCELERTION_MAX)
		{
			local_velocity_ -= XMVectorSet(0.0f, 0.0f, ACCELERATION * BOOST_ANGLE, 0.0f);
		}
	}

	transform_.position_ = CalculateNextPosition(transform_, local_velocity_);
}

