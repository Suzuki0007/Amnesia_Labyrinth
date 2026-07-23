#pragma once
#include "DxLib.h"	// DXライブラリ


struct PLAYER
{
	int		x, y;		// 座標（左上の座標）
	int		type;		// キャラタイプ
	VECTOR	pos;		// 座標（DXライブラリのベクトル使用）
	int		cx, cy;		// キャラの中心位置（画像の左上へ）
	int		w, h;		// 画像のサイズ
	int		life;		// ライフ（キャラのHP）
	int		old_x, old_y; //1フレーム前の座標
	int		arrow;		// 向いている方向（0:下, 1:左, 2:右, 3:上）
	int		cgType;		// キャラ画像の種類（0:プレイヤー1, 1:プレイヤー2）
	// アニメーション関連
	int		animcnt;	// アニメカウンタ(毎フレーム+1)
	int		animspeed;	// アニメ速度(何フレームでパターンを+1するか)
	int		animpattern;	// アニメパターン番号(0～)
	int		animpattern_max;	// アニメパターン最大数
};

#define	PLAYER_MAX	(12)		// キャラ配列最大数

#define	PLAYER_TYPE_NONE		(0)	// タイプ無し（配列未使用）
#define	PLAYER_TYPE_PLAYER1	(1)	// プレイヤー1
#define PLAYER_TYPE_PLAYER2	(2)	// プレイヤー2

#define ARROW_DN	(0)	// 下
#define ARROW_LF	(1)	// 左
#define ARROW_RI	(2)	// 右
#define ARROW_UP	(3)	// 上

extern int gPlayerSelect;// 選択されているキャラ番号

// キャラクタ
extern PLAYER player[PLAYER_MAX]; // キャラ配列

extern int damageCnt;	// ダメージカウンタ

void InitPlayer();	// プレイヤーと敵の初期化
void MovePlayer();	// プレイヤーと敵の処理	
void DrawPlayer();	// プレイヤーと敵の描画
