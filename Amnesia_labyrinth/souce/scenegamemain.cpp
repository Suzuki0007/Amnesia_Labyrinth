#include "DxLib.h"
#include "winmain.h"
#include "gamemain.h"
#include "scenegamemain.h"
#include "scenegameover.h"
#include "mymath.h"
#include "gamepad.h" // ゲームパッドの情報
#include "player1,2.h"	// プレイヤーと敵の定義
#include "enemy.h"	// 敵の定義
#include "core.h"	// コアの定義
#include "item.h"	// アイテムの定義
#include "punch.h"	// パンチの定義
#include "scenestageclear.h" // ゲームオーバーシーン

// コンストラクタ
SceneGameMain::SceneGameMain() : SceneBase()
{
	_gNewScene = NULL;	//次のシーンを初期化する
	//gScene = new SceneGameTitle();	// 最初のシーンをタイトルにする

	// 背景(敵)の読み込み
	_cgBg_enemy = LoadGraph("res/bg_enemy_01.png");

	// HP1の時の背景画像の読み込み
	_cgBg_HP01 = LoadGraph("res/bg_HP01_01_01.png");

	// HP2の時の背景画像の読み込み
	_cgBg_HP02 = LoadGraph("res/bg_HP02_02_01.png");

	// HP3の時の背景画像の読み込み
	_cgBg_HP03 = LoadGraph("res/bg_HP03_03_01.png");

	// HP4の時の背景画像の読み込み
	_cgBg_HP04 = LoadGraph("res/bg_HP04_04_01.png");

	//HP1のUI(後ろ)
	_cgBg_HP01UI = LoadGraph("res/HPUI_bg.png");
	//HP2のUI(後ろ)
	_cgBg_HP02UI = LoadGraph("res/HPUI_bg.png");
	//HP3のUI(後ろ)
	_cgBg_HP03UI = LoadGraph("res/HPUI_bg.png");
	//HP4のUI(後ろ)
	_cgBg_HP04UI = LoadGraph("res/HPUI_bg.png");
	//HP5のUI(後ろ)
	_cgBg_HP05UI = LoadGraph("res/HPUI_bg.png");


	//HP1のUI(前)
	_HP01UI = LoadGraph("res/HPUI.png");
	//HP2のUI(前)
	_HP02UI = LoadGraph("res/HPUI.png");
	//HP3のUI(前)
	_HP03UI = LoadGraph("res/HPUI.png");
	//HP4のUI(前)
	_HP04UI = LoadGraph("res/HPUI.png");
	//HP5のUI(前)
	_HP05UI = LoadGraph("res/HPUI.png");


	//同時アクションゲージ1のUI(後ろ)
	_ItemUI01_BG = LoadGraph("res/itemui_BG.png");
	//同時アクションゲージ2のUI(後ろ)
	_ItemUI02_BG = LoadGraph("res/itemui_BG.png");
	//同時アクションゲージ3のUI(後ろ)
	_ItemUI03_BG = LoadGraph("res/itemui_BG.png");


	//同時アクションゲージ1のUI(前)
	_ItemUI01 = LoadGraph("res/itemui.png");
	//同時アクションゲージ2のUI(前)
	_ItemUI02 = LoadGraph("res/itemui.png");
	//同時アクションゲージ3のUI(前)
	_ItemUI03 = LoadGraph("res/itemui.png");

	// ゲーム中BGMの読み込み
	_shandle = LoadSoundMem("res/gamemain.mp3");
	PlaySoundMem(_shandle, DX_PLAYTYPE_LOOP); // ゲーム中BGMの再生

	//ゲーム情報の初期化
	_gScore = 0;		// スコア
	_gGameCnt = 0;	// ゲーム中カウンタ

	//プレイヤーの初期化
	InitPlayer();	// プレイヤー1とプレイヤー2の初期化

	// 弾の初期化
	InitEnemy();	// 弾情報の初期化

	//コアの初期化
	InitCore();	// コア情報の初期化

	//アイテムの初期化
	InitItem();	// アイテム情報の初期化

	//パンチの初期化
	InitPunch(0, 0);	// パンチ情報の初期化

	// その他の初期化
	damageCnt = 0;
	delayCnt = 0;
}

// デストラクタ
SceneGameMain::~SceneGameMain()
{
	//// ここで必要なリソースの解放を行う
	//DeleteGraph(_cgBg); // 背景画像の解放
	StopSoundMem(_shandle); // BGMの停止
	DeleteSoundMem(_shandle); // BGMのサウンドハンドルの解放
}

// 入力処理
void SceneGameMain::Input()
{
	// 何もしない
}


