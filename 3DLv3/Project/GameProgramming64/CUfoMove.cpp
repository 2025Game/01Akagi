#include "CUfoMove.h"
#include "CUfo.h"
#include "CXCharacter.h"
#include "CCamera.h"

//移動速度
#define VELOCITY 2.0f
// 回転速度
#define ROTATIONSPEED 10.0f

void CUfoMove::Start(CXCharacter* parent)
{
	//親のポインタを保存
	mpParent = parent;

	mState = EState::EMOVE; //状態の種類を動くにする
}

void CUfoMove::Update()
{

	// Spaceで上昇、LeftShifで下降
	if (mInput.Key(VK_SPACE))
	{
		CVector p = mpParent->Position();
		mpParent->Position(p +
			mpParent->MatrixRotate().VectorY() * VELOCITY);
	}
	else if (mInput.Key(VK_SHIFT))
	{
		CVector p = mpParent->Position();
		mpParent->Position(p +
			mpParent->MatrixRotate().VectorY() * -VELOCITY);
	}
	else
	{
		//Space,Shiftが押されていないときは待機状態にする
		mState = EState::EIDLE;
	}

	//カメラの方向を取得する
	CVector camSide = CCamera::Instance()->ModelViewInverse().VectorX();
	CVector camForward = CCamera::Instance()->ModelViewInverse().VectorZ();
	camForward.Y(0.0f);
	camForward.Normalize();


	CVector inputDir(0.0f, 0.0f, 0.0f);

	//入力に応じて方向ベクトルを設定する
	if (mInput.Key('W')) inputDir.Z(-1.0f);
	else if (mInput.Key('S')) inputDir.Z(1.0f);
	else if (mInput.Key('D')) inputDir.X(1.0f);
	else if (mInput.Key('A')) inputDir.X(-1.0f);

	//入力があれば
	if (inputDir.Length() > 0.0f)
	{
		CVector moveDir = (camSide * inputDir.X() + camForward * inputDir.Z()).Normalize();
		CVector p = mpParent->Position();
		mpParent->Position(p + moveDir * VELOCITY);
	}
	else
	{
		//A/W/S/Dキーが押されていないときは待機状態にする
		mState = EState::EIDLE;
	}

}
