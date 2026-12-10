#include <stdio.h>
#include "main.h"
#include "CUi.h"
#include "CCamera.h"
#include "CUfo.h"
#include "Utility.h"
#define PLAYER_HP_FRAME_TEX "UI\\HP_Frame.png"
#define PLAYER_HP_BAR_TEX   "UI\\HP_BAR.png"
#define PLAYER_HP_FRAME_TEXCOORD  4, 399, 78, 49 
#define PLAYER_HP_BAR_TEXCOORD  0, 389, 389, 24 
#define COW_TEX "UI\\Cow.png"
#define COW_TEXCOORD 0, 512, 512, 0
#define HUMAN_TEX "UI\\Human.png"
#define HUMAN_TEXCOORD 0, 224, 224, 0
#define UI_TIPSIZE 70.0f
#define CYBORG_TEX "UI\\Cyborg.png"
#define CYBORG_TEXCOORD 0, 64, 64, 0
#define CYBORG_TIPSIZE 50.0f
#define CYBORG_GAUGE_FRAME_TEX "UI\\Cyborg_Frame.png"
#define CYBORG_GAUGE_BAR_TEX   "UI\\Cyborg_Bar.png"
#define CYBORG_GAUGE_FRAME_TEXCOORD  0, 268, 14, 0 
#define CYBORG_GAUGE_BAR_TEXCOORD  0, 264, 10, 0 


void CUi::Enemy(int enemy)
{
	mEnemy = enemy;
}

void CUi::Hp(int hp)
{
	mHp = hp;
}

CUi::CUi()
	: mTime(0)
	, mHp(0)
	, mPosY(0.0f)
	, mRotX(0.0f)

{	//フォントファイルのロード
	mFont.Load("FontWhite.png", 1, 64);
	//HPフレームのロード
	mHpFrameTexture.Load(PLAYER_HP_FRAME_TEX);
	//HPバーのロード
	mHpBarTexture.Load(PLAYER_HP_BAR_TEX);
	//牛アイコンのロード
	mCowTexture.Load(COW_TEX);
	//人アイコンのロード
	mHumanTexture.Load(HUMAN_TEX);
	//改造人間アイコンのロード
	mCyborgTexture.Load(CYBORG_TEX);
	//改造人間ゲージのフレーム
	mCyborgFrameTexture.Load(CYBORG_GAUGE_FRAME_TEX);
	//改造人間ゲージのバー
	mCyborgBarTexture.Load(CYBORG_GAUGE_BAR_TEX);
	
}

void CUi::Time(int time)
{
	mTime = time;
}

//クリア目標数の設定
void CUi::SetTargetCount(int humanCount, int animalCount)
{
	mTargetHumanCount = humanCount;
	mTargetAnimalCount = animalCount;
}

