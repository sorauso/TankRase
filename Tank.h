#pragma once
#include "Vehicle.h"
class TankBody:
	public Vehicle
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	TankBody(GameObject* parent);
	~TankBody();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
	void OnCollision(GameObject* pTarget) override;
	bool GetOnFire() {
		return !isReloading_;
	}
private:
	int hModel_;
	XMFLOAT3 turretRotation_;
	XMFLOAT3 mouceRotation_;
	XMVECTOR separationVector_ = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	float CanomPith_ = 0;

	float boostTimer_ = 0.0f;
	bool isBoost_ = false;
	float reloadTimer_ = 0.0f;
	bool isReloading_ = false;
private:
	void UpdateCamera();
	void UpdateTurret();  // 砲塔の動きを更新
	void Fire();    // 射撃処理を更新
	void UpdateMove();    // 移動処理を更新
};

