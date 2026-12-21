#include "Tank.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Debug.h"
#include "Engine/Camera.h"
#include "Engine/ColliderManager.h"
#include "Engine/Timer.h"

#include "Bullet.h"
#include "Ground.h"
#include "Landmark.h"

namespace
{


	const float BULLET_SPEED = 1.0f;
	const float ROT_SPEED = 0.05f;

	const float ACCELERATION = 0.01f;
	const float DECELERATION = 0.01f;
	const float ACCELERTION_MAX = 3.0f;
	const float BACK_ACCELERTION_MAX = 0.8f;
	const float ROTATE_ROTATION_Y_MAX_SPEED = 1.5f;
	const float CAMERA_PITH_ANGLE = 0.8f;
	const float BOOST_ANGLE = 4;
	const float BOOST_TIME = 1.0f;
	const float RELOAD_TIME = 3.0f;
	const float WEIGHT = 20;
	const float BARREL_ELEVATION_SPEED = 0.5f;
	const float MAX_BARREL_ELEVATION_ANGLE = 20.0f;
	const float MAX_BARREL_DEPRESSION_ANGLE = 10.0f;
	const float turretRotation_SPEED = 0.5f;
	const float floatMAX_TURRET_TRAVERSE_ANGLE = 180;
	const XMVECTOR CAMERA_OFFSET = {0.0f, 3.0f, -5.0f, 0};
	const XMVECTOR CAMERA_TARGET_OFFSET = { 0.0f,1.0f,5.0f,0 };
	const float MOUSE_SENSITIVITY = 0.2f;
	const float AIM_ANGLE_TOLERANCE = 0.5f;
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
	ColliderManager::SetCollider(this, collision);
	gravity_ = 9.8f;
	verticalVelocity_ = 0.0f;
	verticalVelocityMax_ = 10.0f;
	transform_.scale_ = XMFLOAT3(0.02, 0.02, 0.02);
	turretRotation_ = XMFLOAT3(0,0,0);
	mouceRotation_ = XMFLOAT3(0, 0, 0);
	localVelocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	yawSpeed_ = 0;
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
	if (isReloading_)
	{
		reloadTimer_ += Timer::GetDeltaTime();
		if (reloadTimer_ > RELOAD_TIME)
		{
			isReloading_ = false;
		}
	}
	else
	{
		reloadTimer_ = 0;
	}

	UpdateGroundAlignment(transform_,localVelocity_);

	UpdateTurret();

	UpdateCamera();

	UpdateMove();

