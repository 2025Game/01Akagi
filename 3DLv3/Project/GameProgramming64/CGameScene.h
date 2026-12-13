#ifndef CGAMESCENE_H
#define CGAMESCENE_H
#include "CSceneBase.h"
#include "CModel.h"
#include "CModelX.h"
#include "CXCharacter.h"
#include "CXPlayer.h"
#include "CColliderMesh.h"
#include "CStageBoundary.h"
#include "CUi.h"
#include "CInput.h"
//ゲームシーン
class CGameScene :public CSceneBase
{
public:
	CGameScene();
	~CGameScene();
	//シーン読み込み
	void Load();
	//シーンの更新処理
	void Update();
private:
	CModel mBackGround; //背景モデル
	CModel Town;
	CModelX mPlayer;

	CColliderMesh mColliderMesh; //メッシュコライダ
	CColliderMesh mTownMwsh;

	//ステージの境界線
	CStageBoundary* mpBoundary;


	CUi* mpUi;
	int mTime;  //制限時間

	CInput mInput;

};
#endif