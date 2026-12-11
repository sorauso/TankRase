#pragma once
#include "Vehicle.h"
class Car :
	public Vehicle
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	Car(GameObject* parent);
	~Car();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
	
	void Setcar_number_(int num);
	int GetCarNumber() { return car_number_; };
	void OnCollision(GameObject* pTarget) override;
	
private:
	int hModel_;
private:

	void UpdateSteering();
	void UpdateAcceleration();
	
private:
	bool isHitExplosion;
	GameObject* hit_target_;
	int car_number_;
};