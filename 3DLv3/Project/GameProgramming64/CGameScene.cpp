#include "CGameScene.h"
#include "CCharacter3.h"
#include "CTaskManager.h"
#include "CSceneManager.h"
#include "CCollisionManager.h"
#include "CCube.h"
#include "CCamera.h"
#include "Paladin.h"
#include "CUfo.h"
#include "CRancher.h"
#include "CCyborg.h"
#define TIME_LIMIT 1800 * 60  //制限時間 (秒数 * FPS)
#define TARGET_HUMAN_COUNT 10  //人間の目標数
#define TARGET_ANIMAL_COUNT 10 //動物の目標数
//TODO:(後で消す)現状objファイルはシェーダを使っていないので描画が重い 
//背景モデルデータの指定
//#define MODEL_BACKGROUND "res\\sky.obj", "res\\sky.mtl"
//#define MODEL_BACKGROUND "res\\WestTown\\WestTown.obj", "res\\WestTown\\WestTown.mtl"
#define MODEL_BACKGROUND "res\\WestTown\\testWestTown.obj", "res\\WestTown\\testWestTown.mtl" //軽量版

CGameScene::CGameScene()
	: CSceneBase(EScene::eGame)
	, mTime(TIME_LIMIT)
{
}
CGameScene::~CGameScene()
{
	delete mpUi;
	mpUi = nullptr;
	delete mpBoundary;
	mpBoundary = nullptr;
}
void CGameScene::Load()
{
	//課題 背景モデルデータの読み込み
	mBackGround.Load(MODEL_BACKGROUND);
	//キャラクタのインスタンス作成
	CCharacter3* character = new CCharacter3();
	//キャラクタのモデルの設定
	character->Model(&mBackGround);
	mPlayer.Load(MODEL_FILE);
	//CXPlayer* xchar = new CXPlayer();
	//xchar->Init(&mPlayer);
	//xchar->Position(CVector(1.0f, 0.0f, 0.0f));
	CUfo* ufo = new CUfo();
	ufo->Init(&mPlayer);
	ufo->Position(CVector(1.0f, 40.0f, 0.0f));

	//メッシュコライダを生成する
	mColliderMesh.Set(nullptr, nullptr, &mBackGround);


	//CPaladin* paladin = new CPaladin(CVector(0.0f, 5.0f, -9.0f));
	CRancher* rancher = new CRancher(CVector(30.0f, 50.0f, 20.0f));
	CCyborg* cyborg = new CCyborg(CVector(0.0f, 5.0f, 0.0f));

	/*CCharacter3* cube = new CCube();
	cube->Position(CVector(0.0f, 0.0f, -9.0f));
	cube->Scale(CVector(10.0f, 0.5f, 10.0f));*/

	//ステージの境界を生成
	mpBoundary = new CStageBoundary(CVector(0.0f, 5.0f, -9.0f), 500.0f);


	//カメラ位置の設定
	CCamera::Instance()->Scale(CVector(0.0f, 1.0f, -7.0f));

	//UIの生成
	mpUi = new CUi();
	//クリア目標人数の設定
	mpUi->SetTargetCount(TARGET_HUMAN_COUNT, TARGET_ANIMAL_COUNT);
	
}
void CGameScene::Update()
{
	//カメラの設定
	//gluLookAt(1.0f, 2.0f, 10.0f,
	//	0.0f, 2.0f, 0.0f,
	//	0.0f, 1.0f, 0.0f);

	//削除フラグが立っているタスクを削除
	CTaskManager::Instance()->Delete();

	//全キャラクタの更新
	CTaskManager::Instance()->Update();

	//衝突処理の呼び出し
	CTaskManager::Instance()->Collision();

	//カメラの更新
	CCamera::Instance()->Update();

	//全キャラクタの描画
	CTaskManager::Instance()->Render();

	//コライダの描画
	CCollisionManager::Instance()->Render();

	//ステージの境界線更新
	mpBoundary->Update();

	//時間を減らす
	mpUi->Time(mTime--);

	//UIの描画
	mpUi->Render();

}

