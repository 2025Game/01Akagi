#pragma once

class CCollider;
class CXCharacter;
//状態?種類
enum class EState
{
	ENONE, //状態?し
	EIDLE, //待機
	EWALK, //歩き（生物）
	EMOVE,  //動く(モノ)
	EMOVE_FAST, //はやく動く(モノ)
	EABDUCTION, //アブダクション
	EATTACK,  // 攻撃
	EJUMP,    // ジャンプ
	EDAMAGE,  // ダメージ
	EDEAD     //死亡
};
class CState
{
public:
	virtual ~CState() {};
	virtual void Start() {};
	//状態?開始
	virtual void Start(CXCharacter* parent) {};
	//状態?更新
	virtual void Update() {};
	//衝突処理
	//Collision(コライダ1, コライダ2)
	virtual void Collision(CCollider* m, CCollider* o) {};
	//状態?取得
	EState State() { return mState; }
	//状態の設定
	void State(EState state) { mState = state; }
protected:
	EState mState; //状態?種類
	CXCharacter* mpParent; //親?ポインタ
};