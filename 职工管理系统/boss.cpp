#include"boss.h"
boss::boss(int id,string name,int did){
    this->w_id=id;
    this->w_name=name;
    this->w_dep_id=did;
}
void boss::show_info(){
    cout<<"职工编号："<<this->w_id
    <<"\t职工姓名："<<this->w_name
    <<"\t岗位:"<<this->w_dep_id
    <<"\t岗位职责：管理公司所有的事务"<<endl;
}

string boss::get_name(){
    return string("老板");
}