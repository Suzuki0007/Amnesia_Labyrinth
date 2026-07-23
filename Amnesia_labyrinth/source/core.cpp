#include "core.h"
#include "gamepad.h"
#include "item.h"

CORE core[CORE_MAX];
int cgCore;	// コアの画像

extern GamePad gPad;	// ゲームパッドの情報


extern int damageCnt;	// ダメージカウンタ

// コア情報の初期化
void InitCore()
{
	int i;
	for (i = 0; i < CORE_MAX; i++) {
		core[i].x = 864;	// 初期位置X
		core[i].y = 888;	// 初期位置Y
		core[i].w = 128;	// 幅
		core[i].h = 150;	// 高さ
		core[i].r = 164;	// 半径（円の半径）
		core[i].HP = 2;	// ヒットポイント
		core[i].use = 1;	// 使用中
		core[i].gauge = 0;	// ゲージ（同時アクションゲージ）
		core[i].gauge_max = 3;	// ゲージの最大値（同時アクションゲージ）
		//core[i].Barrier_Max = 1;	// バリアの最大数
	}
	cgCore = LoadGraph("res/musume_core_001.png");	// コアの画像をロード

}

void ProcessCore()//（同時アクションゲージおよび同時アクション）
{
	if (damageCnt > 0)
	{
		return; // 無敵中は同時アクションしない
	}

	int i;
	for (i = 0; i < CORE_MAX; i++) 
	{
		if (core[i].use == 1) // 使用中でない場合は処理しない
		{
			if (((gPad._m[0]._key & PAD_INPUT_5) && (gPad._m[1]._trg & PAD_INPUT_5))||
				((gPad._m[1]._key & PAD_INPUT_5) && (gPad._m[0]._trg & PAD_INPUT_5)))
			{// どちらかのゲームパッドがINPUT_PAD_5を押している場合
				if (core->gauge > 0 && core->gauge <= core->gauge_max)
				{
					core->HP++; // HPを1回復
					core->gauge--; // アイテムのゲージを1減らす
				}
			}
		}
	}
}


// コアの描画
void DrawCore() 
{
	int i;
	for (i = 0; i < CORE_MAX; i++) 
	{
		if(core[i].use == 1)
		{// 使用中でない場合は描画しない
			DrawGraph(core[i].x, core[i].y, cgCore, TRUE);
		}
	}
}