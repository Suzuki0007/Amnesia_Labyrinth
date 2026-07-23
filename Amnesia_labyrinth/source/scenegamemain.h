#pragma once
#include "scenebase.h"
#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "mymath.h"
#include "gamepad.h" // ゲームパッドの情報
#include "player1,2.h"	// プレイヤーと敵の定義
#include "enemy.h"	// 敵の定義
#include "core.h"	// コアの定義
#include "item.h"	// アイテムの定義
#include "punch.h"	// パンチの定義

class SceneGameMain : public SceneBase
{
public:
	SceneGameMain();// コンストラクタ
	virtual ~SceneGameMain(); // デストラクタ

	void Input() override; // 入力処理
	void Process() override; // 処理
	void Draw() override; // 描画処理

	int IsHitPlayer(int chr1, int chr2);
	void HitCheckPlayer1ToPlayer2(int mx, int my);
	bool IsHitCircleRect(int cx, int cy, int r, int rx, int ry, int rw, int rh);
	void HitCheckCoreEnemy();

	// 2つの線分(p1-p2, p3-p4)が交差しているか判定
	bool IsLineIntersect(float x1, float y1, float x2, float y2,
		float x3, float y3, float x4, float y4);

	// 線分(x1,y1)-(x2,y2)と矩形(rx,ry,rw,rh)の当たり判定関数
	bool IsHitLineRect(float x1, float y1, float x2, float y2, int rx, int ry, int rw, int rh);


	int IsHitPunchEnemy(int punchIdx, int enemyIdx);

	//パンチと敵の当たり判定
	void HitCheckPunchEnemy();

	// プレイヤー1と敵の当たり判定
	int IsHitPlayer1Enemy(int playerIdx, int enemyIdx);

	//プレイヤー1と弾の当たり判定
	void HitCheckPlayer1Enemy();

	// プレイヤー2と弾の当たり判定
	void HitCheckPlayer2Enemy();

	void HitCheckLineEnemy(float x1, float y1, float x2, float y2);

	//アイテムと線分の当たり判定
	void HitCheckLineItem(float x1, float y1, float x2, float y2);


public:
	int delayCnt = 0; // 当たり判定用のカウンタ
	int _gScore;			// スコア
	int _gGameCnt;		// ゲーム中カウンタ（毎フレーム+1）

protected:
	int _cgBg_enemy; //背景画像
	int _cgBg_HP01; //HP1の時の背景画像
	int	_cgBg_HP02; //HP2の時の背景画像
	int	_cgBg_HP03; //HP3の時の背景画像
	int	_cgBg_HP04; //HP4の時の背景画像
	int _cgBg_HP05; //HP5の時の背景画像（ステージクリア時の背景画像）

	int _cgBg_HP01UI;//1つ目のHPUI(後ろ)
	int _cgBg_HP02UI;//2つ目のHPUI(後ろ)
	int _cgBg_HP03UI;//3つ目のHPUI(後ろ)
	int _cgBg_HP04UI;//4つ目のHPUI(後ろ)
	int _cgBg_HP05UI;//5つ目のHPUI(後ろ)

	int _HP01UI;// 1つ目のHPUI(前)
	int _HP02UI;// 2つ目のHPUI(前)
	int _HP03UI;// 3つ目のHPUI(前)
	int _HP04UI;// 4つ目のHPUI(前)
	int _HP05UI;// 5つ目のHPUI(前)

	int _ItemUI01_BG; // アイテムUIの背景画像
	int _ItemUI02_BG; // アイテムUIの背景画像
	int _ItemUI03_BG; // アイテムUIの背景画像

	int _ItemUI01; // アイテムUIの背景画像
	int _ItemUI02; // アイテムUIの背景画像
	int _ItemUI03; // アイテムUIの背景画像

	int _shandle;//BGMのシーンハンドル

	int _gNewScene; // 現在のシーンを指すポインタ

};

