#pragma once
#include "DxLib.h"

struct ENEMY
{
	int		use;		// 使用中か
	int		type;		// 敵タイプ
	int		typeSub;	// サブタイプ
	int		x, y;		// 座標
	int		w, h;		// サイズ
	VECTOR	pos;		// ベクトル座標
	int		spd_x;		// x移動速度
	int		spd_y;		// y移動速度
	int 	animcnt;	// アニメカウンタ
	int		HP; 		// ヒットポイント
	int		type2_mode;	// 動作モード
	int	    maxHP;		// 最大HP
	int	    phase;		// フェーズ
	int		isHitByPunch;	// パンチに当たったか
};

struct ENEMYSCENARIO
{
	int	gamecnt;	// 出現タイミング
	int type;		// 敵タイプ
	int x, y;		// 出現位置
};

#define ENEMY_MAX	(1000)

extern ENEMY enemy[ENEMY_MAX];
extern ENEMYSCENARIO EnemyScenario[];

int AddEnemy(int type, int x, int y);
void ScenarioEnemy(int currentFrame);
void InitEnemy();
void MoveEnemy();
void DrawEnemy();