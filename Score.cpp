#include <iostream>
#include "Score.h"
#include "PinManager.h"
#include <cstring>
#include "Ball.h"

using namespace std;

/// <summary>
/// スコア処理
/// </summary>
/// <param name="parent"></param>
Score::Score(GameObject* parent)
	:GameObject(parent, "Score"),
	score_(0),
	highscore_(0),
	Frame_(0),
	pins(-1),
	isHit_(false),
	ballRemain(0),
	ballCount_(0),
	downPinCount_(0),
	firstBallPins_(0),
	secondBallPins_(0),
	PinCountMax_(0),
	totalPins_(0),
	scoreText_(),
	FrameX_(0),
	FrameY_(0),
	BallX_(0),
	BallY_(0),
	PinX_(0),
	PinY_(0)

{
}

Score::~Score()
{
}

void Score::Initialize()
{
	Frame_ = 1;
	ballRemain = 2;
	ballCount_ = 1;

	scoreText_.Initialize();
	pinText_.Initialize();
	FrameX_ = 20;
	FrameY_ = 20;
	BallX_ = 200;
	BallY_ = 20;
	PinX_ = 500;
	PinY_ = 20;
	
	
}

void Score::Update()
{
}

void Score::Draw()
{
	scoreText_.Draw(FrameX_,FrameY_, "FRAME");
	scoreText_.Draw(FrameX_ + 100, FrameY_, Frame_);

	scoreText_.Draw(BallX_, BallY_, "BALL");
	scoreText_.Draw(BallX_+100, BallY_,ballCount_);

	pinText_.Draw(PinX_,PinY_, "TOTAL");
	pinText_.Draw(PinX_+100, PinY_, totalPins_);


}

void Score::Release()
{
}

void Score::ScoreCount(GameObject* pTarget)
{
	PinManager* pinManager = dynamic_cast<PinManager*>(pTarget);

	if (pinManager == nullptr)
		return;

	vector<Pin*> pins = pinManager->GetPins();

	downPinCount_ = 0;

	for (int i = 0;i < pins.size();i++)
	{
		if (pins[i]->IsDown())
		{
			downPinCount_++;
		}
		if (downPinCount_ > PinCountMax_)
		{
			PinCountMax_ = downPinCount_;
		}
	}

	//スコアの加算処理
	if(ballRemain == 2)
	{
		firstBallPins_ = downPinCount_;
		ballRemain = ballRemain - 1;
		ballCount_ = ballCount_ + 1;

	}
	else if (ballRemain == 1)
	{
		secondBallPins_ = downPinCount_ - firstBallPins_;
		ballRemain = 2;
		totalPins_ += firstBallPins_ + secondBallPins_;

		Frame_ = Frame_ + 1;
		ballCount_ = 1;
	}
	

	
	
	
}

