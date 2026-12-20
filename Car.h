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
	
	//車両番号を設定
	//引数：設定する車両番号
	void SetcarNumber(int num);

	//車両番号を取得
	//戻り値：車両番号
	int GetCarNumber() { return carNumber_; };

	//接触判定
	void OnCollision(GameObject* pTarget) override;
	
private:
	int hModel_;
private:
	//NPC車両の操舵処理を更新
	void UpdateSteering();

	//NPC車両の加減速処理を更新
	void UpdateAcceleration();
	
private:
	bool isHitExplosion_;
	GameObject* hitTarget_;
	int carNumber_;
};