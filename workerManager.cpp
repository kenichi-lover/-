#include "workerManager.h"
#include <iostream>
#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
#include <fstream>
#include <cstdlib>

WorkerManager::WorkerManager() {
	//判断文件是否存在
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in); //以输入的方式打开文件---读文件
	if (!ifs.is_open()) { //文件不存在
		//std::cout << "文件不存在！" << std::endl;
		this->EmpNum = 0;
		this->empArray = nullptr;
		this->fileIsExist = false; //文件不存在标志
		ifs.close();
		return;
	}

	//文件存在,数据为空
	char ch;
	ifs >> ch;
	if (ifs.eof()) {
		//std::cout << "文件为空！" << std::endl;
		this->EmpNum = 0;
		this->empArray = nullptr;
		this->fileIsExist = true; //文件存在标志
		ifs.close();
		return;
	}

	//文件存在且有数据
	this->fileIsExist = true; //文件存在标志
	int num = this->getEmpNum(); //统计职工人数
	//std::cout << "职工人数为：" << num << std::endl;
	this->EmpNum = num;

	//开辟空间
	this->empArray = new Worker * [this->EmpNum];
	//初始化职工信息
	this->initEmp();

	//测试
	//for(int i = 0; i < this->EmpNum; i++) {
		//std::cout << "职工编号：" << this->empArray[i]->workerID
			//<< "\t职工姓名：" << this->empArray[i]->name
			//<< "\t部门名称：" << this->empArray[i]->getDeptName() << std::endl;
	//}
}

void WorkerManager::showMenu() {
	std::cout << "******************************" << std::endl;
	std::cout << "******  欢迎使用职工管理系统  ******" << std::endl;
	std::cout << "******    0.退出管理程序      ******" << std::endl;
	std::cout << "******    1.增加职工信息      ******" << std::endl;
	std::cout << "******    2.显示职工信息      ******" << std::endl;
	std::cout << "******    3.删除离职职工      ******" << std::endl;
	std::cout << "******    4.修改职工信息      ******" << std::endl;
	std::cout << "******    5.查找职工信息      ******" << std::endl;
	std::cout << "******    6.按照编号排序      ******" << std::endl;
	std::cout << "******    7.清空所有文档      ******" << std::endl;
	std::cout << "******************************" << std::endl;
}

void WorkerManager::exitSystem() {
	std::exit(0); //退出程序
}

void WorkerManager::addEmp() {
	int addEmp = 0; //记录职工人数
	std::cin >> addEmp;

	if (addEmp > 0) {
		int newSize = this->EmpNum + addEmp; //更新后的职工人数
		//开辟新空间
		Worker **newSpace = new Worker *[newSize];
		//将原来数据搬到新空间
		if (this->empArray != nullptr) {
			for (int i = 0; i < this->EmpNum; i++) {
				newSpace[i] = this->empArray[i];
			}
		}
		//输入新数据
		for (int i = 0; i < addEmp; i++) {
			int id;
			std::string name;
			int dId;
			std::cout << "请输入第 " << i + 1 << " 个新职工的编号：" << std::endl;
			std::cin >> id;
			std::cout << "请输入第 " << i + 1 << " 个新职工的姓名：" << std::endl;
			std::cin >> name;
			std::cout << "请输入第 " << i + 1 << " 个新职工的岗位（1.普通职工 2.经理 3.老板）：" << std::endl;
			std::cin >> dId;
			Worker *worker = nullptr;
			switch (dId) {
			case 1: //普通职工
				worker = new Employee(id, name, dId);
				break;
			case 2: //经理
				worker = new Manager(id, name, dId);
				break;
			case 3: //老板
				worker = new Boss(id, name, dId);
				break;
			default:
				break;
			}
			//将新数据保存到数组中
			newSpace[this->EmpNum + i] = worker;
		}
		//释放原有空间
		delete[] this->empArray;
		//更改新空间的指向
		this->empArray = newSpace;

		//更新职工不为空标志
		this->fileIsExist = true;

		//更新职工人数
		this->EmpNum = newSize;
		std::cout << "成功添加 " << addEmp << " 名新职工！" << std::endl;

		this->save(); //数据同步到文件
	}
	else {
		std::cout << "输入有误，请重新输入！" << std::endl;
	}

	system("pause"); //暂停系统
	system("cls"); //清屏

}

