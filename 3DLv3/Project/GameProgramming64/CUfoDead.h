#ifndef CUFO_DEAD_H
#define CUFO_DEAD_H
#include "CState.h"
#include "CVector.h"

class CUfoDead : public CState
{
public:
	void Start(CXCharacter* parent) override;
	void Update() override;

	// 衝突処理
	// Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o) override;

	//ノックバックの設定をする
	void SetKnockback(const CVector& dir, const float power, const int time);

private:
	int mWaitTime = 0;
	int mStepNum = 0; //ステップの順番を表す   

	int mKnockbackTime = 0;								//ノックバックする時間
	CVector mKnockbackDir = CVector(0.0f,0.0f,0.0f);	//ノックバックする方向
	float mKnockbackPower = 0;							//ノックバックする力の大きさ

};



#endif // !CUFO_DEAD_H

