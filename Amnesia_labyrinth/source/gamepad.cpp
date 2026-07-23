#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "gamepad.h"

// コンストラクタ
GamePad::GamePad() 
{
	_key = 0;
	_trg = 0;
	_rel = 0;
	//複数ゲームパッド用
	for (int i = 0; i < MUTIPAD_MAX; i++) 
    {
		_m[i]._key = 0;
		_m[i]._trg = 0;
		_m[i]._rel = 0;
	}
}

// デストラクタ
GamePad::~GamePad() 
{
	// ここで必要なリソースの解放を行う
}

// 入力処理
void GamePad::Input() {
    int padTbl[] = {
        DX_INPUT_PAD1,  // 0:パッド1
        DX_INPUT_PAD2,  // 1:パッド2
        DX_INPUT_PAD3,  // 2:パッド3
        DX_INPUT_PAD4,  // 3:パッド4
        DX_INPUT_PAD5,  // 4:パッド5
        DX_INPUT_PAD6,  // 5:パッド6
        DX_INPUT_PAD7,  // 6:パッド7
        DX_INPUT_PAD8,  // 7:パッド8
        DX_INPUT_PAD9,  // 8:パッド9
        DX_INPUT_PAD10, // 9:パッド10
        DX_INPUT_PAD11, // 10:パッド11
        DX_INPUT_PAD12, // 11:パッド12
        DX_INPUT_PAD13, // 12:パッド13
        DX_INPUT_PAD14, // 13:パッド14
        DX_INPUT_PAD15, // 14:パッド15
        DX_INPUT_PAD16, // 15:パッド16
        DX_INPUT_KEY    // 16:キーボード
    };
    for (int i = 0; i < 17; i++) {
        int keyold = _m[i]._key;
        _m[i]._key = GetJoypadInputState(padTbl[i]);
        _m[i]._trg = (_m[i]._key ^ keyold) & _m[i]._key;
        _m[i]._rel = (_m[i]._key ^ keyold) & ~_m[i]._key;
    }
}

