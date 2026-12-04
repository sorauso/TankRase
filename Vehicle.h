#pragma once
#include "Engine\\GameObject.h"

class Vehicle :
	public GameObject
{
public:
	struct VEHICLE_STATES
	{
		float rotSpeed;
		float ACCELERATION;
		float DECELERATION;
		float ACCELERTION_MAX;
		float BACK_ACCELERTION_MAX;
		float VEHICLE_WEIGHT;

		VEHICLE_STATES()
			:rotSpeed(0), ACCELERATION(0), DECELERATION(0), ACCELERTION_MAX(0), BACK_ACCELERTION_MAX(0), VEHICLE_WEIGHT(0)
		{}
		VEHICLE_STATES(float rot, float ac, float dc, float acMax, float bacrmax, float vehicleWeight)
			:rotSpeed(rot), ACCELERATION(ac), DECELERATION(dc), ACCELERTION_MAX(acMax), BACK_ACCELERTION_MAX(bacrmax), VEHICLE_WEIGHT(vehicleWeight)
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
	void RotationBody(Transform& tra, XMVECTOR& ret);
	void CalculateSlideVector(GameObject* terget, Transform mytf, XMVECTOR& ret,float mass);
	XMFLOAT3 MovingVectorCreation(Transform ts, XMVECTOR vt);
	XMFLOAT3 HitObjevtMove(GameObject* terget, Transform mytf, float pb, XMFLOAT3 Vt);
	float GetLandmarkdirection();
	float GetWeight() { return myStates.VEHICLE_WEIGHT; }

	float gravity;
	float verticalVelocity;
	float verticalVelocityMax;
	XMFLOAT3 GroundRotate_;
	const int STAGE_SIZE = 245;
	const float speed = 0.1f;
	XMVECTOR Vt;
	float aRotY;

	VEHICLE_STATES myStates;
};