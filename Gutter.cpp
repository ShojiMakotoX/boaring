#include "Gutter.h"
#include "Engine\\Model.h"
#include "Engine\\Collider.h"

/// <summary>
/// ガーターの仕組み。
/// </summary>
/// <param name="parent"></param>
/// <param name="side"></param>
Gutter::Gutter(GameObject* parent, DIR side)
	:GameObject(parent, "Gutter"), gutterDir_(side)
{
}

Gutter::~Gutter()
{
}

void Gutter::Initialize()
{
	hModel_ = Model::Load("Gutter.fbx");

	if (gutterDir_ == LEFT)
	{
		transform_.position_ = { -3.5f,0.0f,0.0f };
	}
	else if (gutterDir_ == RIGHT)
	{
		transform_.position_ = { 3.5f,0.0f,0.0f };
	}
	transform_.rotate_ = { 0.0f,90.0f,0.0f };
	transform_.scale_ = { 1.0f,1.0f,1.0f };

	BoxCollider* collision = new BoxCollider(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(1.0f,1.0f,20.0f));
	AddCollider(collision);
}

void Gutter::Update()
{
}

void Gutter::Release()
{
}

void Gutter::Draw()
{
	Model::SetTransform(hModel_,transform_);
	Model::Draw(hModel_);

	Model::SetTransform(hModel_,transform_ );
	Model::Draw(hModel_);
}