void WorkerManager:: save() {
	std::ofstream ofs;
	ofs.open(FILENAME, std::ios::out); //以输出的方式打开文件---写文件
	for (int i = 0; i < this->EmpNum; i++) {
		ofs << this->empArray[i]->workerID << " "
			<< this->empArray[i]->name << " "
			<< this->empArray[i]->deptID << std::endl;
	}
	ofs.close(); //关闭文件
}

int WorkerManager::getEmpNum() {
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in); //以输入的方式打开文件---读文件
	int id;
	std::string name;
	int dId;

	int num = 0;
	while(ifs >> id && ifs >> name && ifs >> dId) {
		num++; //统计职工人数
	}
	ifs.close();
	return num;
}

void WorkerManager::initEmp() {
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in); //以输入的方式打开文件---读文件
	int id;
	std::string name;
	int dId;
	int index = 0;

	while(ifs >> id && ifs >> name && ifs >> dId) {
		Worker *worker = nullptr;
		if (dId == 1) { //普通职工
			worker = new Employee(id, name, dId);
		}
		else if (dId == 2) { //经理
			worker = new Manager(id, name, dId);
		}
		else { //老板
			worker = new Boss(id, name, dId);
		}
		this->empArray[index] = worker;
		index++;
	}
	ifs.close();
}

void WorkerManager::showEmp() {
	if (this->fileIsExist == false) {
		std::cout << "文件不存在或记录为空！" << std::endl;
	}
	else {
		for (int i = 0; i < this->EmpNum; i++) {
			this->empArray[i]->showInfo();
		}
	}
	system("pause"); //暂停系统
	system("cls"); //清屏
}

void WorkerManager::delEmp() {
	if(fileIsExist == false) {
		std::cout << "文件不存在或记录为空，无法删除！" << std::endl;
		system("pause"); //暂停系统
		system("cls"); //清屏
		return;
	}
	else {
		int id = 0;
		std::cout << "请输入要删除职工的编号：" << std::endl;
		std::cin >> id;
		int index = this->isExist(id);
		if (index != -1) {
			//找到编号，删除职工
			for (int i = index; i < this->EmpNum - 1; i++) {
				this->empArray[i] = this->empArray[i + 1];
			}
			this->EmpNum--; //更新职工人数
			this->save(); //数据同步到文件
			std::cout << "删除职工成功！" << std::endl;
		}
		else {
			std::cout << "未找到该职工，删除失败！" << std::endl;
		}
		system("pause"); //暂停系统
		system("cls"); //清屏
	}
}

int WorkerManager::isExist(int id) {
	int index = -1;
	
	for(int i = 0; i < this->EmpNum; i++) {
		if(this->empArray[i]->workerID == id) {
			index = i;
			break;
		}
	}
	return index;
}

void WorkerManager::modEmp() {
	if(fileIsExist == false) {
		std::cout << "文件不存在或记录为空，无法修改！" << std::endl;
		system("pause"); //暂停系统
		system("cls"); //清屏
		return;
	}
	else {
		//待实现
		int id;
		std::cout << "请输入要修改职工的编号：" << std::endl;
		std::cin >> id;
		int index = this->isExist(id);
		if (index != -1) {
			//找到编号，修改职工
			std::cout << "找到了该职工，可以进行修改操作！" << std::endl;
			delete this->empArray[index];
			int newId;
			std::string newName;
			int newDId;
			std::cout << "请输入新的职工编号：" << std::endl;
			std::cin >> newId;
			std::cout << "请输入新的职工姓名：" << std::endl;
			std::cin >> newName;
			std::cout << "请输入新的职工岗位（1.普通职工 2.经理 3.老板）：" << std::endl;
			std::cin >> newDId;
			Worker* worker = nullptr;
			switch (newDId) {
			case 1: //普通职工
				worker = new Employee(newId, newName, newDId);
				break;
			case 2: //经理
				worker = new Manager(newId, newName, newDId);
				break;
			case 3: //老板
				worker = new Boss(newId, newName, newDId);
				break;
			default:
				break;
			}
			this->empArray[index] = worker;
			std::cout << "修改职工成功！" << std::endl;
			this->save(); //数据同步到文件
		}       
		else {
			std::cout << "未找到该职工，修改失败！" << std::endl;
		}
	}
	system("pause"); //暂停系统
	system("cls"); //清屏
}