//プレイヤの当たり判定
int SceneGameMain::IsHitPlayer(int chr1, int chr2)
{
	return IsHitBox(
		player[chr1].pos.x + player[chr1].cx, player[chr1].pos.y + player[chr1].cy, player[chr1].w, player[chr1].h,
		player[chr2].pos.x + player[chr2].cx, player[chr2].pos.y + player[chr2].cy, player[chr2].w, player[chr2].h
	);
}

//プレイヤー1とプレイヤー2の当たり判定
void SceneGameMain::HitCheckPlayer1ToPlayer2(int mx, int my)
{
	int i, j;

	// プレイヤー同士の当たり判定
	for (i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_PLAYER1 || player[i].type == PLAYER_TYPE_PLAYER2)
		{
			for (j = i + 1; j < PLAYER_MAX; j++)
			{
				if (player[j].type == PLAYER_TYPE_PLAYER1 || player[j].type == PLAYER_TYPE_PLAYER2)
				{
					// プレイヤー同士の当たり判定
					if (IsHitPlayer(i, j)) {
						//キャラ1がキャラ2に当たったら前の位置に戻す
						player[i].pos.x = player[i].old_x;	// キャラ1を前の位置に戻す
						player[i].pos.y = player[i].old_y;	// キャラ1を前の位置に戻す
						// キャラ2がキャラ1に当たったら前の位置に戻す
						player[j].pos.x = player[j].old_x;	// キャラ2を前の位置に戻す
						player[j].pos.y = player[j].old_y;	// キャラ2を前の位置に戻す
					}
				}
			}
		}
	}
}

bool SceneGameMain::IsHitCircleRect(int cx, int cy, int r, int rx, int ry, int rw, int rh)
{
	// 円の中心から矩形の最近点までの距離を計算
	int closestX = max(rx, min(cx, rx + rw));
	int closestY = max(ry, min(cy, ry + rh));
	// 最近点と円の中心の距離を計算
	int distX = cx - closestX;
	int distY = cy - closestY;
	// 距離が半径以下なら当たり
	return (distX * distX + distY * distY) <= (r * r);
}

//コアと敵の当たり判定
void SceneGameMain::HitCheckCoreEnemy()
{
	for (int i = 0; i < CORE_MAX; i++) {
		if (core[i].use == 1) {
			int cx = core[i].x;
			int cy = core[i].y;
			int cr = core[i].r;
			for (int j = 0; j < ENEMY_MAX; j++) {
				if (enemy[j].use == 1) {
					if (IsHitCircleRect(cx, cy, cr, enemy[j].x, enemy[j].y, enemy[j].w, enemy[j].h)) {
						if (delayCnt >= 8) {
							// コアは消さず、敵だけ消す
							enemy[j].use = 0;
							delayCnt = 0;
							//コアのHPを1減らす
							core[i].HP -= 1; 
						}
						delayCnt++;
					}
				}
			}
		}
	}
}

// パンチと敵の当たり判定
int SceneGameMain::IsHitPunchEnemy(int punchIdx, int enemyIdx)
{
	return IsHitBox(
		punch[punchIdx].pos.x, punch[punchIdx].pos.y, punch[punchIdx].w, punch[punchIdx].h,
		enemy[enemyIdx].x, enemy[enemyIdx].y, enemy[enemyIdx].w, enemy[enemyIdx].h
	);
}

// パンチと敵の当たり判定
void SceneGameMain::HitCheckPunchEnemy()
{
	int i, j;

	if(damageCnt > 0)
	{
		return;
	}

	for(i = 0; i < ENEMY_MAX; i++)
	{
		if(enemy[i].use == 1)
		{
			for(j = 0; j < PUNCH_MAX; j++)
			{
				if(punch[j].use == 1)
				{
					if(IsHitPunchEnemy(j, i) != 0 && enemy[i].isHitByPunch == 0)
					{
						enemy[i].HP = enemy[i].HP - 1; // 敵のHPを1減らす
						enemy[i].isHitByPunch = 1;     // このパンチで既にヒットしたことを記録
						if(enemy[i].HP <= 0)
						{
							enemy[i].use = 0; // HPが0以下なら敵を消す
						}
						break; // 1回当たったらループを抜ける
					}
				}
			}
		}
	}
}	



