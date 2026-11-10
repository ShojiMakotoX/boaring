#include "Pin.h"
#include "Engine\\Model.h"

Pin::Pin(GameObject* parent)
	:GameObject(parent,"Pin"),hModel_(-1)
{
}

Pin::~Pin()
{
}

void Pin::Initialize()
{
	hModel_ = Model::Load("Pin.fbx");
}

void Pin::Update()
{
}

void Pin::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Pin::Release()
{
}
