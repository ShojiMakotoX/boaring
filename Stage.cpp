#include "Stage.h"
#include "Engine\\Model.h"
#include "Pin.h"
#include "Ball.h"
#include <string>
#include "Engine\\SphereCollider.h"
#include "PinManager.h"
#include "Score.h"
#include "Gutter.h"

/// <summary>
/// ステージ（レーン）についての情報をここに記入する
/// </summary>
/// <param name="M.Shoji"></param>

Stage::Stage(GameObject* parent)
	:GameObject(parent,"Stage"),hModel_(-1),
	position_{ 0.0f,0.0f,0.0f },
	rotate_{ 0.0f,0.0f,0.0f },
	scale_{ 1.0f,1.0f,1.0f },
	isScoreUpdated_(false),
	previousBallState_(-1)
{
}

Stage::~Stage()
{
}

void Stage::Initialize()
{
	hModel_ = Model::Load("ren.fbx");
	//Instantiate<Pin>(this);
	Instantiate<PinManager>(this);
	Instantiate<Ball>(this);
	Instantiate<Score>(this);
	//こうすることで、ガーターを一つずつ生成可能
	Instantiate<Gutter>(this,LEFT);
	Instantiate<Gutter>(this,RIGHT);
}

void Stage::Update()
{
	CheckHitStage();
	CheckHitBall();

	Ball* ball = dynamic_cast<Ball*>(FindObject("Ball"));

	if (ball == nullptr)
	{
		return;
	}

	//ボールの状態管理
	int ballState = ball->GetBallState();

	if (ballState == PITCH)
	{
		if (previousBallState_ == THROW && ballState == PITCH)
		{
			ResetScoreUpdateFlag();
		}
	}

	previousBallState_ = ballState;

	//投げ終わった後にスコアの加算を
	if (ballState == WAIT_SCORE)
	{
		PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));

		if (pinManager == nullptr)
		{
			return;
		}

		if (!pinManager->IsMoving())
		{
			UpdateScore();
		}

	}
}

void Stage::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);

}

void Stage::Release()
{
}

void Stage::CheckHitStage()
{
	//ピンの情報を持ってくる
	PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));

	if (pinManager == nullptr)
	{
		return;
	}

	vector<Pin*> pins = pinManager->GetPins();

	for (int i = 0;i < pins.size();i++)
	{
		Pin* pin = pins[i];

		XMFLOAT3 pinPos = pin->GetPosition();
		XMFLOAT3 pinScale = pin->GetScale();

		float bottomY = pinPos.y - pinScale.y;
		if (bottomY < 0.0f)
		{
			//今回のモデルによって値を変更
			pin->SetPosition(pinPos.x, 1.0f, pinPos.z);
		}
	}

	
}

void Stage::CheckHitBall()
{
	//ステージ側で当たり判定
	Ball* ball = dynamic_cast<Ball*>(FindObject("Ball"));
	PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));

	if (ball == nullptr || pinManager == nullptr)
	{
		return;
	}

	vector<Pin*> pins = pinManager->GetPins();

	for (int i = 0;i < pins.size();i++)
	{
		Pin* pin = pins[i];
		pins[i]->Collision(ball);
	}
}

void Stage::UpdateScore()
{
	//ピンの二重集計を防ぐ
	if (isScoreUpdated_)
	{
		return;
	}

	//Score取得
	Score* score = dynamic_cast<Score*>(FindObject("Score"));
	if (score == nullptr)
	{
		return;
	}

	//PinManager取得
	PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));
	if (pinManager == nullptr)
	{
		return;
	}

	//スコアの集計呼び出し
	score->ScoreCount(pinManager);
	isScoreUpdated_ = true;
}

void Stage::ResetScoreUpdateFlag()
{
	isScoreUpdated_ = false;
}

bool Stage::CompletedScore()
{
	return isScoreUpdated_;
}


