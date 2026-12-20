#pragma once
#include "Engine\GameObject.h"
class Landmark :
	public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	Landmark(GameObject* parent);
	~Landmark();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

	//地形の傾斜に合わせてランドマークの姿勢と高さを調整
	void RotationGroud();

	//接触判定
	void OnCollision(GameObject* pTarget) override;
private:
	int hModel_;
	XMFLOAT3 move_;
	GameObject* pAcquisitionCar_;
	int initialUpdateCount_;
};

