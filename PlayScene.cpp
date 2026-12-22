#include "PlayScene.h"
#include "Engine/Model.h"
#include "Engine/Input.h"
#include "Engine/Image.h"
#include "Engine/SceneManager.h"
#include "Tank.h"
#include "Ground.h"
#include "LandmarkMother.h"
#include "UI.h"
#include "Car.h"
#include "Engine/GameData.h"
#include "Obstacle.h"

namespace
{
	LandmarkMother* landmarkMother;
}

PlayScene::PlayScene(GameObject* parent)
	:GameObject(parent, "PlayScene"),hModel_(-1),counter_(0)
{
}

void PlayScene::Initialize()
{
	hModel_ = Image::Load("PLAY.png");
	assert(hModel_ >= 0);

	Instantiate<Ground>(this);
	Instantiate<TankBody>(this);
	landmarkMother = Instantiate<LandmarkMother>(this);
	Instantiate<UI>(this);
	for (int i = 0;i < 40;i++)
	{
		Car* car = Instantiate<Car>(this);
		car->SetcarNumber(i+1);
	}
	for (int i = 0;i < 50;i++)
	{
		Obstacle* ob = Instantiate<Obstacle>(this);
		ob->SetPosition(XMFLOAT3(-245 + rand() % (245 * 2), 0, -245 + rand() % (245 * 2)));
		ob->SetScale(XMFLOAT3(20.0f, 10, 20.0f));
	}

	for (int i = 0;i < 150;i++)
	{
		Obstacle* ob = Instantiate<Obstacle>(this);
		ob->SetPosition(XMFLOAT3(-245 + rand() % (245 * 2), 0, -245 + rand() % (245 * 2)));
		ob->SetScale(XMFLOAT3(2.0f, 50, 2.0f));
	}

}

void PlayScene::Update()
{
}

void PlayScene::Draw()
{
	transform_.position_ = { 0,0,0, };
	transform_.scale_ = { 1.0f,1.0f,1.0f };//画像の大きさの設定
	Image::SetTransform(hModel_, transform_);//画像の位置や向きの設定
	Image::Draw(hModel_);//画像の描画
}

void PlayScene::Release()
{
}

void PlayScene::GameClear()
{
	int pointMax = landmarkMother->GetPositionListMax();
	GameData* gameData = (GameData*)this->GetParent()->GetParent()->FindChildObject("GameData");

	for (int i = 0;i < pointMax;i ++ )
	{
		gameData->AddLandmarkOwner(landmarkMother->GetAcquisitionCarNunber(i));
	}
	
	SceneManager* sceneManager = (SceneManager*)(this->GetParent());
	sceneManager->ChangeScene(SCENE_ID_CLEAR);
}
