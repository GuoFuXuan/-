#pragma once
#include<iostream>
#include<string>
using namespace std;
class worker{
    public:
    virtual void show_info()=0;
    virtual string get_name()=0;
    int w_id;
    string w_name;
    int w_dep_id;
    virtual ~worker() {}
};