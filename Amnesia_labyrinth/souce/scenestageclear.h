#pragma once
#include "scenebase.h"

class SceneStageClear : public SceneBase
{
public:
	SceneStageClear(); // コンストラクタ
	virtual ~SceneStageClear(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 処理
	void Draw() override; // 描画処理

protected:
	int _cgBg;//背景画像
};

