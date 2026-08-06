#pragma once

class SceneBase
{
public:
	SceneBase(); //コンストラクタ
	virtual ~SceneBase(); // デストラクタ

	virtual void Input(); // 入力処理
	virtual void Process(); // 処理
	virtual void Draw(); // 描画処理

protected:
};

