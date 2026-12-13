#ifndef CSTAGE_BOUNDARY_H
#define CSTAGE_BOUNDARY_H
#include "CCharacter3.h"

class CStageBoundary 
{
public:
	CStageBoundary(const CVector& center ,float radius);
	void Update();

	//有効フラグの設定
	void Enabled(bool enabled);

private:
	int mBillBoardNum = 50;   //TODO:後で消す　テスト用
	CVector mStageCenterPos;  //ステージの中心の座標
	float mStageRadius;       //ステージの半径
	

	bool mEnabled; //有効フラグ
};

#endif // ! CSTAGE_BOUNDARY_H