	if (Input::IsMouseButtonDown(0))
	{
		if (!isReloading_)
		{
			isReloading_ = true;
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
	ColliderManager::DeleteCollider(this);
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
	CalculateSlideVector(pTarget, transform_, localVelocity_, WEIGHT);
}

void TankBody::UpdateCamera()
{
	const float pitch = XMConvertToRadians(mouceRotation_.x * CAMERA_PITH_ANGLE);
	const float yaw = XMConvertToRadians(transform_.rotate_.y + mouceRotation_.y);
	const float roll = XMConvertToRadians(mouceRotation_.z);
	XMMATRIX matRot = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMFLOAT3 camPos;
	XMFLOAT3 teagetPos;
	XMVECTOR vCam = CAMERA_OFFSET;
	vCam = XMVector3TransformCoord(vCam, matRot);
	XMStoreFloat3(&camPos, vPos + vCam);
	Camera::SetPosition(camPos);
	XMVECTOR localVelocity_eaget = CAMERA_TARGET_OFFSET;
	localVelocity_eaget = XMVector3TransformCoord(localVelocity_eaget, matRot);
	XMStoreFloat3(&teagetPos, vPos + localVelocity_eaget);
	Camera::SetTarget(teagetPos);
}

void TankBody::UpdateTurret()
{
	XMFLOAT3 mouseMove = Input::GetMouseMove();

	mouceRotation_.y += mouseMove.x * MOUSE_SENSITIVITY;
	mouceRotation_.x += mouseMove.y * MOUSE_SENSITIVITY;

	if (mouceRotation_.y <= turretRotation_.y - AIM_ANGLE_TOLERANCE)
	{
		turretRotation_.y -= turretRotation_SPEED;
	}
	else if (mouceRotation_.y >= turretRotation_.y + AIM_ANGLE_TOLERANCE)
	{
		turretRotation_.y += turretRotation_SPEED;
	}
	else
	{
		mouceRotation_.y = turretRotation_.y;
	}

	if (mouceRotation_.x <= turretRotation_.x - AIM_ANGLE_TOLERANCE)
	{
		turretRotation_.x -= BARREL_ELEVATION_SPEED;
		if (turretRotation_.x <= -MAX_BARREL_ELEVATION_ANGLE)
		{
			turretRotation_.x = -MAX_BARREL_ELEVATION_ANGLE;
		}
	}
	else if (mouceRotation_.x >= turretRotation_.x + AIM_ANGLE_TOLERANCE)
	{
		turretRotation_.x += BARREL_ELEVATION_SPEED;
		if (turretRotation_.x >= MAX_BARREL_DEPRESSION_ANGLE)
		{
			turretRotation_.x = MAX_BARREL_DEPRESSION_ANGLE;
		}
	}
	else
	{
		mouceRotation_.x = turretRotation_.x;
	}

	Model::RotationBonePosition(hModel_, "Under", XMFLOAT3(turretRotation_.x, 0, 0));
	Model::RotationBonePosition(hModel_, "Head", XMFLOAT3(0, turretRotation_.y, 0));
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
		if (yawSpeed_ > -ROTATE_ROTATION_Y_MAX_SPEED)
		{
			yawSpeed_ -= ROT_SPEED;
		}
	}
	else if (Input::IsKey(DIK_D))
	{
		if (yawSpeed_ < ROTATE_ROTATION_Y_MAX_SPEED)
		{
			yawSpeed_ += ROT_SPEED;
		}
	}
	else
	{
		if (yawSpeed_ > 0.01f)
		{
			yawSpeed_ -= ROT_SPEED;
		}
		else if (yawSpeed_ < -0.01f)
		{
			yawSpeed_ += ROT_SPEED;
		}
		else
		{
			yawSpeed_ = 0.0f;
		}
	}
	transform_.rotate_.y += yawSpeed_;

	XMFLOAT3 localVelocity_f;
	XMStoreFloat3(&localVelocity_f, localVelocity_);

	if (Input::IsKey(DIK_W))
	{
		if (localVelocity_f.z < ACCELERTION_MAX)
		{
			localVelocity_ += XMVectorSet(0.0f, 0.0f, ACCELERATION, 0.0f);
		}
	}
	else if (Input::IsKey(DIK_S))
	{
		if (localVelocity_f.z > -BACK_ACCELERTION_MAX)
		{
			localVelocity_ -= XMVectorSet(0.0f, 0.0f, ACCELERATION, 0.0f);
		}
	}
	else
	{
		if (localVelocity_f.z > 0.01f)
		{
			localVelocity_ -= XMVectorSet(0.0f, 0.0f, DECELERATION, 0.0f);
		}
		else if (localVelocity_f.z < -0.01f)
		{
			localVelocity_ += XMVectorSet(0.0f, 0.0f, DECELERATION, 0.0f);
		}
		else
		{
			localVelocity_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
	XMStoreFloat3(&localVelocity_f, localVelocity_);
	if (localVelocity_f.x > 0.01f)
	{
		localVelocity_ -= XMVectorSet(DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	else if (localVelocity_f.x < -0.01f)
	{
		localVelocity_ += XMVectorSet(DECELERATION, 0.0f, 0.0f, 0.0f);
	}
	if (Input::IsKey(DIK_LSHIFT))
	{
		if (!isBoost_ && !isReloading_)
		{
			//isBoost_ = true;
			//isReloading_ = true;
		}
	}
	if (isBoost_)
	{
		localVelocity_ += XMVectorSet(0.0f, 0.0f, ACCELERATION * BOOST_ANGLE, 0.0f);
		boostTimer_ += Timer::GetDeltaTime();
		if (boostTimer_ > BOOST_TIME)
		{
			isBoost_ = false;
			boostTimer_ = 0;
		}
	}
	else
	{
		XMStoreFloat3(&localVelocity_f, localVelocity_);
		if (localVelocity_f.z > ACCELERTION_MAX)
		{
			localVelocity_ -= XMVectorSet(0.0f, 0.0f, ACCELERATION * BOOST_ANGLE, 0.0f);
		}
	}

	transform_.position_ = CalculateNextPosition(transform_, localVelocity_);
}

