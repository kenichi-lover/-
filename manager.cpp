#include "manager.h"
#include <iostream>
Manager::Manager(int id,const std::string &name,int Did) {
	this->workerID = id;
	this->name = name;
	this->deptID = Did;
}

void Manager::showInfo() {
	std::cout << "职工编号：" << this->workerID
		<< "\t职工姓名：" << this->name
		<< "\t职工岗位：" << this->getDeptName();
}

std::string Manager::getDeptName() {
	return std::string("经理");
}
