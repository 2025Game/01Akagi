#ifndef CCYBORG_H
#define CCYBORG_H
#include "CXCharacter.h"
#include "CColliderCapsule.h"
#include "CCollider.h"
#include "CCyborgWalk.h"

class CCyborg : public CXCharacter
{
public:
	//CRancher(位置, 回転, 拡大縮小)
	CCyborg(const CVector& pos, const CVector& rot = CVector()
		, const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	void Update() override;
	//衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o) ;
	//衝突処理
	void Collision();
private:
	static CModelX msModel;
	CColliderCapsule mColliderCapsule; //カプセルコライダ
	CCollider mSearchCollider;         //索敵コライダ
	CState* mpState;  //状態処理
	std::unique_ptr<CCyborgWalk> mpWalk;     //歩く状態
};

#endif // !CCYBORG_H
