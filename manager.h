#pragma once
#include <iostream>
#include "worker.h"

class Manager :public Worker {
public:
	Manager(int id,const std::string &name,int Did);
	virtual void showInfo();
	virtual std::string getDeptName();
};
