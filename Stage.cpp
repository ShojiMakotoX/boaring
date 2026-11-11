#include "Stage.h"
#include "Engine\\Model.h"
#include "Pin.h"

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

}
