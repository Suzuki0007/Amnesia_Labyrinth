#pragma once
#include "DxLib.h"	// DXライブラリ

struct CORE {
	int x, y;		// 座標
	int w, h;		// サイズ
	int use;		// この配列を使用するか（0:使用しない, 1:使用する）
	int r;		// 半径（円の半径）
	int HP;		// ヒットポイント
	int gauge;	// 
	int gauge_max;	// ゲージの最大値
	//int Barrier_Max;	// バリア（0:なし, 1:あり）
};

#define CORE_MAX	(1)		// コア配列最大数

extern CORE core[CORE_MAX];	// コア配列

void InitCore();	// コア情報の初期化
void ProcessCore();	// コアの処理
void DrawCore();	// コアの描画