#include "Stage.h"
#include "Engine\\Model.h"
#include "Pin.h"
#include "Ball.h"
#include <string>
#include "Engine\\SphereCollider.h"
#include "PinManager.h"

Stage::Stage(GameObject* parent)
	:GameObject(parent,"Stage"),hModel_(-1),
	position_{ 0.0f,0.0f,0.0f },
	rotate_{ 0.0f,0.0f,0.0f },
	scale_{ 1.0f,1.0f,1.0f }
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
}

void Stage::Update()
{
	CheckHitStage();
	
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
	////オブジェクト取得
	//Pin* pin = dynamic_cast<Pin*>(FindObject("Pin"));
	//Ball* ball = dynamic_cast<Ball*>(FindObject("Ball"));

	////中心座標を取得
	//XMFLOAT3 ballPos = ball->GetPosition();
	//XMFLOAT3 pinPos = pin->GetPosition();

	//float dx = ballPos.x - pinPos.x;
	//float dy = ballPos.y - pinPos.y;
	//float dz = ballPos.z - pinPos.z;

	//float distance = sqrtf(dx * dx + dy * dy + dz * dz);

	//float ballRadius = ball->GetScale().x;
	//float pinRadius = pin->GetScale().x;

	//if (distance <= ballRadius + pinRadius)
	//{
	//	pin->Invisible();
	//}

}