// 2つの線分(p1-p2, p3-p4)が交差しているか判定
bool SceneGameMain::IsLineIntersect(float x1, float y1, float x2, float y2,
	float x3, float y3, float x4, float y4)
{
	float s1_x = x2 - x1; // 線分1のx
	float s1_y = y2 - y1; // 線分1のy
	float s2_x = x4 - x3; // 線分2のx
	float s2_y = y4 - y3; // 線分2のy

	float d = (-s2_x * s1_y + s1_x * s2_y); // 2つの線分の方向ベクトルの外積
	if (d == 0) return false; // 平行

	float s = (-s1_y * (x1 - x3) + s1_x * (y1 - y3)) / d; // 線分1のパラメータ
	float t = (s2_x * (y1 - y3) - s2_y * (x1 - x3)) / d; // 線分2のパラメータ

	return (s >= 0 && s <= 1 && t >= 0 && t <= 1); // 交差しているかどうか
}

// 線分(x1,y1)-(x2,y2)と矩形(rx,ry,rw,rh)の当たり判定関数
bool SceneGameMain::IsHitLineRect(float x1, float y1, float x2, float y2, int rx, int ry, int rw, int rh)
{
	// 矩形の4辺を線分として判定
	float left = rx; // 矩形の左端
	float right = rx + rw; // 矩形の右端
	float top = ry; // 矩形の上端
	float bottom = ry + rh; // 矩形の下端

	// 1. 線分が矩形の内部に始点または終点を持つ場合
	if ((x1 >= left && x1 <= right && y1 >= top && y1 <= bottom) ||
		(x2 >= left && x2 <= right && y2 >= top && y2 <= bottom)) {
		return true;
	}

	// 2. 線分と矩形の各辺との交差判定
	// 上辺
	if (IsLineIntersect(x1, y1, x2, y2, left, top, right, top)) return true;
	// 下辺
	if (IsLineIntersect(x1, y1, x2, y2, left, bottom, right, bottom)) return true;
	// 左辺
	if (IsLineIntersect(x1, y1, x2, y2, left, top, left, bottom)) return true;
	// 右辺
	if (IsLineIntersect(x1, y1, x2, y2, right, top, right, bottom)) return true;

	return false;
}

// プレイヤー1と敵の当たり判定
int SceneGameMain::IsHitPlayer1Enemy(int playerIdx, int enemyIdx)
{
	return IsHitBox(
		player[playerIdx].pos.x + player[playerIdx].cx, player[playerIdx].pos.y + player[playerIdx].cy, player[playerIdx].w, player[playerIdx].h,
		enemy[enemyIdx].x, enemy[enemyIdx].y, enemy[enemyIdx].w, enemy[enemyIdx].h
	);
}

//プレイヤー1と弾の当たり判定
void SceneGameMain::HitCheckPlayer1Enemy()
{
	int i, j;
	int hit = 0; // 当たり判定フラグ
	int playerIdx1 = -1;

	// 無敵中かどうかの判定は player[playerIdx] で行う
	if (damageCnt > 0)
	{
		return;
	}

	for (i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_PLAYER1)
		{
			playerIdx1 = i;
			break;
		}
	}
	if (playerIdx1 == -1) { return; }



	// プレイヤーの当たり判定用座標
	int px = player[playerIdx1].pos.x;
	int py = player[playerIdx1].pos.y;
	int pw = player[playerIdx1].w;
	int ph = player[playerIdx1].h;

	for (i = 0; i < ENEMY_MAX; i++)
	{
		// この弾は使用中か？
		if (enemy[i].use == 1)
		{
			// プレイヤーと敵の当たり判定
			if (IsHitBox(
				px, py, pw, ph, enemy[i].x, enemy[i].y, enemy[i].w, enemy[i].h
			) != 0)
			{
				hit = 1;	// 当たり判定フラグを立てる
				enemy[i].use = 0;

			}
		}

	}
	if (hit)
	{
		//SetAllPlayerHitNoCnt();		// プレイヤーの無敵時間
		damageCnt = 180;	// プレイヤーの無敵時間をセット
	}
}

// プレイヤー2と弾の当たり判定
void SceneGameMain::HitCheckPlayer2Enemy() {
	int i;
	int hit = 0; // 当たり判定フラグ
	int playerIdx2 = -1;

	// 無敵中かどうかの判定は player[playerIdx] で行う
	if (damageCnt > 0)
	{
		return;
	}

	for (i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_PLAYER2)
		{
			playerIdx2 = i;	// プレイヤーの配列番号を取得
			break;
		}
	}
	if (playerIdx2 == -1) { return; }	// プレイヤーがいない場合は終了
	// プレイヤーの当たり判定用座標
	int px = player[playerIdx2].pos.x;
	int py = player[playerIdx2].pos.y;
	int pw = player[playerIdx2].w;
	int ph = player[playerIdx2].h;



	for (i = 0; i < ENEMY_MAX; i++)
	{
		// この弾は使用中か？
		if (enemy[i].use == 1)
		{
			// プレイヤーと敵の当たり判定
			if (enemy[i].use == 1
				&& IsHitBox(px, py, pw, ph, enemy[i].x, enemy[i].y, enemy[i].w, enemy[i].h
				) != 0)
			{
				hit = 1;	// 当たり判定フラグを立てる
				enemy[i].use = 0;
			}
		}
	}
	if (hit)
	{
		damageCnt = 180;	// プレイヤーの無敵時間をセット
	}
}

