#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"
#include "scenegameover.h"
#include "scenegamemain.h"

extern GamePad gPad; // ゲームパッドの情報

// コンストラクタ
SceneGameOver::SceneGameOver() 
{
	_cgBg = LoadGraph("res/gameover_01.png"); // 背景画像のロード
}

// デストラクタ
SceneGameOver::~SceneGameOver() 
{
	//// ここで必要なリソースの解放を行う
	DeleteGraph(_cgBg); // 背景画像の解放
}

// 入力処理
void SceneGameOver::Input() 
{
	 //何もしない
}

// 処理
void SceneGameOver::Process()
{
	int padNo = 0; // ゲームパッドの番号
	if (gPad._m[padNo]._trg & PAD_INPUT_2)
	{
		SceneBase* scene = new SceneGameMain(); // シーンをタイトルに切り替え
		ChangeScene(scene); // シーンを変更
	}
}

// 描画処理
void SceneGameOver::Draw() {
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}
