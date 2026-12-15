#ifndef CUFO_H
#define CUFO_H
#include "CXCharacter.h"
#include "CInput.h"
#include "CCollider.h"
#include "CColliderTriangle.h"
#include "CUfoIdle.h"
#include "CUfoMove.h"
#include "CUfoMoveFast.h"
#include "CUfoAbduction.h"
#include "CUfoAttack.h"
#include "CUfoDamage.h"
#include "CUfoDead.h"
#define MAX_HP 6
#define MAX_CYBORG 5
#define CYBORG_CHARGETIME 50


class CUfo : public CXCharacter
{
public:
	CUfo();
	//インスタンスの取得
	static CUfo* Instance();
	void Update() override;
	//衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o);
	//衝突処理
	void Collision();
	void Init(CModelX* model);

	const CCollider* GetBodyCol() const;

	//HPを取得する
	int HP();
	void TakeDamage(int damage);
	void Knockback(const CVector& dir, float power = 10.0f, int time = 5);

	//連れ去った人数を取得する
	int AbductedHumanCount() const;
	//連れ去った人数を設定する
	void AbductedHumanCount(int count);
	//連れ去った動物の数を取得する
	int AbductedAnimalCount() const;
	//連れ去った動物の数を設定する
	void AbductedAnimalCount(int count);
	//完成した改造人間を取得する
	int CyborgCount() const;
	//完成した改造人間の数を設定する
	void CyborgCount(int count);
	///改造人間を作るための時間を計るタイマーを取得する
	int CyborgChargeTime();
	///改造人間を作るための時間を計るタイマーを設定する
	void CyborgChargeTime(int time);
	//改造人間を作る(改造ゲージをチャージする)
	void ChargeCyborg();
private:
	static CUfo* mpInstance;  //インスタンス
	CColliderCapsule mColliderCapsule;  //UFOの当たり判定
	CColliderCapsule mAttackCapsule;    //攻撃の当たり判定
	CColliderTriangle mBottomCollider[2];//底面の当たり判定(npc回収の判定に使う)
	CState* mpState;  //状態処理
	std::unique_ptr <CUfoIdle> mpIdle;			//待機状態
	std::unique_ptr<CUfoMove> mpMove;		    //動く状態
	std::unique_ptr<CUfoMoveFast> mpMoveFast;	//早く動く状態
	std::unique_ptr<CUfoAbduction> mpAbduction; //アブダクション中状態
	std::unique_ptr<CUfoAttack> mpAttack;		//攻撃状態
	std::unique_ptr<CUfoDamage> mpDamage;		//ダメージ状態
	std::unique_ptr<CUfoDead>	mpDead;			//死亡状態


	//TODO:後で消す　もし敵にもHPをつけるならCXCharacter3につける
	int mHp;
	int mAbductedHumanCount = 0;  //連れ去った人数
	int mAbductedAnimalCount= 0;  //連れ去った動物の数
	int mCyborgCount = 0;         //完成した改造人間の数
	int mCyborgChargeTimer = 0;   //改造人間を作るための時間を計るタイマー
	int inputCooldown = 0;        //キーの連続入力を防ぐタイマー　TODO

	CInput mInput;
};

#endif // !CUFO_H

