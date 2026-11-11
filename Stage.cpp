#include "Stage.h"
#include "Engine\\Model.h"
#include "Pin.h"
#include <string>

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
	Instantiate<Pin>(this);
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
	Pin* pin = dynamic_cast<Pin*>(FindObject("Pin"));
	XMFLOAT3 position = pin->GetPosition();

	float bottomY = pin->position_.y - pin->scale_.y;

	if (bottomY < 0.0f)
	{
		//今回のモデルによって値を変更
		pin->position_.y = 1.0f;
	}
}


