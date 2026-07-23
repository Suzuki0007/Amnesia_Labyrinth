#include "punch.h"
#include "player1,2.h"
#include "enemy.h"	// 敵の定義
#include "winmain.h"	// 画面設定
#include "gamepad.h"

int cgPunch[9]; // パンチの画像

int AddPlayer(int type, float x, float y);		// 配列にキャラを追加する

extern int damageCnt;	// ダメージカウンタ

extern GamePad gPad;	// ゲームパッドの情報

PUNCH punch[PUNCH_MAX];



// パンチの初期化
void  InitPunch(float x, float y)
{
	LoadDivGraph("res/father_punch_02.png", 9, 9, 1, 96, 96, cgPunch);	// パンチ画像の読み込み

	int i;
	for (i = 0; i < PUNCH_MAX; i++)
	{
		punch[i].use = 0;	// パンチを未使用にする
		punch[i].animcnt = 0;	// アニメカウンタを初期化
		punch[i].animespeed = 2;	// アニメ速度を設定
		punch[i].animpattern = 0;	// アニメパターン番号を初期化
		punch[i].animpattern_max = 9;	// アニメパターンの最大数を設定
	}

	damageCnt = 0;	// ダメージカウンタを初期化
}

void AddPlayerPunch()
{
	if (damageCnt > 0)
	{
		return; // 無敵中はパンチを追加しない
	}
	int i;
	//使っていない配列を探す
	for (i = 0; i < PUNCH_MAX; i++)
	{
		if (punch[i].use == 0)
		{
			punch[i].use = 1;
			punch[i].w = 96;	// パンチの幅
			punch[i].h = 96;	// パンチの高さ
			// パンチのを出す位置を設定
			punch[i].pos.x = player[gPlayerSelect].pos.x + player[gPlayerSelect].cx; // プレイヤーの中心位置から右にずらす
			punch[i].pos.y = player[gPlayerSelect].pos.y + player[gPlayerSelect].cy - 64; // プレイヤーの中心位置から上にずらす
			//punch[i].x = player[gPlayerSelect].pos.x - player[gPlayerSelect].cx;
			//punch[i].y = player[gPlayerSelect].pos.y - player[gPlayerSelect].cy - 64;*/
			punch[i].punchCnt = 18;	// パンチアニメカウンタを初期化

			// パンチ発生時
			for (int i = 0; i < ENEMY_MAX; i++) {
				enemy[i].isHitByPunch = 0;
			}

			break;	// 追加したらループを抜ける
		}
	}
}

//プレイヤーパンチ移動
void MovePlayerPunch()
{
	// パンチの処理
	for (int i = 0; i < PUNCH_MAX; i++)
	{
		if (punch[i].use == 1)	// パンチが使用中か？
		{
			punch[i].punchCnt--;	// アニメカウンタを+1
			if (punch[i].punchCnt <= 0)	// アニメカウンタが0以下になったら
			{
				punch[i].use = 0;	// パンチを未使用にする
			}
			punch[i].animcnt++;
			punch[i].animpattern = (punch[i].animcnt / punch[i].animespeed) % punch[i].animpattern_max;
		}
	}
}

// パンチの描画
void DrawPunch()
{
	int i;
	for (i = 0; i < PUNCH_MAX; i++)
	{
		if (punch[i].use == 1)	// パンチが使用中か？
		{
			// パンチの位置を取得
			int punchX = punch[i].pos.x;
			int punchY = punch[i].pos.y;
			// パンチの描画
			DrawGraph(punchX, punchY, cgPunch[punch[i].animpattern], TRUE);
		}
	}
}