#include "CUfoMoveFast.h"
#include "CXCharacter.h"
#include "CCamera.h"

//移動速度
#define VELOCITY 4.0f
// 回転速度
#define ROTATIONSPEED 30.0f

void CUfoMoveFast::Start(CXCharacter* parent)
{
	//親のポインタを保存
	mpParent = parent;

	mState = EState::EMOVE_FAST; //状態の種類をはやく動くにする
}

void CUfoMoveFast::Update()
{
	//右クリックを押している間
	if (mInput.Key(VK_RBUTTON))
	{
		//Spaceで上昇、LeftShifで下降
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

	}
	else
	{
		//右クリックが押されていないときは待機状態にする
		mState = EState::EIDLE;
	}


}
