#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"
#include "scenegametitle.h"
#include "scenegamescenario.h"

extern GamePad gPad; // ゲームパッドの情報

// コンストラクタ
SceneGameTitle::SceneGameTitle() 
{
	_cgBg = LoadGraph("res/title_01.png"); // 背景画像のロード
	_SHandle = LoadSoundMem("res/title_bgm.mp3");
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP); // タイトルBGMの再生

}

// デストラクタ
SceneGameTitle::~SceneGameTitle() 
{
	// ここで必要なリソースの解放を行う
	DeleteGraph(_cgBg); // 背景画像の解放
	StopSoundMem(_SHandle); // BGMの停止
	DeleteSoundMem(_SHandle); // BGMのサウンドハンドルの解放
}

// 入力処理
void SceneGameTitle::Input() 
{
	//何もしない
}

// 処理
void SceneGameTitle::Process()
{
	int padNo = 0;
	if (gPad._m[padNo]._trg & PAD_INPUT_2)
	{
		SceneBase* scene = new SceneGameScenario(); // シーンをゲームメインに切り替え
		ChangeScene(scene); // シーンを変更
	}
}

// 描画処理
void SceneGameTitle::Draw() {
	DrawGraph(0, 0, _cgBg, FALSE); // 背景画像を描画
}