// DrawLineと敵との判定
void SceneGameMain::HitCheckLineEnemy(float x1, float y1, float x2, float y2) {
	if (damageCnt > 0) {
		return; // 無敵中は当たり判定しない
	}

	int hit = 0; // 当たり判定フラグ
	for (int i = 0; i < ENEMY_MAX; i++) {
		if (enemy[i].use == 1) {
			if (IsHitLineRect(x1, y1, x2, y2, enemy[i].x, enemy[i].y, enemy[i].w, enemy[i].h)) {
				// 当たった処理
				hit = 1; // 当たり判定フラグを立てる
				enemy[i].use = 0;
			}
		}
	}
	if (hit)
	{
		damageCnt = 180; // プレイヤーの無敵時間をセット
		//SetAllPlayerHitNoCnt();		// プレイヤーの無敵時間
	}
}

//アイテムと線分の当たり判定(同時アクションゲージの実装）
void SceneGameMain::HitCheckLineItem(float x1, float y1, float x2, float y2) {
	int hit = 0; // 当たり判定フラグ
	for (int i = 0; i < ITEM_MAX; i++)
	{
		if (item[i].use == 1) 
		{
			if (IsHitLineRect(x1, y1, x2, y2, item[i].x, item[i].y, item[i].w, item[i].h))
			{
				// 当たった処理
				item[i].use = 0;// アイテムを消す
				core->gauge++; // コアのゲージを1増やす 
				if (core->gauge >= core->gauge_max) //ゲージが3以上になりそうなら
				{
					core->gauge = core->gauge_max; // ゲージを3にする
				}
			}
		}
	}
}




// 処理
void SceneGameMain::Process() {



	if (core->HP < 5 && core->HP > 0)//HPが1～ 4の間はゲームを続ける
	{

		// プレイヤーの移動
		MovePlayer();	// プレイヤー1とプレイヤー2の移動

		// 弾の出現（1フレームに1回だけ呼ぶ）
		ScenarioEnemy(gGameCnt);

		// 敵の移動
		MoveEnemy();

		//アイテムの出現（1フレームに1回だけ呼ぶ）
		ScenarioItem(gGameCnt);

		//アイテムの移動
		MoveItem();

		// パンチの移動
		MovePlayerPunch();

		// パンチと敵の当たり判定
		HitCheckPunchEnemy();

		// プレイヤー同士の当たり判定
		HitCheckPlayer1ToPlayer2(0, 0);

		// 1プレイヤーと弾の当たり判定
		HitCheckPlayer1Enemy();

		// 2プレイヤーと弾の当たり判定
		HitCheckPlayer2Enemy();

		// コアと敵の当たり判定
		HitCheckCoreEnemy();

		//同時アクションの処理
		ProcessCore(); 

		// ゲーム中カウンタ＋1（1フレームに1回だけ増やす）
		gGameCnt++;
	}
	else if(core->HP <= 0) //gameover時
	{
		
		gGameCnt = 0;  // シナリオカウンタのリセット

		SceneBase* scene = new SceneGameOver(); // シーンをゲームメインに切り替え
		ChangeScene(scene); // シーンを変更
	}
	else if (core->HP >= 5)
	{//HPが5以上の時、ステージクリアかつゲームクリア
		SceneBase* scene = new SceneStageClear(); // シーンをゲームメインに切り替え
		ChangeScene(scene); // シーンを変更
	}
}

