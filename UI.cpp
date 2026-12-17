#include "UI.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Image.h"


#include "Landmark.h"
#include "Engine/Camera.h"
#include "Tank.h"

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
	text_ = new Text();
	text_->Initialize();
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

	XMFLOAT3 targetF3 = Camera::GetTarget();
	targetF3.y = 0;
	XMVECTOR targetVC = XMLoadFloat3(&targetF3);

	XMVECTOR vecT = ldPosVC - tankPosVC;
	XMVECTOR rotVC = targetVC - tankPosVC;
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


	TankBody* pTank = (TankBody*)FindObject("TankBody");
	XMFLOAT3 tlv = pTank->GetLocalVelocity();
	float tankSpeed = XMVectorGetX(XMVector3Length(XMLoadFloat3(&tlv)));
	std::string retText;
	retText = "SPEED : ";
	tankSpeed *= 30;
	retText += std::to_string((int)tankSpeed);
	const char* cartext = retText.c_str();
	text_->Draw(20, 20, cartext);

	if (pTank->GetOnFire())
	{
		retText = "GO Fire";
	}
	else
	{
		retText = "Reroding now";
	}
	cartext = retText.c_str();
	text_->Draw(20, 50, cartext);
}

void UI::Release()
{
	//text_->Release();
}

void UI::OnCollision(GameObject* pTarget)
{
}
