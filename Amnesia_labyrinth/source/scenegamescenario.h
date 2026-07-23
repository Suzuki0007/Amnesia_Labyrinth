#pragma once
#include "scenebase.h"

class SceneGameScenario :public SceneBase
{
	public:
	static constexpr int SCENARIO_MAX = 10; // シナリオの最大カットシーンの数

	SceneGameScenario(); // コンストラクタ
	virtual ~SceneGameScenario(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 処理
	void Draw() override; // 描画処理

protected:
	int _cgStory[SCENARIO_MAX]; //背景画像
	int _pageNo; // 現在のシナリオ番号
	int _SHandle; // サウンドハンドル（BGM用）
};

