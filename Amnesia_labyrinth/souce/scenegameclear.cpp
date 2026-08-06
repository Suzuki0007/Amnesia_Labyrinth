#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"
#include "scenegameclear.h"

extern GamePad gPad; // ゲームパッドの情報

// コンストラクタ
SceneGameClear::SceneGameClear()
{
	_cgBg = LoadGraph("res/gameclear_01.png"); // 背景画像のロード
}

// デストラクタ
SceneGameClear::~SceneGameClear()
{
	//// ここで必要なリソースの解放を行う
	DeleteGraph(_cgBg); // 背景画像の解放
}

// 入力処理
void SceneGameClear::Input()
{
	//何もしない
}

// 処理
void SceneGameClear::Process()
{
	int padNo = 0; // ゲームパッドの番号
	if (gPad._m[padNo]._trg & PAD_INPUT_1)
	{
		DxLib_End();//ゲーム終了
	}
}

// 描画処理
void SceneGameClear::Draw() {
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}
