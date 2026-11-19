#include "PinManager.h"

PinManager::PinManager(GameObject* parent)
	:GameObject(parent,"PinManager"),
	PIN_COUNT(3)
{
}

PinManager::~PinManager()
{
}

void PinManager::Initialize()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		Pin* pin = new Pin(this);

		pin->Initialize();
		pins_.push_back(pin);
		
	}
}

void PinManager::Update()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->Update();
	}
}

void PinManager::Draw()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->Draw();
	}
}

void PinManager::Release()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->Release();
		delete pins_[i];//メモリを空に
	}
	pins_.clear();
}
