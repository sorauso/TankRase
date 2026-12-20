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
	//指定位置から地形をレイ判定し、地表の情報を取得
	//引数：判定開始位置（Y座標は0に補正）、レイの方向
	//戻り値：衝突の有無、距離、地表の法線情報
	GroundHit SampleSurface(const XMFLOAT3& position,const XMFLOAT3& velocity);

	//モデルのハンドルの取得
	int GetModelHundle() { return hModel_; }
private:
	int hModel_;
	int hFanModel_;
};

