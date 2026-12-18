#include<iostream>
#include<string>
using namespace std;
#define MAX 1000
struct Person{
    string m_Name;
    int m_Gender;
    int m_Age;
    string m_Phone;
    string m_Addr;
};
struct Addressbooks{
    struct Person personArray[MAX];
    int m_Size;
};
//1,添加联系人函数
void addPerson(Addressbooks *abs){
    if(abs->m_Size == MAX){
        cout<<"通讯录已满，无法添加！"<<endl;
        return;}
    else{
        string name;
        cout<<"请输入姓名："<<endl;
        cin>>name;
        abs->personArray[abs->m_Size].m_Name = name;
        
        cout<<"请输入性别："<<endl;
        cout<<"1---男"<<endl;
        cout<<"2---女"<<endl;
        int gender = 0;
        while(true){
            cin>>gender;
            if(gender == 1 || gender == 2){
                abs->personArray[abs->m_Size].m_Gender = gender;break;}
            else{cout<<"输入有误，请重新输入："<<endl;continue;}
            }

        cout<<"请输入年龄："<<endl;
        int age = 0;
        while(true){
        cin>>age;
        if(age > 0 && age < 150){
            abs->personArray[abs->m_Size].m_Age = age;
            break;}
        else{cout<<"输入有误，请重新输入："<<endl;continue;}
        }
        
        cout<<"请输入电话："<<endl;
        string phone;
        cin>>phone;
        abs->personArray[abs->m_Size].m_Phone = phone;
        
        cout<<"请输入地址："<<endl;
        string addr;
        cin>>addr;
        abs->personArray[abs->m_Size].m_Addr = addr;
        abs->m_Size++;
        cout<<"添加成功！"<<endl;
        system("pause");//请按任意键继续
        system("cls");//清屏操作
    };

};

void showPerson(Addressbooks *abs){
    if(abs->m_Size == 0){
        cout<<"通讯录为空！"<<endl;
    }
    else{
        for(int i = 0;i<abs->m_Size;i++){
            cout<<"姓名："<<abs->personArray[i].m_Name<<"\t";
            cout<<"性别："<<(abs->personArray[i].m_Gender == 1 ? "男" : "女")<<"\t";
            cout<<"年龄："<<abs->personArray[i].m_Age<<"\t";
            cout<<"电话："<<abs->personArray[i].m_Phone<<"\t";
            cout<<"地址："<<abs->personArray[i].m_Addr<<endl;
        };
    };
    system("pause");//请按任意键继续
    system("cls");//清屏操作
};
int isExist(Addressbooks *abs,string name){
    for(int i=0;i<abs->m_Size;i++){
        if(abs->personArray[i].m_Name == name){
            return i;//目标人的数组下标
        };
    };
    return -1;//没有找到
};

void deletePerson(Addressbooks *abs){
    cout<<"请输入要删除的联系人："<<endl;
    string name;
    cin>>name;
    int exist=isExist(abs,name);
    if(exist==-1){cout<<"查无此人！"<<endl;}
    else{
        for(int i = exist;i<abs->m_Size;i++){
            abs->personArray[i] = abs->personArray[i+1];
        };
        abs->m_Size--;
        cout<<"删除成功！"<<endl;
    };
    system("pause");//请按任意键继续
    system("cls");//清屏操作
};

void findPerson(Addressbooks *abs){
    cout<<"请输入要查找的联系人："<<endl;
    string name;
    cin>>name;
    int exist=isExist(abs,name);
    if(exist==-1){cout<<"查无此人！"<<endl;}
    else{
        cout<<"姓名："<<abs->personArray[exist].m_Name<<"\t";
        cout<<"性别："<<(abs->personArray[exist].m_Gender == 1 ? "男" : "女")<<"\t";
        cout<<"年龄："<<abs->personArray[exist].m_Age<<"\t";
        cout<<"电话："<<abs->personArray[exist].m_Phone<<"\t";
        cout<<"地址："<<abs->personArray[exist].m_Addr<<endl;
    };
    system("pause");//请按任意键继续
    system("cls");//清屏操作
};

void modifyPerson(Addressbooks *abs){
    cout<<"请输入要修改的联系人："<<endl;
    string name;
    cin>>name;
    int exist=isExist(abs,name);
    if(exist==-1){cout<<"查无此人！"<<endl;}
    else{
        cout<<"请输入姓名："<<endl;
        cin>>abs->personArray[exist].m_Name;
        
        cout<<"请输入性别："<<endl;
        cout<<"1---男"<<endl;
        cout<<"2---女"<<endl;
        int gender = 0;
        while(true){
            cin>>gender;
            if(gender == 1 || gender == 2){
                abs->personArray[exist].m_Gender = gender;break;}
            else{cout<<"输入有误，请重新输入："<<endl;continue;}
            }

        cout<<"请输入年龄："<<endl;
        int age = 0;
        while(true){
        cin>>age;
        if(age > 0 && age < 150){
            abs->personArray[exist].m_Age = age;
            break;}
        else{cout<<"输入有误，请重新输入："<<endl;continue;}
        }
        
        cout<<"请输入电话："<<endl;
        string phone;
        cin>>phone;
        abs->personArray[exist].m_Phone = phone;
        
        cout<<"请输入地址："<<endl;
        string addr;
        cin>>addr;
        abs->personArray[exist].m_Addr = addr;

        cout<<"修改成功！"<<endl;

    };
    system("pause");//请按任意键继续
    system("cls");//清屏操作
};

void cleanPerson(Addressbooks *abs){
    abs->m_Size = 0;
    cout<<"通讯录已清空！"<<endl;
    system("pause");//请按任意键继续
    system("cls");//清屏操作
};

void showMenu(){
cout<<"***************************"<<endl;
cout<<"*****  1、添加联系人  *****"<<endl;
cout<<"*****  2、显示联系人  *****"<<endl;
cout<<"*****  3、删除联系人  *****"<<endl;
cout<<"*****  4、查找联系人  *****"<<endl;
cout<<"*****  5、修改联系人  *****"<<endl;
cout<<"*****  6、清空联系人  *****"<<endl;
cout<<"*****  0、退出通讯录  *****"<<endl;
cout<<"***************************"<<endl;
};

int main(){
Addressbooks abs;
abs.m_Size = 0;//初始化通讯录人数为0

int select = 0;//创建用户选择输入的变量；

while(true){
    showMenu();
    cin>>select;
    switch(select){
    case 1://1、添加联系人
    addPerson(&abs);
    break;
    case 2://2、显示联系人
    showPerson(&abs);
    break;
    case 3://3、删除联系人
        deletePerson(&abs);break;      
    case 4://4、查找联系人
        findPerson(&abs);break;
    case 5://5、修改联系人
        modifyPerson(&abs);break;
    case 6://6、清空联系人
        cleanPerson(&abs);break;
    case 0://0、退出通讯录
        cout<<"欢迎下次使用！"<<endl;system("pause");return 0;      
};};

    return 0;
};