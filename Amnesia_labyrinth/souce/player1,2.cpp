#include "player1,2.h"	// プレイヤーと敵の定義
#include "winmain.h"	// 画面設定
#include "mymath.h"		// 数学関数
#include "gamepad.h"	// ゲームパッドの情報
#include "core.h"
#include "punch.h"

int cgPlayer[2][3 * 4];	// プレイヤー

extern int AddPlayer(int type, float x, float y);		// 配列にキャラを追加する
void AddPlayerPunch();	// プレイヤーと敵の処理

int damageCnt = 0;	// ダメージカウンタ

int punchCoolTime = 0;	// パンチのクールタイム（フレーム数）

int player2BarrierTimer = 0;	// プレイヤー2のバリア（0:なし, 1:あり）

extern GamePad gPad;	// ゲームパッドの情報

PLAYER player[PLAYER_MAX];
int gPlayerSelect = 0;

void InitPlayer() {
	int i;

	LoadDivGraph("res/father_player_00000_sheet.png", 3 * 4, 3, 4, 96, 96, cgPlayer[0]);
	LoadDivGraph("res/mother_player_00000_sheet.png", 3 * 4, 3, 4, 96, 96, cgPlayer[1]);

	// キャラの設定
	for (i = 0; i < PLAYER_MAX; i++)
	{
		player[i].type = PLAYER_TYPE_NONE;	// 全配列を配列未使用にする
	}
	// プレイヤー1の設定
	i = AddPlayer(PLAYER_TYPE_PLAYER1, SCREEN_W / 2, SCREEN_H / 2);
	if (i != -1) {
		player[i].x = 0;
		player[i].y = 0;
		player[i].w = 96;
		player[i].h = 96;
		player[i].cx = -47;
		player[i].cy = -47;
		player[i].animspeed = 16;
		player[i].animpattern_max = 4;
		player[i].cgType = 0;
		player[i].arrow = ARROW_DN;	// 初期は下向き
	}

	// プレイヤー2の設定
	i = AddPlayer(PLAYER_TYPE_PLAYER2, SCREEN_W / 2 + 200, SCREEN_H / 2 - 200);
	if (i != -1) {
		player[i].w = 96;
		player[i].h = 96;
		player[i].cx = -47;
		player[i].cy = -47;
		player[i].animspeed = 16;
		player[i].animpattern_max = 4;
		player[i].cgType = 1;
		player[i].arrow = ARROW_DN;	// 初期は下向き
	}

	damageCnt = 0;	// ダメージカウンタを初期化
}

// 配列にキャラを追加する
// 引数：
//	type = 追加するキャラタイプ
//	x, y = 座標
// 戻り値：
//	-1 : 追加できなかった
//	0～ : chara[]配列番号
int AddPlayer(int type, float x, float y)
{
	// 未使用配列を探す
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_NONE)
		{
			// 未使用配列に情報を設定
			player[i].type = type;
			player[i].pos = VGet(x, y, 0);
			player[i].animcnt = 0;
			player[i].animspeed = 0;
			player[i].animpattern = 0;
			player[i].animpattern_max = 4;
			player[i].old_x = player[i].pos.x;	// 1フレーム前の座標を初期化
			player[i].old_y = player[i].pos.y;	// 1フレーム前の座標を初期化
			return i;	// 追加した配列番号を返す
		}
	}
	// 見つからなかった
	return -1;
}

