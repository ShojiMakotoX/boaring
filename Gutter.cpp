#include "Gutter.h"
#include "Engine\\Model.h"

Gutter::Gutter(GameObject* parent)
	:GameObject(parent,"Gutter"),
	hModelLeft_(-1),
	hModelRight_(-1)
{
}

Gutter::~Gutter()
{
}

void Gutter::Initialize()
{
	hModelLeft_ = Model::Load("Gutter.fbx");
	hModelRight_ = Model::Load("Gutter.fbx");
	//ポジションについての設定
	transformLeft_.position_ = { -3.5f,0.0f,0.0f };
	transformRight_.position_ = { 3.5f,0.0f,0.0f };
	//回転についての設定
	transformLeft_.rotate_ = { 0.0f,90.0f,0.0f };
	transformRight_.rotate_ = { 0.0f,90.0f,0.0f };
	//拡大・縮小についての設定
	transformLeft_.scale_ =  { 1.0f,1.0f,1.0f };
	transformRight_.scale_ = { 1.0f,1.0f,1.0f };

	

}

void Gutter::Update()
{
}

void Gutter::Release()
{
}

void Gutter::Draw()
{
	Model::SetTransform(hModelLeft_, transformLeft_);
	Model::Draw(hModelLeft_);

	Model::SetTransform(hModelRight_, transformRight_);
	Model::Draw(hModelRight_);
}
