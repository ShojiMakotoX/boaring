#include "PinManager.h"
#include "Pin.h"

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


		pin->Pin::Initialize();

		if (i == 0)
		{
			pin->SetPosition(XMFLOAT3(0.0f, 0.0f, 0.0f));
		}
		if (i == 1)
		{
			pin->SetPosition(XMFLOAT3(1.0f, 0.0f, 1.0f));
		}
		if (i == 2)
		{
			pin->SetPosition(XMFLOAT3(-1.0f, 0.0f, 1.0f));
		}
		

		pins_.push_back(pin);
		
	}
}

void PinManager::Update()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->UpdateSub();
		
	}
}

void PinManager::Draw()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->DrawSub();
	}
}

void PinManager::Release()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->ReleaseSub();
		delete pins_[i];//メモリを空に
	}
	pins_.clear();
}

vector<Pin*> PinManager::GetPins()
{
	return pins_;
}

