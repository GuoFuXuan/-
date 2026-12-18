#include"employee.h"
employee::employee(int id,string name,int did){
    this->w_id=id;
    this->w_name=name;
    this->w_dep_id=did;
}
void employee::show_info(){
    cout<<"职工编号："<<this->w_id
    <<"\t职工姓名："<<this->w_name
    <<"\t岗位:"<<this->w_dep_id
    <<"\t岗位职责：完成经理交给的任务"<<endl;
}

string employee::get_name(){
    return string("员工");
}