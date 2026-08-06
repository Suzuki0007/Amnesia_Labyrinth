#pragma once
#include "DxLib.h"	// DXライブラリ

struct ITEM
{
	int		x, y;		// アイテムの位置
	int		w, h;		// アイテムの幅と高さ
	int		spd_x;		// x移動速度
	int		spd_y;		// y移動速度
	VECTOR	pos;		// 座標（DXライブラリのベクトル使用）
	int		use;		// アイテムが使用中かどうか（0:未使用, 1:使用中）
	int		type;		// アイテムのタイプ（0:通常アイテム）
	int 	animcnt;	// アニメカウンタ(毎フレーム+1)
};

struct ITEMSCENARIO
{
	int		gamecnt;	// gGameCntがこの値になったら出現
	int		type;		// 出現する弾type
	int		x, y;		// 出現する弾の位置
};

#define ITEM_MAX (1000)	// アイテムの最大数

extern ITEM		item[ITEM_MAX];	// アイテム配列

extern ITEMSCENARIO ItemScenario[];

extern int AddItem(int type, int x, int y);	// アイテム追加
void ScenarioItem(int currentFrame);	// アイテムの出現シナリオ
void InitItem();	// アイテムの初期化
void MoveItem();	// アイテムの処理
void DrawItem();	// アイテムの描画