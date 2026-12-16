#include "UI.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Image.h"

#include "Landmark.h"
#include "Engine/Camera.h"

namespace
{
	const int MOVE_LIMIT = 40;
	const float POSITION_NUM = 0.02f;
}

UI::UI(GameObject* parent)
	:GameObject(parent, "UI"), hImage_(-1)
{
}

UI::~UI()
{
}

void UI::Initialize()
{
	hImage_ = Image::Load("cheacle.png");
	transform_.position_ = { 0,0.8f,0, };
}

void UI::Update()
{
	float dir;
	Landmark* pLDK = (Landmark*)FindObject("LandMark");
	XMFLOAT3 ldPosF3 = pLDK->GetPosition();
	ldPosF3.y = 0;
	XMVECTOR ldPosVC = XMLoadFloat3(&ldPosF3);
	XMFLOAT3 tankPosF3 = Camera::GetPosition();
	tankPosF3.y = 0;
	XMVECTOR tankPosVC = XMLoadFloat3(&tankPosF3);
	XMVECTOR vecT = ldPosVC - tankPosVC;
	float yaw = XMConvertToRadians(Camera::GetPosition().x);
	XMFLOAT3 rotF3 = XMFLOAT3(sinf(yaw), 0, cosf(yaw));
	XMVECTOR rotVC = XMLoadFloat3(&rotF3);
	rotVC = XMVector3Normalize(rotVC);
	vecT = XMVector3Normalize(vecT);
	float side = XMVectorGetY(XMVector3Cross(rotVC, vecT));
	float front = XMVectorGetX(XMVector3Dot(rotVC, vecT));
	dir = XMConvertToDegrees(atan2f(side, front));

	if (dir > MOVE_LIMIT) { dir = MOVE_LIMIT; }
	else if (dir < -MOVE_LIMIT) { dir = -MOVE_LIMIT; }
	transform_.position_.x = dir * POSITION_NUM;
}

void UI::Draw()
{
	Image::SetTransform(hImage_, transform_);//画像の位置や向きの設定
	Image::Draw(hImage_);//画像の描画
}

void UI::Release()
{
}

void UI::OnCollision(GameObject* pTarget)
{
}
