#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない

// 画面設定
#define	SCREEN_W		(1920)	//< 画面の横解像度
#define	SCREEN_H		(1080)	//< 画面の縦解像度
#define SCREEN_MOVEW	(SCREEN_W - (128-32))	//< 画面の横解像度の移動量
#define SCREEN_MOVEH	(SCREEN_H - (196-32))	//< 画面の縦解像度の移動量
#define SCREEN_HALFH	(SCREEN_H / 2)	//< 画面の縦解像度の半分
#define	SCREEN_HALFW	(SCREEN_W / 2)	//< 画面の横解像度の半分
#define	SCREEN_DEPTH	(32)	//< １ドットあたりのビット数

extern int gGameCnt;	// ゲーム中カウンタ（毎フレーム+1）
