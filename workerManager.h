#pragma once
#include <iostream>
#include <fstream>
#include "worker.h"

#define FILENAME "empFile.txt"

class WorkerManager {
public:
	WorkerManager();

	//显示菜单
	void showMenu();

	//退出系统
	void exitSystem();

	//记录职工人数
	int EmpNum;

	//职工数组指针
	Worker** empArray;

	//增加职工
	void addEmp();

	//保存文件
	void save();

	//判断文件是否存在
	bool fileIsExist;

	//统计职工人数
	int getEmpNum();

	//初始化职工信息
	void initEmp();

	//显示职工
	void showEmp();

	//删除职工
	void delEmp();

	//判断职工是否存在
	int isExist(int id);

	//修改职工
	void modEmp();

	//查找职工
	void findEmp();

	//排序职工
	void sortEmp();

	//清空文件
	void cleanFile();

	~WorkerManager();
};
