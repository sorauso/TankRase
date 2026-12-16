#pragma once
#include "Engine\\GameObject.h"

struct GroundHit {
	bool hit;
	float dist;
	XMFLOAT3 normal;
};

class Ground :
	public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	Ground(GameObject* parent);
	~Ground();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
public:
	GroundHit SampleSurface(const XMFLOAT3& position,const XMFLOAT3& velocity);
	int GetModelHundle() { return hModel_; }
private:
	int hModel_;
	int hFanModel_;
};

