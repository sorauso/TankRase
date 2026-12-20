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

	//接触判定
	void OnCollision(GameObject* pTarget) override;
	
	//砲撃可能か取得
	//戻り値：装填中でなければtrue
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
	void UpdateCamera();    //戦車の位置とマウス操作に応じてカメラを更新
	void UpdateTurret();    // 砲塔の動きを更新
	void Fire();			// 射撃処理を更新
	void UpdateMove();      // 移動処理を更新
};

