#include "enemy.h"
#include "winmain.h"
#include "DxLib.h"
#include "core.h" // コアの座標参照のため追加
#include <cmath> // ←これを追加

// 敵画像（1体目: phase0=2枚, phase1=3枚）
int cgEnemy1[2][3];
// 敵画像（2体目: phase0=2枚, phase1=3枚）
int cgEnemy2[2][3];

// 敵1体目のアニメ枚数（phaseごと）
int cgEnemy1AnimNum[2] = { 2, 3 };
// 敵2体目のアニメ枚数（phaseごと）
int cgEnemy2AnimNum[2] = { 2, 3 };

// 敵配列
ENEMY enemy[ENEMY_MAX];
// ゲームカウンタ
int gGameCnt = 0;

int gEnemyScenarioIndex = 0; // 敵出現シナリオのインデックス


// 敵出現シナリオ
struct ENEMYSCENARIO EnemyScenario[] =
{
	//5400frameまでのタイムラインをつくる 
	//{ 出現するframe数, type1 or 2, x座標, -32(固定)}
	// type1  少し遅い type2 少し早い
	// x座標は128以上1728以下

{  100, 1, 450, -32 }, // 400フレーム目にtype=1の敵を(450,-32)に出現
{  500, 1, 900, -32 }, // 470フレーム目にtype=2の敵を(900,-32)に出現
{  800, 1, 1400, -32 },
{  1080, 2, 860, -32 },
{  1300, 1, 1200, -32 },
{  1600, 1, 900, -32 },
{  1700, 2, 800, -32 },
{  1900, 1, 1200, -32},
{  2100, 2, 900, -32 },
{  2300, 1, 400, -32 },
{  2500, 1, 1500, -32 },
{  2750, 1, 500, -32 },
{  2900, 2, 1000, -32 },
{  3000, 1, 450, -32 },
{  3200, 2, 1500, -32 },
{  3300, 2, 600, -32 },
{  3600, 2, 300, -32 },
{  3800, 1, 1200, -32 },
{  4000, 1, 900, -32 },
{  4200, 1, 300, -32 },
{  4400, 2, 1600, -32 },
{  4500, 2, 1200, -32 },
{  4800, 2, 400, -32 },
{  5000, 1, 1500, -32 },
{  5050, 2, 300, -32 },
{  5150, 1, 1200, -32 },
{  5200, 1, 300, -32 },
{  5400, 2, 860, -32 },

	{-1}, // 最後はgamecnt = -1（終端）
};

// 敵を追加する
int AddEnemy(int type, int x, int y)
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if (enemy[i].use == 0) // 未使用スロットを探す
		{
			enemy[i].use = 1;           // 使用中にする
			enemy[i].x = x;             // X座標
			enemy[i].y = y;             // Y座標
			enemy[i].w = 32;            // 幅
			enemy[i].h = 64;            // 高さ
			enemy[i].animcnt = 0;       // アニメカウンタ初期化
			enemy[i].pos = VGet(x, y, 0); // ベクトル座標
			enemy[i].typeSub = 0;       // サブタイプ
			enemy[i].type = type;       // 敵タイプ
			enemy[i].phase = 0;         // フェーズ初期化
			enemy[i].spd_x = 0;         // X速度
			enemy[i].spd_y = 2;         // Y速度
			enemy[i].type2_mode = 0;    // モード
			enemy[i].HP = 1;            // 初期HP
			enemy[i].maxHP = 1;         // 初期最大HP
			enemy[i].isHitByPunch = 0;  // パンチに当たったかフラグ初期化
			return i;                   // 配列番号を返す
		}
	}
	return -1; // 追加できなかった
}

// 敵情報の初期化
void InitEnemy()
{
	gEnemyScenarioIndex = 0; // 敵出現シナリオのインデックスを初期化

	for (int i = 0; i < ENEMY_MAX; i++)
	{
		enemy[i].use = 0; // 全て未使用に
	}
	// 敵画像の分割読み込み
	LoadDivGraph("res/Enemy_01_01_sheet.png", cgEnemy1AnimNum[0], cgEnemy1AnimNum[0], 1, 64, 96, cgEnemy1[0]);
	LoadDivGraph("res/Enemy_01_02_sheet.png", cgEnemy1AnimNum[1], cgEnemy1AnimNum[1], 1, 64, 96, cgEnemy1[1]);
	LoadDivGraph("res/Enemy_02_01_sheet.png", cgEnemy2AnimNum[0], cgEnemy2AnimNum[0], 1, 64, 96, cgEnemy2[0]);
	LoadDivGraph("res/Enemy_02_02_sheet.png", cgEnemy2AnimNum[1], cgEnemy2AnimNum[1], 1, 64, 96, cgEnemy2[1]);
}

void ScenarioEnemy(int currentFrame) {
	//static int i = 0; // シナリオインデックス

	//// シナリオが終端に達した場合、最初に戻る
	//if (EnemyScenario[i].gamecnt == -1) {
	//	i = 0; // シナリオの最初に戻る
	//}

	// 現在のフレームに対応する敵を出現させる
	while (EnemyScenario[gEnemyScenarioIndex].gamecnt != -1 && EnemyScenario[gEnemyScenarioIndex].gamecnt <= currentFrame) {
		int result = AddEnemy(EnemyScenario[gEnemyScenarioIndex].type, EnemyScenario[gEnemyScenarioIndex].x, EnemyScenario[gEnemyScenarioIndex].y);
		if (result == -1) {
			// 敵の追加に失敗した場合、ループを終了
			printf("Error: Failed to add enemy at index %d\n", gEnemyScenarioIndex);
			break;
		}

		gEnemyScenarioIndex++;
		//// シナリオが終端に達した場合、最初に戻る
		//if (EnemyScenario[gEnemyScenarioIndex].gamecnt == -1) {
		//	gEnemyScenarioIndex = 0;
		//}
	}
}

