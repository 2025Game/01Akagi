#include "CStageBoundary.h"
#include "CBillBoard.h"
#include "CUfo.h"
#include "CSceneManager.h"
#include "Utility.h"

CStageBoundary::CStageBoundary(const CVector& center, float radius)
	:mEnabled(true)
{
	mStageCenterPos = center;
	mStageRadius = radius;

	float x, z, norm;

	//指定した円状の点にビルボードをつくる（テスト用）
	for (int i = 0; i < mBillBoardNum; i++)
	{
		do {
			x = Utility::random(-1.0f, 1.0f);
			z = Utility::random(-1.0f, 1.0f);
			norm = sqrt(x * x + z * z);
		} while (norm == 0.0f);  //0は除外する

		//何倍するとrdiusになるかを計算
		float scale = radius / norm;

		x *= scale;
		z *= scale;

		mStageCenterPos.Y(0.0f);
		CVector pos = mStageCenterPos + CVector(x, 0.0f, z);
		new CBillBoard(pos, 5.0f, 10.0f);
	}

}

void CStageBoundary::Update()
{
	//ステージの中心からPlayerがどれだけ離れているか
	CVector ufoPos = CUfo::Instance()->Position();
	float dist = (ufoPos - mStageCenterPos).Length();
	
	//ステージから出ていれば
	if (dist > mStageRadius)
	{
		CSceneManager::Instance()->ChangeScene(EScene::eClear);
	}
}

void CStageBoundary::Enabled(bool enabled)
{
	mEnabled = enabled;
}
