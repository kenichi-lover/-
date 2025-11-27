#pragma once
#include <iostream>
#include <string>

// 职工类
class Worker {
public:
	virtual void showInfo() = 0; // 显示职工信息
	virtual std::string getDeptName() = 0; // 获取职工所在部门名称

	int workerID;        // 职工编号
	std::string name;   // 职工姓名
	int deptID;        // 部门编号
};
