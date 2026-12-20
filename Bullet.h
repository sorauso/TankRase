#pragma once
#include "Engine\GameObject.h"
class Bullet :
	public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	Bullet(GameObject* parent);
	~Bullet();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

	//砲弾の移動速度を設定
	//引数：移動速度ベクトル
	void SetMoveVector(XMFLOAT3 mv);

	//砲弾の位置を設定
	//引数：設定する座標
	void SetPosition(XMFLOAT3 mv) { transform_.position_ = mv; };

	//衝突時に呼ばれる（現在は処理なし）
	//引数：衝突した相手オブジェクト
	void OnCollision(GameObject* pTarget) override;

	//砲弾が地面に着弾したか判定
	//戻り値：地面より下にあり、爆発中でなければtrue
	bool OnProjectileImpact();
private:
	int hModel_;
	int hExplosionModel_;
	XMFLOAT3 move_;
	bool isExploding_;
	float destroyTimer_;
	float explosionEnableFrameTimer_;
};

