#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"
#include "scenegameclear.h"
#include "scenestageclear.h"

extern GamePad gPad; // ゲームパッドの情報

// コンストラクタ
SceneStageClear::SceneStageClear()
{
	_cgBg = LoadGraph("res/bg_gameclear.png"); // 背景画像のロード
}

// デストラクタ
SceneStageClear::~SceneStageClear()
{
	//// ここで必要なリソースの解放を行う
	DeleteGraph(_cgBg); // 背景画像の解放
}

// 入力処理
void SceneStageClear::Input()
{
	//何もしない
}

// 処理
void SceneStageClear::Process()
{
	int padNo = 0; // ゲームパッドの番号
	if (gPad._m[padNo]._trg & PAD_INPUT_2)
	{
		SceneBase* scene = new SceneGameClear(); // シーンをタイトルに切り替え
		ChangeScene(scene); // シーンを変更
	}
}

// 描画処理
void SceneStageClear::Draw() {
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}
