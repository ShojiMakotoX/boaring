#include "Gutter.h"
#include "Engine\\Model.h"

Gutter::Gutter(GameObject* parent)
	:GameObject(parent,"Gutter"),
	hModel_(-1)
{
}

Gutter::~Gutter()
{
}

void Gutter::Initialize()
{
	transform_.position_ = { -3.0f,0.0,-0.0f };
	hModel_ = Model::Load("Gutter.fbx");
	transform_.rotate_ = { 0.0f,90.0f,0.0f };
}

void Gutter::Update()
{
}

void Gutter::Release()
{
}

void Gutter::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}
