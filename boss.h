#pragma once
#include <iostream>
#include "worker.h"

class Boss :public Worker {
public:
	Boss(int id, const std::string& name, int Did);
	virtual void showInfo();
	virtual std::string getDeptName();
};