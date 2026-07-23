#pragma once	// .hの先頭に記述。#includeでこのファイルを何度読み込みしても、1度しか読み込まない
#include "scenebase.h"
#include "gamepad.h"

extern GamePad gPad;	// ゲームパッドの情報

void ChangeScene(SceneBase* scene);	// シーンを切り替える

void GameMain();	// gamemain.cpp に実体を記述