void CUi::Render()
{
	CCamera::Start(0, 800, 0, 600);	//2D描画開始


	//TODO: ゲージクラスの作成(動画を確認)
	float PlayerHpRaito = (float)CUfo::Instance()->HP() / (float)MAX_HP;
	//mHpTexture.DrawImage(5.0f, Utility::lerp(5.0f, 400.0f, PlayerHp), 570.0f, 585.0f, PLAYER_HP_TEXCOORD);
	CVector HP_frame_pos = CVector(5.0f, 570.0f, 0.0f);
	CVector HP_frame_size = CVector(395.0f, 29.0f, 0.0f);
	//HPフレームの描画
	mHpFrameTexture.DrawImage(
		HP_frame_pos.X(),
		HP_frame_pos.X() + HP_frame_size.X(),
		HP_frame_pos.Y(),
		HP_frame_pos.Y() + HP_frame_size.Y(),
		PLAYER_HP_FRAME_TEXCOORD

		);
	CVector HP_bar_pos =  HP_frame_pos + CVector(4.0f, 2.0f, 0.0f);
	CVector HP_bar_size = CVector(389.0f, 24.0f, 0.0f);
	HP_bar_size.X(HP_bar_size.X() * PlayerHpRaito);
	
	//ライフの量に応じて色を変える
	CVector color = CVector(0.0f, 1.0f, 0.0f);
	if (PlayerHpRaito <= 0.1f) color = CVector(1.0f, 0.0f, 0.0f);
	else if (PlayerHpRaito <= 0.5f) color = CVector(1.0f, 1.0f, 0.0f);
	mHpBarTexture.SetColor(color);
	//HPバーの描画
	mHpBarTexture.DrawImage(
		HP_bar_pos.X(),
		HP_bar_pos.X() + HP_bar_size.X(),
		HP_bar_pos.Y(),
		HP_bar_pos.Y() + HP_bar_size.Y(),
		PLAYER_HP_BAR_TEXCOORD
	);


	CVector human_pos = CVector(WINDOW_WIDTH - UI_TIPSIZE - 30.0f, WINDOW_HEIGHT - UI_TIPSIZE, 0.0f);
	CVector human_size = CVector(UI_TIPSIZE, UI_TIPSIZE, 0.0f);
	//人間アイコンの描画
	mHumanTexture.DrawImage(
		human_pos.X(),
		human_pos.X() + human_size.X(),
		human_pos.Y(),
		human_pos.Y() + human_size.Y(),
		HUMAN_TEXCOORD
	);

	CVector cow_pos = CVector(WINDOW_WIDTH - UI_TIPSIZE * 2 - 50.0f, WINDOW_HEIGHT - UI_TIPSIZE, 0.0f);
	CVector cow_size = CVector(UI_TIPSIZE, UI_TIPSIZE, 0.0f);
	//牛アイコンの描画
	mCowTexture.DrawImage(
		cow_pos.X(),
		cow_pos.X() + cow_size.X(),
		cow_pos.Y(),
		cow_pos.Y() + cow_size.Y(),
		COW_TEXCOORD
	);
	
	//改造人間アイコンの描画
	mCyborgTexture.DrawImage(
		HP_frame_pos.X(),
		HP_frame_pos.X() + CYBORG_TIPSIZE,
		HP_frame_pos.Y() - CYBORG_TIPSIZE -10.0f,
		HP_frame_pos.Y() -10.0f,
		CYBORG_TEXCOORD
	);
	

	CVector Cyborg_frame_pos = CVector((HP_frame_pos.X() + CYBORG_TIPSIZE) + 10.0f, HP_frame_pos.Y() - 40.0f, 0.0f);
	CVector Cyborg_frame_size = CVector(268.0f, 14.0f, 0.0f);
	//改造人間ゲージのフレームの描画
	mCyborgFrameTexture.DrawImage(
		Cyborg_frame_pos.X(),
		Cyborg_frame_pos.X() + Cyborg_frame_size.X(),
		Cyborg_frame_pos.Y(),
		Cyborg_frame_pos.Y() + Cyborg_frame_size.Y(),
		CYBORG_GAUGE_FRAME_TEXCOORD
	);

	float ChargeTimeRaito = CUfo::Instance()->CyborgChargeTime() / (float)CYBORG_CHARGETIME;
	CVector Cyborg_bar_pos = Cyborg_frame_pos + CVector(2.0f, 2.0f, 0.0f);
	CVector Cyborg_bar_size = CVector(264.0f, 10.0f, 0.0f);
	Cyborg_bar_size.X(Cyborg_bar_size.X() * ChargeTimeRaito);
	//改造人間ゲージのバーの描画
	mCyborgBarTexture.SetColor(CVector(0.8f, 0.8f, 0.8f)); //色をグレーにする
	mCyborgBarTexture.DrawImage(
		Cyborg_bar_pos.X(),
		Cyborg_bar_pos.X() + Cyborg_bar_size.X(),
		Cyborg_bar_pos.Y(),
		Cyborg_bar_pos.Y() + Cyborg_bar_size.Y(),
		CYBORG_GAUGE_BAR_TEXCOORD
	);

	//文字列編集エリアの作成
	char buf[64];


	//文字の色設定
	mFont.SetColor(CVector(0.0f, 1.0f, 1.0f));
	//文字列の設定(人数カウント)
	sprintf(buf, "%2d/%2d", CUfo::Instance()->AbductedHumanCount(), mTargetHumanCount);
	//人数カウントの描画
	mFont.Draw(
		human_pos.X() -5.0f,
		human_pos.Y(),
		10, 16, buf
	);
	
	//文字列の設定(動物の数カウント)
	sprintf(buf, "%2d/%2d", CUfo::Instance()->AbductedAnimalCount(), mTargetAnimalCount);
	//動物の数カウントの描画
	mFont.Draw(
		cow_pos.X() - 25.0f,
		cow_pos.Y(),
		10, 16, buf
	);

	//文字列の設定(改造人間の数カウント)
	sprintf(buf, "%2d", CUfo::Instance()->CyborgCount());
	//動物の数カウントの描画
	mFont.Draw(
		HP_frame_pos.X() + CYBORG_TIPSIZE,
		HP_frame_pos.Y() - CYBORG_TIPSIZE - 10.0f,
		10, 16, buf
	);

	//制限時間の計算
	int totalSeconds = mTime / 60;   // フレーム数(60fps)を秒数に変換
	int minutes = totalSeconds / 60;  // 分を計算
	int seconds = totalSeconds % 60;  // 秒を計算


	//文字列の設定(制限時間)
	sprintf(buf, "TIME %02d:%02d", minutes, seconds);
	//文字の色設定
	mFont.SetColor(CVector(0.0f, 1.0f, 0.0f));

	//制限時間の描画
	mFont.Draw(415, 584, 10, 16, buf);
	


	/*
	//描画色の設定（緑色の半透明）
	glColor4f(0.0f, 1.0f, 0.0f, 0.5f);
	//文字列編集エリアの作成
	char buf[64];

	//Y座標の表示
	//文字列の設定
	sprintf(buf, "PY:%7.2f", mPosY);
	//文字列の描画
	mFont.Draw(500, 330, 8, 16, buf);

	//X軸回転値の表示
	//文字列の設定
	sprintf(buf, "RX:%7.2f", mRotX);
	//文字列の描画
	mFont.Draw(500, 300, 8, 16, buf);

	//Y軸回転値の表示
	//文字列の設定
	sprintf(buf, "RY:%7.2f", mRotY);
	//文字列の描画
	mFont.Draw(500, 200, 8, 16, buf);
	*/

	CCamera::End();	//2D描画終了
}

void CUi::Start()
{
	mFont.Draw(36, 300, 18, 36, "START PUSH ENTER KEY!");
}

void CUi::Clear()
{
	mFont.Draw(36, 300, 18, 36, "GAME CLEAR!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::Over()
{
	mFont.Draw(36, 300, 18, 36, "GAME OVER!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::PosY(float f)
{
	mPosY = f;
}

void CUi::RotX(float f)
{
	mRotX = f;
}

void CUi::RotY(float f)
{
	mRotY = f;
}
