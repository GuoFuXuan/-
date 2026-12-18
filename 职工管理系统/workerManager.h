#pragma once
#include<iostream>
using namespace std;
#include"worker.h"
#include<fstream>
#define FILENAME "empFile.txt"

class worker_manager{
    public:
    worker_manager();
    void show_menu();
    void exist_system();
    void add_worker();
    void save();
    bool w_FileIsEmpty;
    int get_num();
    void init_worker();
    void show_worker();
    void del_worker();
    int IsExist(int id);

    void mod_worker();
    void find_worker();
    void sort_worker();
    void clean_file();
    int w_num;
    worker ** w_arry;
    ~worker_manager();
    
};