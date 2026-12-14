#ifndef CCYBORG_WALK_H
#define CCYBORG_WALK_H
#include "CState.h"
#include "CVector.h"

class CCyborgWalk : public CState
{
public:
	CCyborgWalk();
	void Start(CXCharacter* parent) override;
	void Update() override;
	void SetPoint(const CVector& enemyPos);

	// 衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o) override;
private:
	int mStepNum; //ステップの順番を表す     
	CVector mDestinationPos; //目的地の座標
	int mWaitTime;  //止める時間
};

#endif // !CCYBORG_WALK_H
