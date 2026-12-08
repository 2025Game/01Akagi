#ifndef CGAMECLEARSCENE_H
#define CGAMECLEARSCENE_H
#include "CSceneBase.h"
#include "CTexture.h"
#include "CInput.h"
//ゲームオーバーシーン
class CGameClearScene :public CSceneBase
{
public:
	CGameClearScene();
	~CGameClearScene();
	//シーン読み込み
	void Load();
	//シーンの更新処理
	void Update();
private:
	CTexture mGameClearTextTexture; //ゲームオーバー文字の画像
	CTexture mBackGroundTexture;   //背景画像

	CInput mInput;
	int mTime;  //前のシーンからの入力の誤爆を防ぐタイマー
};

#endif // !CGAMECLEARSCENE_H
