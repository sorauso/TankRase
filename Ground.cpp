#include "Ground.h"
#include "Engine/Model.h"

Ground::Ground(GameObject* parent)
	:GameObject(parent, "Ground"), hModel_(-1)
{
}

Ground::~Ground()
{
}

void Ground::Initialize()
{
	hModel_ = Model::Load("Ground.fbx");
	assert(hModel_ >= 0);
	transform_.scale_ = XMFLOAT3(10,10,10);
	Model::BuildBVH(hModel_);
	hFanModel_ = Model::Load("FanGround.fbx");
}

void Ground::Update()
{

}

void Ground::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);

	Transform fanTransform = Transform();
	XMFLOAT3 mPos = transform_.position_;
	fanTransform.scale_ = XMFLOAT3(10, 10, 10);
	fanTransform.position_ = XMFLOAT3(-500, 0, -500);
	fanTransform.rotate_ = XMFLOAT3(0, 180, 0);
	Model::SetTransform(hFanModel_, fanTransform);
	Model::Draw(hFanModel_);
}

void Ground::Release()
{
}

GroundHit Ground::SampleSurface(const XMFLOAT3& position, const XMFLOAT3& velocity)
{
	GroundHit ret;
    
	RayCastData data1;
	XMFLOAT3 startPos;
	startPos = position;
	startPos.y = 0;
	data1.start = startPos;   //レイの発射位置
	data1.dir = velocity;    //レイの方向
	Model::BVHRayCast(hModel_, &data1); //レイを発射

	ret.normal = data1.normalVector;
	ret.dist = data1.dist;
	ret.hit = false;
	if (ret.dist >= 0)
	{
		ret.hit = true;
	}

	return ret;
}
