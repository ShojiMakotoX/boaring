#include "Ball.h"
#include "Engine\\Model.h"

Ball::Ball(GameObject* parent)
	:GameObject(parent,"Ball"),hModel_(-1)
{
}

Ball::~Ball()
{
}

void Ball::Initialize()
{
	hModel_ = Model::Load("Ball.fbx");
	transform_.position_ = { 0.0f,1.5f,-5.0f };
}

void Ball::Update()
{
}

void Ball::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Ball::Release()
{
}
