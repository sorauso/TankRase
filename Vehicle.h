#pragma once
#include "Engine\\GameObject.h"

class Vehicle :
	public GameObject
{
public:
	struct VehicleSettings
	{
		float ROT_SPEED;
		float ACCELERATION;
		float DECELERATION;
		float ACCELERTION_MAX;
		float BACK_ACCELERTION_MAX;
		float VEHICLE_WEIGHT;

		VehicleSettings()
			:ROT_SPEED(0), ACCELERATION(0), DECELERATION(0), ACCELERTION_MAX(0), BACK_ACCELERTION_MAX(0), VEHICLE_WEIGHT(0)
		{}
		VehicleSettings(float rot, float ac, float dc, float acMax, float bacrmax, float vehicleWeight)
			:ROT_SPEED(rot), ACCELERATION(ac), DECELERATION(dc), ACCELERTION_MAX(acMax), BACK_ACCELERTION_MAX(bacrmax), VEHICLE_WEIGHT(vehicleWeight)
		{}
	};
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	Vehicle(GameObject* parent);
	Vehicle(GameObject* parent, const std::string& name);
	~Vehicle();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

	//次のランドマークへの相対方向を取得
    //戻り値：車両の正面を基準とした方向角度（度）
	float GetLandmarkdirection();

	//車両のローカル速度を取得
	//戻り値：ローカル座標系での速度ベクトル
	XMFLOAT3 GetLocalVelocity() {
		XMFLOAT3 ret;
		XMStoreFloat3(&ret, localVelocity_);
		return ret;
	}

protected:
	//地形の法線に合わせて車両の姿勢と高さを更新
	//引数：車両のトランスフォーム、速度ベクトル
	void UpdateGroundAlignment(Transform& tra, XMVECTOR& ret);

	//衝突相手との位置関係と重量から速度を補正
	//引数：衝突相手、自身のトランスフォーム、速度ベクトル、自身の重量
	void CalculateSlideVector(GameObject* terget, Transform mytf, XMVECTOR& ret,float mass);

	//車両の向きと移動速度から次の座標を計算
	//引数：車両のトランスフォーム、ローカル速度
	//戻り値：ステージ範囲を考慮した移動先座標
	XMFLOAT3 CalculateNextPosition(Transform ts, XMVECTOR local_velocity_);

	//対象物との位置関係から回避用の速度を計算
	//引数：回避対象、自身のトランスフォーム、回避補正量、ローカル速度
	//戻り値：回避方向の補正を加えた速度
	XMFLOAT3 CalculateAvoidanceVelocity(GameObject* terget, Transform mytf, float pb, XMFLOAT3 local_velocity_);
	
	//車両の重量を取得
	float GetWeight() { return settings_.VEHICLE_WEIGHT; }

	float gravity_;
	float verticalVelocity_;
	float verticalVelocityMax_;
	XMFLOAT3 GroundRotate_;
	const int STAGE_SIZE = 245;
	const float speed = 0.1f;
	XMVECTOR localVelocity_;
	float yawSpeed_;
	bool isFlia_;

	VehicleSettings settings_;
};