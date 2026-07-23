#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"
#include "scenegamescenario.h"
#include "scenegamemain.h"

extern GamePad gPad; // ゲームパッドの情報

 //コンストラクタ
SceneGameScenario::SceneGameScenario() 
{
	_cgStory[0] = LoadGraph("res/scenario_01.png"); // シナリオ1の背景画像
	_cgStory[1] = LoadGraph("res/scenario_02.png"); // シナリオ2の背景画像
	_cgStory[2] = LoadGraph("res/scenario_03.png"); // シナリオ3の背景画像
	_cgStory[3] = LoadGraph("res/scenario_04.png"); // シナリオ4の背景画像
	_cgStory[4] = LoadGraph("res/scenario_05.png"); // シナリオ5の背景画像
	_cgStory[5] = LoadGraph("res/scenario_06.png"); // シナリオ6の背景画像
	_cgStory[6] = LoadGraph("res/scenario_07.png"); // シナリオ7の背景画像
	_cgStory[7] = LoadGraph("res/scenario_08.png"); // シナリオ8の背景画像
	_cgStory[8] = LoadGraph("res/scenario_09.png"); // シナリオ9の背景画像

	_pageNo = 0; // 現在のシナリオ番号を初期化

	_SHandle = LoadSoundMem("res/scenario.mp3");
	PlaySoundMem(_SHandle, DX_PLAYTYPE_LOOP); // タイトルBGMの再生
}

 //デストラクタ
SceneGameScenario::~SceneGameScenario() 
{
	for (int i = 0; i < SCENARIO_MAX; i++) {
		if (_cgStory[i] != -1) {
			DeleteGraph(_cgStory[i]); // 背景画像の解放
		}
	}
	StopSoundMem(_SHandle); // BGMの停止
	DeleteSoundMem(_SHandle); // BGMのサウンドハンドルの解放

}

 //入力処理
void SceneGameScenario::Input() 
{
	// 何もしない
}

 //処理
void SceneGameScenario::Process()
{
	int padNo = 0;
	if (gPad._m[padNo]._trg & PAD_INPUT_2)
	{

		if( _pageNo < 8) {
			_pageNo++; // ページを進める
		} 
		else
		{

			SceneBase* scene = new SceneGameMain(); // シーンをゲームメインに切り替え

			ChangeScene(scene); // シーンを変更
		}
	}
}

 //描画処理
void SceneGameScenario::Draw()
{
	if (_pageNo < 0 || _pageNo >= SCENARIO_MAX) {
		printf("Error: _pageNo is out of range. _pageNo = %d\n", _pageNo);
		return;
	}

	if (_cgStory[_pageNo] == -1) {
		printf("Error: _cgStory[%d] is not loaded properly.\n", _pageNo);
		return;
	}

	DrawGraph(0, 0, _cgStory[_pageNo], FALSE); // 背景画像を描画
}
