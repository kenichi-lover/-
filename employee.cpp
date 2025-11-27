#include <iostream>
#include "employee.h"

Employee::Employee(int id,const std::string &name,int Did) {
	this->workerID = id;
	this->name = name;
	this->deptID = Did;
}

void Employee::showInfo() {
	std::cout << "职工编号：" << this->workerID
		<< "\t职工姓名：" << this->name
		<< "\t职工岗位：" << this->getDeptName();
}

std::string Employee::getDeptName() {
	return std::string("普通职工");
}