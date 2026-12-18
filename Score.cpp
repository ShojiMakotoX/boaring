#include <iostream>
#include "Score.h"
#include "PinManager.h"
#include <cstring>
#include "Ball.h"
#include "Engine\\Image.h"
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
	numberImage_(-1)
{
}

Score::~Score()
{
}

void Score::Initialize()
{
	numberImage_ = Image::Load("char.png");
	numberTransform_.position_ = { 0.0f,0.0f,0.0f };
	numberTransform_.scale_ = { 1.0f,1.0f,1.0f };

	if (numberImage_ == -1)
	{
		return;
	}

	Image::SetTransform(numberImage_, numberTransform_);
}

void Score::Update()
{
}

void Score::Draw()
{
	if (numberImage_ != -1)
	{
		Image::Draw(numberImage_);
	}

	//DrawFormatString(20, 20, GetColor(255, 255, 255), "1球目: %d", firstBallPins_);
	//DrawFormatString(20, 20, GetColor(255, 255, 255), "SCORE TEST");
	
	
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

