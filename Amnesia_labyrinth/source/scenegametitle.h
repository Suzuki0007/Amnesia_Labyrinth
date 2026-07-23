#pragma once
#include "scenebase.h"

class SceneGameTitle : public SceneBase
{
public:
	SceneGameTitle(); // コンストラクタ
	virtual ~SceneGameTitle(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 処理
	void Draw() override; // 描画処理

protected:
	int _cgBg; // 背景画像
	int _SHandle; // サウンドハンドル
};

