#pragma once
#include "DxLib.h"	// DXライブラリ

struct PUNCH
{
	int		x, y;		// パンチの位置
	int		w, h;		// パンチの幅と高さ
	VECTOR	pos;		// パンチの位置（DXライブラリのベクトル使用）
	int		use;		// パンチが使用中かどうか（0:未使用, 1:使用中）
	int		punchCnt;	// パンチアニメカウンタ（パンチのアニメーションフレーム数）

	int 	animcnt;	// アニメカウンタ(毎フレーム+1)
	int		animespeed;	// アニメ速度(何フレームでパターンを+1するか)
	int		animpattern;	// アニメパターン番号(0～)
	int		animpattern_max;	// アニメパターン番号(0～)

};

#define PUNCH_MAX (8)	// パンチの最大数

extern PUNCH punch[PUNCH_MAX];	// パンチ配列

extern int damageCnt;	// ダメージカウンタ

void InitPunch(float x, float y);	// パンチの初期化
//void AddPlayerPunch();	// プレイヤーパンチを追加
void MovePlayerPunch();	// パンチの処理
void DrawPunch(); // パンチの描画