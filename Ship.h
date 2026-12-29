#pragma once
#include "World.h"
#include "Hull.h"
#include "CWIS.h"

class Ship :public Object {
	std::unique_ptr<Hull> hull;
	std::unique_ptr<CWIS> portCWIS;
		
	public:
	Ship() {
		hull = std::make_unique<Hull>();
	        AddChild(std::move(hull));
		portCWIS=std::make_unique<CWIS>();
		AddChild(std::move(portCWIS));
	}
};
