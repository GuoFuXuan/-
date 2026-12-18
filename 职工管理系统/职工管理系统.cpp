#include<iostream>
using namespace std;
#include<string>
#include<cstdlib>
#include<fstream> 
#include"workerManager.h"
#include"worker.h"
#include"boss.h"
#include"employee.h"
#include"manager.h"

int main() {
worker_manager wm;
int choice;
while(true){
wm.show_menu();
cout<<"\t请输入您的选择："<<endl;
cin>>choice;
switch(choice){
	case 0:wm.exist_system();break;
	case 1:wm.add_worker();break;
	case 2:wm.show_worker();break;
	case 3:wm.del_worker();break;
	case 4:wm.mod_worker();break;
	case 5:wm.find_worker();break;
	case 6:wm.sort_worker();break;
	case 7:wm.clean_file();break;
	default:system("cls");break;

}}
	

	system("pause");

	return 0;
}