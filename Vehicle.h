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
	float GetLandmarkdirection();
	XMFLOAT3 GetLocalVelocity() {
		XMFLOAT3 ret;
		XMStoreFloat3(&ret, localVelocity_);
		return ret;
	}

protected:
	void UpdateGroundAlignment(Transform& tra, XMVECTOR& ret);
	void CalculateSlideVector(GameObject* terget, Transform mytf, XMVECTOR& ret,float mass);
	XMFLOAT3 CalculateNextPosition(Transform ts, XMVECTOR local_velocity_);
	XMFLOAT3 CalculateAvoidanceVelocity(GameObject* terget, Transform mytf, float pb, XMFLOAT3 local_velocity_);
	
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