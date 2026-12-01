#include <iostream>
#include "Score.h"
#include "PinManager.h"
#include <cstring>


using namespace std;

Score::Score(GameObject* parent)
	:GameObject(parent,"Score"),
	score_(0),
	highscore_(0),
	Frame_(5),
	pins(-1),
	isHit_(false)
{
}

Score::~Score()
{
}

void Score::Initialize()
{
}

void Score::Update()
{
}

void Score::Draw()
{
	cout << "%d ピン" << endl;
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
	
	
	
}