// プレイヤー1とプレイヤー2の処理
void MovePlayer() {
	// 1フレーム前の座標を保持
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		player[i].old_x = player[i].pos.x;
		player[i].old_y = player[i].pos.y;
	}

	if (punchCoolTime > 0) {
		punchCoolTime--;	// パンチのクールタイムを減らす
	}

	int punching = 0;	// パンチ中かどうかのフラグ

	for (int i = 0; i < PUNCH_MAX; i++)
	{
		if (punch[i].use == 1) {
			punching = 1;	// パンチ中
			break;
		}
	}


	// キャラクタ処理
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_NONE) { continue; }
		// 操作対象キャラか？

		int padNo = 0;
		if (player[i].type == PLAYER_TYPE_PLAYER2) padNo = 1;
		float speed = 4;
		VECTOR vMove = VGet(0, 0, 0);

		if (punching)
		{
			speed = 0;	// パンチ中は移動しない
		}

			
			// ゲームパッドの入力を得る
			if (gPad._m[padNo]._key & PAD_INPUT_LEFT) { vMove = VAdd(vMove, VGet(-speed, 0, 0)); player[i].arrow = ARROW_LF; }
			if (gPad._m[padNo]._key & PAD_INPUT_RIGHT) { vMove = VAdd(vMove, VGet(speed, 0, 0)); player[i].arrow = ARROW_RI; }
			if (gPad._m[padNo]._key & PAD_INPUT_UP) { vMove = VAdd(vMove, VGet(0, -speed, 0)); player[i].arrow = ARROW_UP; }
			if (gPad._m[padNo]._key & PAD_INPUT_DOWN) {
				vMove = VAdd(vMove, VGet(0, speed, 0)); player[i].arrow = ARROW_DN;
			}
			player[i].pos = VAdd(player[i].pos, vMove);



		//移動範囲の制限
			if (player[i].pos.x < 128) { player[i].pos.x = 128; }	// 画面外に出ないようにする
			if (player[i].pos.x + player[i].w > SCREEN_MOVEW) { player[i].pos.x = SCREEN_MOVEW - player[i].w; }	// 画面外に出ないようにする
			if (player[i].pos.y < 128) { player[i].pos.y = 128; }	// 画面外に出ないようにする
			if (player[i].pos.y + player[i].h > SCREEN_MOVEH) { player[i].pos.y = SCREEN_MOVEH - player[i].h; }	// 画面外に出ないようにする


			//メイン
			if (gPad._m[0]._trg & PAD_INPUT_2)
			{
				if (punchCoolTime == 0)
				{
					// パンチの移動
					AddPlayerPunch();
					punchCoolTime = 45;	// パンチのクールタイムを設定（45フレーム）
				}
			}

			//// プレイヤー2のバリア発動
			//if (player[i].type == PLAYER_TYPE_PLAYER2)
			//{
			//	if (player2BarrierTimer == 0)
			//	{
			//		if (gPad._m[padNo]._trg & PAD_INPUT_2)
			//		{
			//			player2BarrierTimer = -++300; // 5秒間（60FPS想定）
			//			speed = 0; // バリア中は移動不可
			//		}
			//	}
			//	player2BarrierTimer--;
			//	if (player2BarrierTimer > 0) {
			//		core[i].HP += 1; // バリア中はHPを1に設定
			//	}
			//}


			player[i].animcnt++;	// アニメカウンタを+1
    }

	if(damageCnt > 0)
	{
		damageCnt--;	// ダメージカウンタを+1
	}


	int animTbl[] = { 0, 1, 2, 1 }; // アニメーションパターンのテーブル
	// キャラクタアニメーション
	for (int i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_NONE) { continue; }
		player[i].animcnt++;
		player[i].animpattern = animTbl[(player[i].animcnt / player[i].animspeed) % player[i].animpattern_max];
	}
}

//プレイヤーの描画
void DrawPlayer()
{
    // どちらかのプレイヤーが無敵中か判定
    bool anyBlink = false;
    int blinkCnt = 0;

	if(damageCnt > 0) {
		anyBlink = true;
		blinkCnt = damageCnt; // どちらかのカウンタを使う（どちらでもOK）
	}

	const int DIR_MAX = 4;         // 方向数
	const int ANIM_PER_DIR = 3;    // 1方向あたりのアニメパターン数


    // プレイヤーの描画（両方とも点滅）
    for (int i = 0; i < PLAYER_MAX; i++) 
	{
        if (player[i].type == PLAYER_TYPE_PLAYER1 || player[i].type == PLAYER_TYPE_PLAYER2) 
		{
            if (!anyBlink || (blinkCnt % 10 < 7)) 
			{
                int cgIndex = (player[i].type == PLAYER_TYPE_PLAYER1) ? 0 : 1;
				if (0 <= player[i].arrow && player[i].arrow < DIR_MAX &&
					0 <= player[i].animpattern && player[i].animpattern < ANIM_PER_DIR) {
					int handleIndex = player[i].arrow * ANIM_PER_DIR + player[i].animpattern;
					DrawGraph(player[i].pos.x + player[i].cx, player[i].pos.y + player[i].cy, cgPlayer[cgIndex][handleIndex], TRUE);
				}
            }
        }
    }

    // デバッグ表示
    for (int i = 0; i < PLAYER_MAX; i++) {
        if (player[i].type == PLAYER_TYPE_NONE) continue;
        int x = player[i].pos.x + player[i].cx;
        int y = player[i].pos.y + player[i].cy + player[i].h;
        int size = 16;
        //DrawFormatString(x, y, GetColor(255, 255, 255), "[%d]", i); y += size;
        //DrawFormatString(x, y, GetColor(255, 255, 255), "%3.2f, %3.2f", player[i].pos.x, player[i].pos.y); y += size;
    }

	//開発者用
	//DrawFormatString(10, 10, GetColor(255, 255, 255), "Player 0 hitNocnt: %d", damageCnt);
	//// パンチの描画
	//for (int i = 0; i < PLAYER_MAX; i++) 
	//{
	//	if (player[i].isPunching) 
	//	{
	//		PunchDraw(i); // パンチの描画
	//	}
	//}
}

