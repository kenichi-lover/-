#include "workerManager.h"
#include <iostream>
#include "worker.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"

int main() {
	WorkerManager wm;

	int choice = 0; //用户输入选项

	while (true)
	{
		wm.showMenu();
		std::cout << "请输入您的选择" << std::endl;
		std::cin >> choice;
		switch (choice)
		{
		case 0: //退出系统
			std::cout << "欢迎下次使用！" << std::endl;
			wm.exitSystem();
			break;
		case 1: //添加职工
			std::cout << "添加职工功能待实现...(人数)" << std::endl;
			wm.addEmp();
			break;
		case 2: //显示职工
			std::cout << "显示职工功能待实现..." << std::endl;
			wm.showEmp();
			break;
		case 3: //删除职工
			std::cout << "删除职工功能待实现..." << std::endl;
			wm.delEmp();
			break;
		case 4: //修改职工
			std::cout << "修改职工功能待实现..." << std::endl;
			wm.modEmp();
			break;
		case 5: //查找职工
			std::cout << "查找职工功能待实现..." << std::endl;
			wm.findEmp();
			break;
		case 6: //排序职工
			std::cout << "排序职工功能待实现..." << std::endl;
			wm.sortEmp();
			break;
		case 7: //清空文件
			std::cout << "清空文件功能待实现..." << std::endl;
			wm.cleanFile();
			break;
		default:
			system("cls"); //清屏
		}
	}
	
	system("pause");
	return 0;
}
