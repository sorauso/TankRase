#include "Obstacle.h"
#include "Engine\Model.h"
#include "Engine/Input.h"
#include "Engine/ColliderManager.h"
#include "Ground.h"

Obstacle::Obstacle(GameObject* parent)
	:GameObject(parent, "Obstacle"), hModel_(-1)
{
}

Obstacle::~Obstacle()
{
}

void Obstacle::Initialize()
{
	hModel_ = Model::Load("Bullet.fbx");
	assert(hModel_ >= 0);

	initialUpdateCount_ = 0;
	onGround_ = false;

	for (int i = 0; i < 10; i++)
	{
		SphereCollider* collision = new SphereCollider(XMFLOAT3(i, 0, i), transform_.scale_.x * 0.6f);
		ColliderManager::SetCollider(this, collision);
	}
}

void Obstacle::Update()
{
	if (initialUpdateCount_ <= 3)
	{
		if (initialUpdateCount_ >= 3)
		{
			RotationGroud();
		}
		initialUpdateCount_++;
	}
}

void Obstacle::Draw()
{
	for (int i = 0; i < 10; i++)
	{
		Model::Draw(hModel_);
		XMFLOAT3 pos = transform_.position_;
		transform_.position_ = XMFLOAT3(pos.x + i, pos.y, pos.z + i);
		Model::SetTransform(hModel_, transform_);
		transform_.position_ = pos;
	}
}

void Obstacle::Release()
{
	ColliderManager::DeleteCollider(this);
}

void Obstacle::RotationGroud()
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
