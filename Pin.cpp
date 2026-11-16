#include "Pin.h"
#include "Engine\\Model.h"

Pin::Pin(GameObject* parent)
	:GameObject(parent,"Pin"),hModel_(-1),
	position_{0.0f,0.0f,0.0f},
	rotate_{0.0f,0.0f,0.0f},
	scale_{1.0f,1.0f,1.0f}
{
}

Pin::~Pin()
{
}

void Pin::Initialize()
{
	hModel_ = Model::Load("Pin.fbx");
	transform_.position_ = { 0.0f,0.0f,3.0f };
	
}

void Pin::Update()
{
}

void Pin::Draw()
{
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0.5f, 0), 1.0f);
	AddCollider(collision);
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Pin::Release()
{
}



