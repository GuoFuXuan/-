#pragma once
#include<iostream>
using namespace std;
#include"worker.h"

class employee:public worker{
    public:
    employee(int id,string name,int did);
    virtual void show_info();
    virtual string get_name();
};