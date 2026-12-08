#pragma once
#include <memory>
#include "EScene.h"
#include "CSceneBase.h"
#include "CTitleScene.h"
#include "CGameScene.h"
#include "CGameOverScene.h"
#include "CGameClearScene.h"
/*
シーンマネージャ
シーンの管理
*/
class CSceneManager
{
public:
	CSceneManager();
	~CSceneManager();
	static CSceneManager* Instance();

	void Update();
	void ChangeScene(EScene scene);
private:
	//シーンのインスタンスを保持するスマートポインタ
	std::unique_ptr<CSceneBase> mpScene;
	std::unique_ptr<CSceneBase> mpNextScene;  //変更する次のシーンを格納する

	static CSceneManager* spInstance;

};