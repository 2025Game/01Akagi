#ifndef CGAMEOVERSCENE_H
#define CGAMEOVERSCENE_H
#include "CSceneBase.h"
#include "CTexture.h"
#include "CInput.h"
#include "CFont.h"
//ゲームオーバーシーン
class CGameOverScene :public CSceneBase
{
public:
	CGameOverScene();
	~CGameOverScene();
	//シーン読み込み
	void Load();
	//シーンの更新処理
	void Update();
private:
	CTexture mGameOverTextTexture; //ゲームオーバー文字の画像
	CTexture mBackGroundTexture;   //背景画像

	CInput mInput;
	int mTime;    //前のシーンからの入力の誤爆を防ぐタイマー
};

#endif // !CGAMEOVERSCENE_H
