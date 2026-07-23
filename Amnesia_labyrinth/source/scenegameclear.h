#pragma once
#include "scenebase.h"

class SceneGameClear : public SceneBase
{
public:
	SceneGameClear(); // コンストラクタ
	virtual ~SceneGameClear(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 処理
	void Draw() override; // 描画処理

protected:
	int _cgBg;//背景画像
};

#pragma once
