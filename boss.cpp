#include "boss.h"
#include <iostream>
Boss::Boss(int id, const std::string& name, int Did) {
	this->workerID = id;
	this->name = name;
	this->deptID = Did;
}

void Boss::showInfo() {
	std::cout << "职工编号：" << this->workerID
		<< "\t职工姓名：" << this->name
		<< "\t职工岗位：" << this->getDeptName();
}

std::string Boss::getDeptName() {
	return std::string("老板");
}