// 描画処理
void SceneGameMain::Draw() {


	if (core->HP > 0) {// コアが生きている場合の描画
		if (core->HP == 1) {// HP1の時の背景画像を表示
			DrawGraph(0, 0, _cgBg_HP01, TRUE);
		}
		else if (core->HP == 2) {// HP2の時の背景画像を表示
			DrawGraph(0, 0, _cgBg_HP02, TRUE);
		}
		else if (core->HP == 3) {// HP3の時の背景画像を表示
			DrawGraph(0, 0, _cgBg_HP03, TRUE);
		}
		else if (core->HP == 4) {// HP4の時の背景画像を表示
			DrawGraph(0, 0, _cgBg_HP04, TRUE);
		}
	}



	//HP背景(敵)の描画
	DrawGraph(0, 0, _cgBg_enemy, TRUE);

	DrawGraph(384, 968, _cgBg_HP01UI, TRUE);
	DrawGraph(464, 968, _cgBg_HP02UI, TRUE);
	DrawGraph(544, 968, _cgBg_HP03UI, TRUE);
	DrawGraph(624, 968, _cgBg_HP04UI, TRUE);
	DrawGraph(704, 968, _cgBg_HP05UI, TRUE);

	DrawGraph(1088, 968, _ItemUI01_BG, TRUE);
	DrawGraph(1168, 968, _ItemUI01_BG, TRUE);
	DrawGraph(1248, 968, _ItemUI01_BG, TRUE);


	if (core->HP > 0) {// コアが生きている場合の描画
		if (core->HP == 1) {// HP1の時のUI
			DrawGraph(384, 968, _HP01UI, TRUE);
		}
		else if (core->HP == 2) {// HP2の時のUI
			DrawGraph(384, 968, _HP01UI, TRUE);
			DrawGraph(464, 968, _HP02UI, TRUE);
		}
		else if (core->HP == 3) {// HP3の時のUI
			DrawGraph(384, 968, _HP01UI, TRUE);
			DrawGraph(464, 968, _HP02UI, TRUE);
			DrawGraph(544, 968, _HP03UI, TRUE);
		}
		else if (core->HP == 4) {// HP4の時の背UI
			DrawGraph(384, 968, _HP01UI, TRUE);
			DrawGraph(464, 968, _HP02UI, TRUE);
			DrawGraph(544, 968, _HP03UI, TRUE);
			DrawGraph(624, 968, _HP04UI, TRUE);
		}
	}

	if (core -> gauge == 1) {//ゲージが1の時のUI
		DrawGraph(1088, 968, _ItemUI01, TRUE);
	}
	else if (core->gauge == 2) {//ゲージが2の時のUI
		DrawGraph(1088, 968, _ItemUI01, TRUE);
		DrawGraph(1168, 968, _ItemUI02, TRUE);
	}
	else if (core->gauge == 3) {//ゲージが3の時のUI
		DrawGraph(1088, 968, _ItemUI01, TRUE);
		DrawGraph(1168, 968, _ItemUI02, TRUE);
		DrawGraph(1248, 968, _ItemUI03, TRUE);
	}

	// 開発者用
	//DrawFormatString(10, 130, GetColor(255, 0, 0), "damageCnt (isBlink判定直前) = %d, addr = %p", damageCnt, &damageCnt);

	//Sceneの描画呼び出し
	//gScene->Draw();	// Sceneの描画処理を呼び出す

	// キャラクタ間のベクトル/スカラ表示（キャラ２体分ずつ）
	int i;
	int first = -1, second = -1;
	for (i = 0; i < PLAYER_MAX; i++)
	{
		if (player[i].type == PLAYER_TYPE_NONE) { continue; }
		if (first == -1)
		{
			first = i;
		}
		else
		{
			second = i;

			float p1x = player[first].pos.x;
			float p1y = player[first].pos.y;
			float p2x = player[second].pos.x;
			float p2y = player[second].pos.y;

			HitCheckLineEnemy(p1x, p1y, p2x, p2y);

			HitCheckLineItem(p1x, p1y, p2x, p2y);
			// 開発者用
			//DrawFormatString(300, 150, GetColor(255, 0, 0), "gaugeの挙動:%d", core->gauge);


			// どちらかが無敵中なら両方点滅
			bool isBlink = (damageCnt > 0);

			//開発者用
			//DrawFormatString(10, 150, GetColor(255, 0, 0), "damageCnt (isBlink判定直前) = %d, addr = %p", damageCnt, &damageCnt);

			if ((isBlink == false) || ((damageCnt % 10 < 7))) {
				//開発者用
				//DrawFormatString(10, 200, GetColor(255, 0, 0), "p1x=%f p1y=%f p2x=%f p2y=%f", p1x, p1y, p2x, p2y);

				// 線分の描画
				DrawLine(p1x, p1y, p2x, p2y, GetColor(255, 255, 0), 10);
			}

			first = -1;
			second = -1;
		}
	}


	// 開発用
	//DrawFormatString(0, 0, GetColor(255, 255, 255), "gCharaSelect = %d", gPlayerSelect);

	DrawPlayer();	// プレイヤーの描画

	DrawEnemy();	// 敵の描画

	DrawCore();	// コアの描画

	DrawItem();	// アイテムの描画

	DrawPunch();	// パンチの描画
}

