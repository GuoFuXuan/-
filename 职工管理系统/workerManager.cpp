#include"workerManager.h"
#include <cstdlib>
#include"employee.h"
#include"manager.h"
#include"boss.h"
worker_manager::worker_manager(){
    this->w_FileIsEmpty = false;
    ifstream ifs;
    ifs.open(FILENAME,ios::in);
    if(!ifs.is_open()){
        cout<<"文件不存在！"<<endl;
        this->w_num=0;
        this->w_FileIsEmpty=true;
        this->w_arry=NULL;
        ifs.close();
        return;
    }
    char ch;
    ifs>>ch;
    if(ifs.eof()){
        cout<<"文件为空！"<<endl;
        this->w_num=0;
        this->w_FileIsEmpty=true;
        this->w_arry=NULL;
        ifs.close();
        return;
    }
    int num=this->get_num();
    this->w_num=num;
    this->w_arry=new worker*[this->w_num];
    init_worker();
    // for (int i = 0; i < w_num; i++)
	// {
	// 	cout << "职工号： " << this->w_arry[i]->w_id
	// 		<< " 职工姓名： " << this->w_arry[i]->w_name
	// 		<< " 部门编号： " << this->w_arry[i]->w_dep_id << endl;
	// }
}
worker_manager::~worker_manager(){
    if(this->w_arry!=NULL){
        for(int i=0;i<this->w_num;i++){
            if(this->w_arry[i]!=NULL){
                delete this->w_arry[i];
            }
        }
        delete[]this->w_arry;
        this->w_arry = NULL;
    }
}
void worker_manager::show_menu(){
    cout<<"\t欢迎使用职工管理系统！"<<endl;
    cout<<"\t0.退出管理程序"<<endl;
    cout<<"\t1.增加职工信息"<<endl;
    cout<<"\t2.显示职工信息"<<endl;
    cout<<"\t3.删除离职职工"<<endl;
    cout<<"\t4.修改职工信息"<<endl;
    cout<<"\t5.查找职工信息"<<endl;
    cout<<"\t6.按照编号排序"<<endl;
    cout<<"\t7.清空所有文档"<<endl;
}
void worker_manager::exist_system(){
    cout<<"欢迎下次使用！"<<endl;
    system("pause");
    exit(0);
}
void worker_manager::add_worker(){
    cout<<"请输入添加职工数量："<<endl;
    int add_num = 0;
    cin>>add_num;
    if(cin.fail() || add_num<=0)
    {
    cin.clear();
    cin.ignore(1024,'\n');
    cout<<"输入有误！"<<endl;
    system("pause"); system("cls");
    return;
    }
    if(add_num>0){
        int new_size = this->w_num + add_num;
        worker**newspace = new worker*[new_size];
        if(this->w_arry!=NULL){
            for(int i=0;i<this->w_num;i++){
                newspace[i]=this->w_arry[i];
            }
        }
    for(int i=0;i<add_num;i++){
        int id;
        string name;
        int select;
        cout<<"请输入第"<<i+1<<"个新员工编号："<<endl;
        cin>>id;
        cout<<"请输入第"<<i+1<<"个新员姓名："<<endl;
        cin>>name;
        cout<<"请选择该员工的职位："<<endl;
        cout<<"1、普通职工"<<endl;
        cout<<"2、经理"<<endl;
        cout<<"3、老板"<<endl;
        cin>>select;

        worker*worker = NULL;
        switch(select){
            case 1:worker = new employee(id,name,select);break;
            case 2:worker = new manager(id,name,select);break;
            case 3:worker = new boss(id,name,select);break;
            default:cout<<"职位输入有误，请重新输入："<<endl;continue;
        }
        newspace[this->w_num+i]=worker;}
    delete[]this->w_arry;
    this->w_arry = newspace;
    this->w_num = new_size;
    this->w_FileIsEmpty=false;
    cout<<"成功添加"<<add_num<<"名新职工！"<<endl;
    this->save();}
    else{cout<<"输入有误！"<<endl;}
    system("pause");
    system("cls");
}

void worker_manager::save(){
    ofstream ofs;
    ofs.open(FILENAME,ios::out);
    for(int i=0;i<this->w_num;i++){
        ofs<<this->w_arry[i]->w_id<<" "
        <<this->w_arry[i]->w_name<<" "
        <<this->w_arry[i]->w_dep_id<<endl;
    }
    ofs.close();
}

int worker_manager::get_num(){
    ifstream ifs;
    ifs.open(FILENAME,ios::in);
    int id;
    string name;
    int did;
    int num=0;
    while(ifs>>id && ifs>>name && ifs>>did){num++;}
    ifs.close();
    return num;
}

void worker_manager::init_worker(){
    ifstream ifs;
    ifs.open(FILENAME,ios::in);
    int id;
    string name;
    int did;
    int index = 0;
    while(ifs>>id && ifs>>name && ifs>>did){
        worker*worker=NULL;
        if(did==1){worker=new employee(id,name,did);}
        else if(did==2){worker=new manager(id,name,did);}
        else{worker=new boss(id,name,did);}
        this->w_arry[index]=worker;
        index++;
    }
}

void worker_manager::show_worker(){
    if(this->w_FileIsEmpty){
        cout<<"文件不存在或记录为空！"<<endl;
    }
    else{
        for(int i=0;i<w_num;i++){
            this->w_arry[i]->show_info();
        }
    }
    system("pause");
    system("cls");
}