void WorkerManager::findEmp() {
	if (fileIsExist == false) {
		std::cout << "文件不存在或记录为空，无法查找！" << std::endl;
		system("pause"); //暂停系统
		system("cls"); //清屏
		return;
	}
	else {
		std::cout << "请输入查找方式（1.按编号查找 2.按姓名查找）：" << std::endl;
		int choice = 0;
		std::cin >> choice;
		if (choice == 1) {
			//按编号查找
			int id;
			std::cout << "请输入要查找的职工编号：" << std::endl;
			std::cin >> id;
			int index = this->isExist(id);
			if (index != -1) {
				//找到编号，显示职工信息
				std::cout << "找到了该职工，信息如下：" << std::endl;
				this->empArray[index]->showInfo();
			}
			else {
				std::cout << "未找到该职工！" << std::endl;
			}
		}
		else if (choice == 2) {
			//按姓名查找
			std::string name;
			std::cout << "请输入要查找的职工姓名：" << std::endl;
			std::cin >> name;
			bool found = false;
			for (int i = 0; i < this->EmpNum; i++) {
				if (this->empArray[i]->name == name) {
					//找到姓名，显示职工信息
					std::cout << "找到了该职工，信息如下：" << std::endl;
					this->empArray[i]->showInfo();
					found = true;
				}
			}
			if (!found) {
				std::cout << "未找到该职工！" << std::endl;
			}
		}
		else {
			std::cout << "输入有误，请重新输入！" << std::endl;
		}
	}
	system("pause"); //暂停系统
	system("cls"); //清屏
}

void WorkerManager::sortEmp() {
	if (fileIsExist == false) {
		std::cout << "文件不存在或记录为空，无法排序！" << std::endl;
		system("pause"); //暂停系统
		system("cls"); //清屏
		return;
	}
	else {
		std::cout << "请选择排序方式: " << std::endl;
		std::cout << "1.按职工编号升序排序" << std::endl;
		std::cout << "2.按职工编号降序排序" << std::endl;
		int choice = 0;
		std::cin >> choice;
		for (int i = 0; i < this->EmpNum - 1; i++) {
			for (int j = 0; j < this->EmpNum - i - 1; j++) {
				bool needSwap = false;
				if (choice == 1) { //升序
					if (this->empArray[j]->workerID > this->empArray[j + 1]->workerID) {
						needSwap = true;
					}
				}
				else if (choice == 2) { //降序
					if (this->empArray[j]->workerID < this->empArray[j + 1]->workerID) {
						needSwap = true;
					}
				}
				if (needSwap) {
					Worker* temp = this->empArray[j];
					this->empArray[j] = this->empArray[j + 1];
					this->empArray[j + 1] = temp;
				}
			}
		}

	}
	std::cout << "排序成功，排序后的结果为：" << std::endl;
	this->save(); //数据同步到文件
	this->showEmp();
}

void WorkerManager::cleanFile() {
	std::cout << "确认清空文件吗？" << std::endl;
	std::cout << "1.确认 2.取消" << std::endl;
	int choice = 0;
	std::cin >> choice;
	if (choice == 1) {
		//清空文件
		std::ofstream ofs;
		ofs.open(FILENAME, std::ios::trunc); //以删除的方式打开文件
		ofs.close();
		//释放堆区数据
		if (this->empArray != nullptr) {
			for (int i = 0; i < this->EmpNum; i++) {
				delete this->empArray[i];
				this->empArray[i] = nullptr;
			}
			delete[] this->empArray;
			this->empArray = nullptr;
		}
		//更新属性
		this->EmpNum = 0;
		this->fileIsExist = false;
		std::cout << "清空文件成功！" << std::endl;
	}
	else {
		std::cout << "取消清空文件操作！" << std::endl;
	}
	system("pause"); //暂停系统
	system("cls"); //清屏
}

WorkerManager::~WorkerManager() {
	if (this->empArray != nullptr) {
		delete[] this->empArray;
		this->empArray = nullptr;
	}
}
