#include "item.h"
#include "winmain.h"	// 画面設定

int cgItem;	// アイテムの画像

ITEM item[ITEM_MAX];

struct ITEMSCENARIO ItemScenario[] =
{
//5400frameまでのタイムラインをつくる 
//{ 出現するframe数, 0(固定), x座標, -32(固定)}
// x座標は128以上1728以下

	{  300, 0, 1500, -32 },
	{  1200, 0, 600, -32 },
	{  1800, 0, 1400, -32 },
	{  2000, 0, 600, -32 },
	{  2500, 0, 400, -32 },
	{  2800, 0, 860, -32 },
	{  3200, 0, 400, -32 },
	{  3800, 0, 1000, -32 },
	{  4000, 0, 1200, -32 },
	{  4500, 0, 300, -32 },
	{  4800, 0, 600, -32 },
	{  5000, 0, 1000, -32 },
	{  5200, 0, 500, -32 },
	{  5400, 0, 1200, -32 },

	{-1}, //最後はgamecnt = -1
};

int AddItem(int type, int x, int y)
{
	int i;
	// 使っていない配列を探す
	for (i = 0; i < ITEM_MAX; i++)
	{
		if (item[i].use == 0)
		{
			// 使っていない。ここを使う
			item[i].use = 1;
			item[i].x = x;
			item[i].y = y;
			item[i].w = 64;
			item[i].h = 96;
			item[i].animcnt = 0;
			item[i].pos = VGet(x, y, 0);

			//type別初期化
			item[i].type = type;
			switch (type)
			{
			case 0:	// type0: 下に行く
				item[i].spd_x = 0;
				item[i].spd_y = 4;
				break;
			case 1:
				break;
			case 2:
				break;
			}
			return i;	// 追加した弾の配列番号を返す
		}
	}
	return -1;	// 追加できなかった場合は-1を返す
}

// アイテムの初期化
void InitItem() {
	int i;
	//アイテムの初期化処理
	for (i = 0; i < ITEM_MAX; i++)
	{
		item[i].use = 0;	// 全配列を未使用にする
	}

	cgItem = LoadGraph("res/item_01_01.png"); // アイテムの画像を読み込む

}

// アイテムの初期化
void ScenarioItem(int currentFrame) {
	static int i = 0; // シナリオインデックス

	// シナリオが終端に達した場合、最初に戻る
	if (ItemScenario[i].gamecnt == -1) {
		i = 0; // シナリオの最初に戻る
	}

	// 現在のフレームに対応するアイテムを出現させる
	while (ItemScenario[i].gamecnt != -1 && ItemScenario[i].gamecnt <= currentFrame) {
		int result = AddItem(ItemScenario[i].type, ItemScenario[i].x, ItemScenario[i].y);
		if (result == -1) {
			// アイテムの追加に失敗した場合、ループを終了
			printf("Error: Failed to add item at index %d\n", i);
			break;
		}

		i++;

		// シナリオが終端に達した場合、最初に戻る
		if (ItemScenario[i].gamecnt == -1) {
			i = 0;
		}
	}
}


//アイテムの移動
void MoveItem()
{
	int i;

	//弾の移動
	for (i = 0; i < ITEM_MAX; i++)
	{
		//この弾は使用中か？
		if (item[i].use == 1)
		{
			switch (item[i].type)
			{
			case 0:	// type0: 下に行く
			{
				// 敵の移動処理
				item[i].y += item[i].spd_y;

				// 画面下に出る判定
				if (item[i].y > SCREEN_H)
				{
					item[i].use = 0; 		// 位置をランダム化
				}
				break;
			}
			}
			item[i].animcnt++;	// アニメカウンタを+1
		}
	}
}

//アイテムの描画
void DrawItem()
{
	int i;
	for (i = 0; i < ITEM_MAX; i++)
	{
		if (item[i].use == 1)
		{
			// アイテムの描画
			DrawGraph(item[i].x, item[i].y, cgItem, TRUE);
		}
	}
}