int worker_manager::IsExist(int id){
    int index=-1;
    for(int i=0;i<this->w_num;i++){
        if(this->w_arry[i]->w_id==id){index=i;break;}
    }
    return index;
}

void worker_manager::del_worker(){
    if(this->w_FileIsEmpty){cout<<"文件不存在或记录为空！"<<endl;}
    else
    {
        cout<<"请输入想要删除的职工号："<<endl;
        int id=0;
        cin>>id;
        if(cin.fail() || id<=0){
            cin.clear();
            cin.ignore(1024,'\n');
            cout<<"输入有误！"<<endl;
            system("pause"); system("cls");
            return;}
        int index=this->IsExist(id);
        if(index!=-1){
            for(int i=index;i<this->w_num-1;i++){
                this->w_arry[i]=this->w_arry[i+1];
            }
            this->w_arry[this->w_num-1]=NULL;        // ③ 尾部清空，避免重复指针
            this->w_num--;
            if(this->w_num==0){this->w_FileIsEmpty=true;}
            this->save();
            cout<<"删除成功！"<<endl;
        }
        else{cout<<"删除失败，未找到该职工！"<<endl;}
    }
    system("pause");
    system("cls");
}

void worker_manager::mod_worker(){
      if(this->w_FileIsEmpty){cout<<"文件不存在或记录为空！"<<endl;}
      else
      {
        cout<<"请输入修改职工的编号："<<endl;
        int id;
        cin>>id;
        int ret=this->IsExist(id);
        if(ret!=-1){
            
            int new_id=0;
            string new_name="";
            int new_select=0;
            cout<<"查到："<<id<<"号职工，请输入新的职工号："<<endl;
            cin>>new_id;
            cout<<"请输入新姓名："<<endl;
            cin>>new_name;
            cout<<"请输入岗位："<<endl;
            cout<<"1、普通职工"<<endl;
            cout<<"2、经理"<<endl;
            cout<<"3、老板"<<endl;
            cin>>new_select;
            
            worker*new_worker=NULL;
            switch(new_select){
                case 1:new_worker=new employee(new_id,new_name,new_select);break;
                case 2:new_worker=new manager(new_id,new_name,new_select);break;
                case 3:new_worker=new boss(new_id,new_name,new_select);break;
                default:break;
            }
            delete this->w_arry[ret];
            this->w_arry[ret]=new_worker;

            cout<<"修改成功！"<<endl;
            this->save();
        }
        else{cout<<"修改失败，查无此人！"<<endl;}
      }
      system("pause");
      system("cls");
}

void worker_manager::find_worker(){
    if(this->w_FileIsEmpty){cout<<"文件不存在或记录为空！"<<endl;}
    else
    {
        cout<<"请输入查找的方式："<<endl;
        cout<<"1、按职工编号查找"<<endl;
        cout<<"2、按姓名查找"<<endl;
        int select=0;
        cin>>select;
        if(select==1){
            int id;
            cout<<"请输入要查找的职工编号："<<endl;
            cin>>id;
            int ret=IsExist(id);
            if(ret!=-1){
                cout<<"查找成功！该职工信息如下："<<endl;
                this->w_arry[ret]->show_info();
            }
            else{cout<<"查找失败！查无此人！"<<endl;}
        }
        else if(select==2){
            string name;
            cout<<"请输入要查找的姓名："<<endl;
            cin>>name;
            bool flag=false;
            for(int i=0;i<w_num;i++){
                if(w_arry[i]->w_name==name){
                    cout<<"查找成功！姓名为："<<w_arry[i]->w_name<<"的职工信息如下："<<endl;
                    flag=true;
                    this->w_arry[i]->show_info();
                }
            }
            if(flag==false){cout<<"查无此人！"<<endl;}
        }
        else{cout<<"输入选项有误！"<<endl;}
    }
    system("pause");
    system("cls");
}

void worker_manager::sort_worker(){
    if(this->w_FileIsEmpty){
        cout<<"文件不存在或记录为空！"<<endl;system("pause");system("cls");}
    else{
        cout<<"请输入排序方式："<<endl;
        cout<<"1、按职工号进行升序"<<endl;
        cout<<"2、按职工号进行降序"<<endl;
        int select=0;
        cin>>select;
        for(int i=0;i<w_num;i++){
            int minormax=i;
            for(int j=i+1;j<w_num;j++){
                if(select==1){
                    if(w_arry[minormax]->w_id>w_arry[j]->w_id){minormax=j;}
                }
                else{
                    if(w_arry[minormax]->w_id<w_arry[j]->w_id){minormax=j;}
                }
            }
            if(i!=minormax){
                worker*temp=w_arry[i];
                w_arry[i]=w_arry[minormax];
                w_arry[minormax]=temp;
            }
        }
        cout<<"排序成功，排序后结果为："<<endl;
        this->save();
        this->show_worker();
    }
}

void worker_manager::clean_file(){
    cout<<"确认清空？"<<endl;
    cout<<"1、确定"<<endl;
    cout<<"2、返回"<<endl;
    int select=0;
    cin>>select;
    if(select==1){
        ofstream ofs(FILENAME,ios::trunc);
        ofs.close();
        if(this->w_arry!=NULL){
            for(int i=0;i<this->w_num;i++){
                if(this->w_arry[i]!=NULL){
                    delete this->w_arry[i];
                }
            }
            this->w_num=0;
            delete[] this->w_arry;
            this->w_arry=NULL;
            this->w_FileIsEmpty=true;
        }
        cout<<"清除成功！"<<endl;
    }
    system("pause");
    system("cls");
}