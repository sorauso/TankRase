#pragma once
#include "Engine\GameObject.h"

class LandmarkMother:
	public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	LandmarkMother(GameObject* parent);
	~LandmarkMother();
	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	void Draw() override;

	//開放
	void Release() override;

	//次のランドマークまたは最終ゴールを生成
	void MakeNextLandmark();

	//ランドマークを取得した車両の番号を記録
	//引数：取得した車両の番号
	void SetAcquisitionCarNunber(int num);

	//指定したランドマークを取得した車両の番号を取得
	//引数：ランドマークの番号（配列のインデックス）
	//戻り値：取得した車両の番号
	int GetAcquisitionCarNunber(int num);

	//ランドマークの配置数を取得
	//戻り値：ランドマークの配置数
	int GetPositionListMax();
private:
	int hModel_;
	XMFLOAT3 move_;
	int counter_;

};


