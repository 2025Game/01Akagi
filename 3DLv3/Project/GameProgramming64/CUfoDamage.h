#ifndef CUFO_DAMAGE_H
#define CUFO_DAMAGE_H
#include "CState.h"
#include "CXCharacter.h"


class CUfoDamage : public CState
{
public:
	CUfoDamage();
	void Start(CXCharacter* parent) override;
	void Update() override;

	void SetKnockback(const CVector& dir, const float power, const int time);
private:
	int mKnockbackTime;     //ノックバックする時間
	CVector mKnockbackDir;  //ノックバックする方向
	float mKnockbackPower;  //ノックバックする力の大きさ


};

#endif // !CUFO_DAMAGE_H
