#include "Goal.h"
#include "Engine\Model.h"
#include "Engine/Input.h"
#include "Engine/ColliderManager.h"
#include "PlayScene.h"

#include "Ground.h"
#include "LandmarkMother.h"
#include "Car.h"

Goal::Goal(GameObject* parent)
	:GameObject(parent, "LandMark"), hModel_(-1)
{}

Goal::~Goal()
{

}

void Goal::Initialize()
{
	hModel_ = Model::Load("Enemy.fbx");
	move_ = XMFLOAT3(0, 0, 0);
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0, 0), 10.0f);
	ColliderManager::SetCollider(this, collision);

	transform_.scale_ = XMFLOAT3(10, 10, 10);
}

void Goal::Update()
{
	RotationGroud();
}

void Goal::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Goal::Release()
{
	ColliderManager::DeleteCollider(this);
}

void Goal::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "TankBody")
	{
		PlayScene* playScene = (PlayScene*)(this->GetParent()->GetParent());
		playScene->GameClear();
	}
	else
	{
		pTarget->KillMe();
	}
}

void Goal::RotationGroud()
{
	Ground* pGround = (Ground*)FindObject("Ground");    //ステージオブジェクトを探す
	GroundHit gGround = pGround->SampleSurface(transform_.position_, XMFLOAT3(0, -1, 0));


	// 戦車のY軸回転（ラジアン）
	float rotY = XMConvertToRadians(transform_.rotate_.y);

	// 地面の法線
	XMVECTOR normal = XMVector3Normalize(XMLoadFloat3(&gGround.normal));

	// 戦車の旋回を打ち消す回転行列
	XMMATRIX invRotY = XMMatrixRotationY(-rotY);

	// 法線を戦車のローカル座標系に変換
	XMVECTOR localNormal = XMVector3TransformNormal(normal, invRotY);

	XMFLOAT3 localN;
	XMStoreFloat3(&localN, localNormal);

	// ローカル座標の傾斜角度を求める
	transform_.rotate_.x = XMConvertToDegrees(atan2f(localN.z, localN.y));

	transform_.rotate_.z = XMConvertToDegrees(atan2f(-localN.x, localN.y));

	transform_.position_.y = 0 - gGround.dist;
}