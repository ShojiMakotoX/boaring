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
	Frame_(5),
	pins(-1),
	isHit_(false),
	ballRemain(2),
	downPinCount_(0),
	firstBallPins_(0),
	secondBallPins_(0),
	PinCountMax_(0),
	totalPins_(0),
	scoreText_(),
	FrameX_(0),
	FrameY_(0),
	BallX_(0),
	BallY_(0)
{
}

Score::~Score()
{
}

void Score::Initialize()
{

	scoreText_.Initialize();
	FrameX_ = 20;
	FrameY_ = 20;
	BallX_ = 200;
	BallY_ = 20;
	
	
}

void Score::Update()
{
}

void Score::Draw()
{
	scoreText_.Draw(FrameX_,FrameY_, "FRAME");
	scoreText_.Draw(FrameX_ + 100, FrameY_, Frame_);

	scoreText_.Draw(BallX_, BallY_, "BALL");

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
	}
	else if (ballRemain == 1)
	{
		secondBallPins_ = downPinCount_ - firstBallPins_;
		ballRemain = 2;
		totalPins_ = firstBallPins_ + secondBallPins_;
	}
	

	
	
	
}