// 敵の移動・変身処理
void MoveEnemy()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if(enemy[i].HP <= 0) // HPが0以下なら敵を消す
		{
			enemy[i].use = 0; // 敵を未使用にする
			continue; // 次の敵へ
		}

		if (enemy[i].use == 1)
		{
			switch (enemy[i].type)
			{
			case 1: // Enemy_01
			{
				if (enemy[i].phase == 0) {
					enemy[i].y += enemy[i].spd_y; // 下に移動
					// 画面半分でphase=1に変身しHPを3に
					if (enemy[i].y > SCREEN_HALFH)
					{
						enemy[i].phase = 1;
						enemy[i].HP = 3;
						enemy[i].maxHP = 3;
						enemy[i].spd_y = 1; // 移動速度を上げる
					}
				}
				else if (enemy[i].phase == 1) {
					// コアの中心座標
					int core_cx = core[0].x + core[0].w / 2;
					int core_cy = core[0].y + core[0].h / 2;
					// 敵の中心座標
					int ex = enemy[i].x + enemy[i].w / 2;
					int ey = enemy[i].y + enemy[i].h / 2;
					// コアへのベクトル
					float dx = (float)(core_cx - ex);
					float dy = (float)(core_cy - ey);
					float len = sqrtf(dx * dx + dy * dy);
					if (len != 0.0f) {
						float speed = 2.0f;
						enemy[i].x += (int)(dx / len * speed);
						enemy[i].y += (int)(dy / len * speed);
					}
				}
				// 画面外で消滅
				if (enemy[i].y > SCREEN_H) {
					enemy[i].use = 0;
				}
				break;
			}
			case 2: // Enemy_02
			{
				if (enemy[i].phase == 0) {
					enemy[i].y += enemy[i].spd_y; // 下に移動
					// 画面半分でphase=1に変身しHPを3に
					if (enemy[i].y > SCREEN_HALFH)
					{
						enemy[i].phase = 1;
						enemy[i].HP = 2;
						enemy[i].maxHP = 2;
						enemy[i].spd_y = 3;
					}
				}
				else if (enemy[i].phase == 1) {
					int core_cx = core[0].x + core[0].w / 2;
					int core_cy = core[0].y + core[0].h / 2;
					int ex = enemy[i].x + enemy[i].w / 2;
					int ey = enemy[i].y + enemy[i].h / 2;
					float dx = (float)(core_cx - ex);
					float dy = (float)(core_cy - ey);
					float len = sqrtf(dx * dx + dy * dy);
					if (len != 0.0f) {
						float speed = 2.0f;
						enemy[i].x += (int)(dx / len * speed);
						enemy[i].y += (int)(dy / len * speed);
					}
				}
				if (enemy[i].y > SCREEN_H) {
					enemy[i].use = 0;
				}
				break;
			}
			case 0: // デバッグ用や他の敵
				if (enemy[i].type2_mode == 0)
				{
					enemy[i].y += enemy[i].spd_y;
					if (enemy[i].y > SCREEN_HALFH)
					{
						enemy[i].HP = 1;
						enemy[i].type = 1;
						enemy[i].type2_mode = 0;
						enemy[i].phase = 1;
						enemy[i].maxHP = 1;
					}
				}
				break;
			}
			enemy[i].animcnt++; // アニメカウンタ加算
		}
	}
}

// 敵の描画
void DrawEnemy()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		//開発者用:
		//DrawFormatString(10, 200 + i * 20, GetColor(255, 255, 0), "enemy[%d] y=%d type=%d phase=%d HP=%d", i, enemy[i].y, enemy[i].type, enemy[i].phase, enemy[i].HP);
		if (enemy[i].use == 1)
		{
			if (enemy[i].type == 1) {
				int phase = enemy[i].phase;
				if (phase < 0) phase = 0;
				if (phase > 1) phase = 1;
				int animNum = cgEnemy1AnimNum[phase];
				int animIdx = (enemy[i].animcnt / 8) % animNum;
				// phaseに応じた画像を描画
				DrawGraph(enemy[i].x - 32, enemy[i].y - 48, cgEnemy1[phase][animIdx], TRUE);
			}
			else if (enemy[i].type == 2) {
				int phase = enemy[i].phase;
				if (phase < 0) phase = 0;
				if (phase > 1) phase = 1;
				int animNum = cgEnemy2AnimNum[phase];
				int animIdx = (enemy[i].animcnt / 8) % animNum;
				// phaseに応じた画像を描画
				DrawGraph(enemy[i].x - 32, enemy[i].y - 48, cgEnemy2[phase][animIdx], TRUE);
			}
			else if (enemy[i].type == 0) {
				// デバッグ用: 四角で描画
				DrawBox(enemy[i].x - 32, enemy[i].y - 48, enemy[i].x + 32, enemy[i].y + 48, GetColor(255, 0, 0), FALSE);
			}
			DrawFormatString(enemy[i].x, enemy[i].y - 20, GetColor(255,255,0), "HP:%d", enemy[i].HP);

		}
	}


}