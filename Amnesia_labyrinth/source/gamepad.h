#pragma once
class GamePad
{
public:
	GamePad(); // コンストラクタ
	virtual ~GamePad(); // デストラクタ

	virtual void Input();

	int _key; // キー入力の情報
	int _trg; // トリガ入力の情報
	int _rel; // リリース入力の情報

	struct MULTIPAD
	{
		int _key; // キー入力の情報
		int _trg; // トリガ入力の情報
		int _rel; // リリース入力の情報
	};
	static constexpr int MUTIPAD_MAX = 17; // 最大て、パッド16個 + キ－ボードの17個
	MULTIPAD _m[MUTIPAD_MAX]; // マルチパッドの情報
};

