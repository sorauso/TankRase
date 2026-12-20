#pragma once
#include "GameObject.h"
#include <vector>

class GameData : public GameObject
{
public:
	GameData(GameObject* parent);

	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	//ランドマークを取得した車両番号を記録
	//引数：取得した車両番号
	void AddLandmarkOwner(int tankNumber)
	{
		landmarkOwners_.push_back(tankNumber);
	}

	//ランドマークの取得結果一覧を取得
	//戻り値：取得した車両番号の配列
	const std::vector<int>& GetLandmarkOwners() const
	{
		return landmarkOwners_;
	}
private:
	std::vector<int> landmarkOwners_;
};