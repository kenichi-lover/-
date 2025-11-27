#pragma once
#include <iostream>
#include <string>
#include "worker.h"

//普通职工类
class Employee :public Worker{
public:
	Employee(int id,const std::string &name,int Did);

	virtual void showInfo(); //显示职工信息
	virtual std::string getDeptName(); //获取职工所在部门名称

};


