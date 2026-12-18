#include"manager.h"
manager::manager(int id,string name,int did){
    this->w_id=id;
    this->w_name=name;
    this->w_dep_id=did;
}
void manager::show_info(){
    cout<<"职工编号："<<this->w_id
    <<"\t职工姓名："<<this->w_name
    <<"\t岗位:"<<this->w_dep_id
    <<"\t岗位职责：完成老板交给的任务，并下发任务给员工"<<endl;
}
string manager::get_name(){
    return string("经理");
}