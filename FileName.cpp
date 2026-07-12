#include <iostream>
#include<fstream>
#include<string>
using namespace std;
const int MAX = 1000;
class displaymenu
{
public:
    void Displaymenu()
    {
        cout << " ---------------------通讯录管理系统--------------------- " << endl;
        cout << "|                                                        |" << endl;
        cout << "|        1.新建联系人                                    |" << endl;
        cout << "|        2.查询联系人                                    |" << endl;
        cout << "|        3.删除联系人                                    |" << endl;
        cout << "|        4.修改联系人信息                                |" << endl;
        cout << "|        5.浏览联系人信息                                |" << endl;
        cout << "|        6.将联系人的信息从手机转存到手机卡              |" << endl;
        cout << "|        7.将联系人的信息从手机卡转存到手机              |" << endl;
        cout << "|        8.将手机卡中存储的联系人信息复制到手机中        |" << endl;
        cout << "|        9.将手机中存储的联系人信息复制到手机卡中        |" << endl;
        cout << "|        0.退出管理系统                                  |" << endl;
        cout << "|                                                        |" << endl;
        cout << " -------------------------------------------------------- " << endl;
    }
};
class contact//1.手机联系人类
{
private:
    string name;
    string phonenumber;
public:
    contact() {}
    contact(string n, string p) :name(n), phonenumber(p) {}
    void setcontact(string n, string p)
    {
        name = n;
        phonenumber = p;
    }
    void setcontactname(string n)
    {
        name = n;
    }
    void setcontactphonenumber(string p)
    {
        phonenumber = p;
    }
    string getcontactname()
    {
        return name;
    }
    string getcontactphonenumber()
    {
        return phonenumber;
    }
    void modifycontact(contact& c)
    {
        cin >> c;
    }
    friend ostream& operator<<(ostream& os, const contact& c);
    friend istream& operator>>(istream& is, contact& c);
};
istream& operator>>(istream& is, contact& c)
{
    cout << "请输入新的联系人姓名:";
    is >> c.name;
    cout << "请输入新的联系人电话号码:";
    is >> c.phonenumber;
    return is;
}
ostream& operator<<(ostream& os, const contact& c)
{
    os << "姓名:" << c.name << endl;
    os << "电话:" << c.phonenumber << endl;
    return os;
}
class simcontact :public contact//2.手机卡联系人
{
private:
    string from;
    string qq;
public:
    void setsimcontact(string f, string q)
    {
        from = f;
        qq = q;
    }
    void modifycontact(simcontact& c)
    {
        cin >> c;
    }
    string getname()
    {
        string temp;
        temp = getcontactname();
        return temp;
    }
    string getnum()
    {
        string temp;
        temp = getcontactphonenumber();
        return temp;
    }
    string getfrom()
    {
        return from;
    }
    string getqq()
    {
        return qq;
    }
    friend ostream& operator<<(ostream& os, simcontact& c);
    friend istream& operator>>(istream& is, simcontact& c);
};
istream& operator>>(istream& is, simcontact& c)
{
    string tempname, tempphonenumber;
    cout << "请输入SIM卡联系人的姓名:";
    is >> tempname;
    c.setcontactname(tempname);
    cout << "请输入SIM卡联系人的电话号码:";
    is >> tempphonenumber;
    c.setcontactphonenumber(tempphonenumber);
    cout << "请输入SIM卡联系人的籍贯:";
    is >> c.from;
    cout << "请输入SIM卡联系人的QQ号:";
    is >> c.qq;
    return is;
}
ostream& operator<<(ostream& os, simcontact& c)
{
    os << "姓名:" << c.getcontactname() << endl;
    os << "电话:" << c.getcontactphonenumber() << endl;
    os << "籍贯:" << c.from << endl;
    os << "QQ号:" << c.qq << endl;
    return os;
}
class contactbook  //3.通讯簿抽象类
{
public:
    virtual void addperson() = 0;
    virtual void deleteperson(string name) = 0;
    virtual void Displayinfo() = 0;
    virtual void modifyinfo(string name) = 0;
    virtual void searchshow(string name) = 0;
};
class phonecontactbook :public contactbook  //4.手机通讯簿类
{
private:
    int phonecount;
    contact arr[MAX];
public:
    phonecontactbook()//构造函数:读取文本文件中的数据,并根据文件内容创建联系人对象数组
    {
        phonecount = 0;
        string name, number;
        ifstream i;
        i.open("phonebook.txt");
        if (!i.is_open())
        {
            cout << "--------------------文件打开失败--------------------" << endl;
            return;
        }
        else
        {
            while (i >> name >> number && phonecount < MAX)
            {
                arr[phonecount].setcontact(name, number);
                phonecount++;
            }
            i.close();
        }
    }
    ~phonecontactbook()//析构函数:将对象数组中的内容写入到文本文件中
    {
        ofstream o;
        o.open("phonebook.txt");
        for (int i = 0; i < phonecount; i++)
        {
            o << arr[i].getcontactname() << " " << arr[i].getcontactphonenumber() << endl;
        }
        o.close();
    }
    string getname(int i)
    {
        return arr[i].getcontactname();
    }
    string getnum(int i)
    {
        return arr[i].getcontactphonenumber();
    }
    virtual void addperson() override//增加函数:增加一个联系人
    {
        if (phonecount > MAX)
        {
            cout << "--------------------手机通讯录已满!--------------------" << endl;
            return;
        }
        cin >> arr[phonecount];
        phonecount++;
        cout << "-----------------已成功添加联系人至手机通讯簿中!-----------------" << endl;
        system("pause");
        system("cls");
    }
    virtual void deleteperson(string name) override//删除操作:删除一个联系人
    {
        for (int i = 0; i < phonecount; i++)
        {
            if (arr[i].getcontactname() == name)
            {
                for (int j = i; j < phonecount - 1; j++)
                {
                    arr[j] = arr[j + 1];
                }
                phonecount--;
                cout << "--------------------已删除手机中该联系人!--------------------" << endl;
                system("pause");
                system("cls");
                return;
            }
        }
        cout << "--------------------手机通讯录中未找到该联系人--------------------" << endl;
        system("pause");
        system("cls");
    }
    virtual void Displayinfo() override
    {
        if (phonecount == 0)
        {
            system("cls");
            cout << "-----------------------手机通讯录中暂无联系人----------------------" << endl;
            return;
        }
        else
        {
            cout << "---------------------手机通讯录中全部联系人信息--------------------" << endl;
            for (int i = 0; i < phonecount; i++)
            {
                cout << arr[i] << endl;
            }
        }
    }
    virtual void modifyinfo(string name) override
    {
        if (phonecount == 0)
        {
            system("cls");
            cout << "--------------------手机通讯录中暂无联系人--------------------" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < phonecount; i++)
            {
                if (arr[i].getcontactname() == name)
                {
                    cin >> arr[i];
                    cout << "------------------------------修改成功-----------------------------" << endl;
                    return;
                }
            }
            cout << "------------------手机通讯录中未找到该联系人------------------" << endl;
        }
    }
    virtual void searchshow(string name) override
    {
        if (phonecount == 0)
        {

            cout << "-----------------------手机通讯录中暂无联系人----------------------" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < phonecount; i++)
            {
                if (arr[i].getcontactname() == name)
                {
                    cout << "------------------------------查询成功-----------------------------" << endl;
                    cout << arr[i] << endl;
                    return;
                }
            }
            cout << "-------------------手机通讯录中未找到该联系人------------------" << endl;
        }
    }
    int getcount()
    {
        return phonecount;
    }
    contact getcontact(int i)
    {
        return arr[i];
    }
    bool has(string name)
    {
        for (int i = 0; i < phonecount; i++)
        {
            if (arr[i].getcontactname() == name)
            {
                return true;
            }
        }
        return false;
    }
    void add1(string n, string num)
    {
        if (phonecount >= MAX)
        {
            return;
        }
        arr[phonecount].setcontact(n, num);
        phonecount++;
    }
};
class simcontactbook :public contactbook  //5.手机卡通信簿类
{
private:
    int simcount;
    simcontact simarr[MAX];
public:
    simcontactbook()
    {
        simcount = 0;
        string name, number;
        ifstream i;
        i.open("simbook.txt");
        if (!i.is_open())
        {
            cout << "--------------------文件打开失败--------------------" << endl;
            return;
        }
        else
        {
            while (i >> name >> number && simcount < MAX)
            {
                simarr[simcount].setcontact(name, number);
                simcount++;
            }
            i.close();
        }
    }
    ~simcontactbook()//析构函数:将对象数组中的内容写入到文本文件中
    {
        ofstream o;
        o.open("simbook.txt");
        for (int i = 0; i < simcount; i++)
        {
            o << simarr[i].getcontactname() << " " << simarr[i].getcontactphonenumber() << endl;
        }
        o.close();
    }
    string getname(int i)
    {
        return simarr[i].getname();
    }
    string getnum(int i)
    {
        return simarr[i].getnum();
    }
    virtual void addperson() override//增加函数:增加一个联系人
    {
        if (simcount > MAX)
        {
            system("cls");
            cout << "--------------------手机卡通讯录已满!--------------------" << endl;
            return;
        }
        cin >> simarr[simcount];
        simcount++;
        cout << "----------------已成功添加联系人至手机卡通讯簿中!----------------" << endl;
        system("pause");
        system("cls");
    }
    virtual void deleteperson(string name) override//删除操作:删除一个联系人
    {
        for (int i = 0; i < simcount; i++)
        {
            if (simarr[i].getcontactname() == name)
            {
                for (int j = i; j < simcount - 1; j++)
                {
                    simarr[j] = simarr[j + 1];
                }
                simcount--;
                cout << "-----------------已删除手机卡中该联系人!-----------------" << endl;
                system("pause");
                system("cls");
                return;
            }
        }
        cout << "---------------------手机卡中未找到该联系人-------------------" << endl;
        system("pause");
        system("cls");
    }
    virtual void Displayinfo() override
    {
        if (simcount == 0)
        {
            system("cls");
            cout << "----------------------手机卡通讯录中暂无联系人---------------------" << endl;
            return;
        }
        else
        {
            cout << "---------------------手机卡通讯录中全部联系人信息------------------" << endl;
            for (int i = 0; i < simcount; i++)
            {
                cout << simarr[i] << endl;
            }
        }
    }
    virtual void modifyinfo(string name) override
    {
        if (simcount == 0)
        {
            system("cls");
            cout << "-----------------手机卡通讯录中暂无联系人-----------------" << endl;
            system("pause");
            system("cls");
            return;
        }
        else
        {
            for (int i = 0; i < simcount; i++)
            {
                if (simarr[i].getcontactname() == name)
                {
                    cin >> simarr[i];
                    cout << "------------------------------修改成功-----------------------------" << endl;
                    return;
                }
            }
            cout << "------------------手机卡中未找到该联系人------------------" << endl;
        }
    }
    virtual void searchshow(string name) override
    {
        if (simcount == 0)
        {
            system("cls");
            cout << "----------------------手机卡通讯录中暂无联系人---------------------" << endl;
            return;
        }
        else
        {
            for (int i = 0; i < simcount; i++)
            {
                if (simarr[i].getcontactname() == name)
                {
                    cout << "------------------------------查询成功-----------------------------" << endl;
                    cout << simarr[i] << endl;
                    return;
                }
            }
            cout << "------------------手机卡中未找到该联系人------------------" << endl;
        }
    }
    int getcount()
    {
        return simcount;
    }
    simcontact getcontact(int i)
    {
        return simarr[i];
    }
    bool has(string name)
    {
        for (int i = 0; i < simcount; i++)
        {
            if (simarr[i].getcontactname() == name)
            {
                return true;
            }
        }
        return false;
    }
    void add1(string n, string num)
    {
        if (simcount >= MAX)
        {
            return;
        }
        simarr[simcount].setcontact(n, num);
        simcount++;
    }
};
class user :public displaymenu  //6.用户类
{
private:
    phonecontactbook A;//手机通讯簿
    simcontactbook B;//手机卡通讯簿
    contactbook* C;//基类指针
public:
    void add()//添加联系人
    {
        int choice;
        system("cls");
        cout << "请选择添加至哪个通讯录:1---手机     2---手机卡     3---两个都添加" << endl;
        cin >> choice;
        if (choice == 1 || choice == 3)
        {
            system("cls");
            cout << "------------------------添加至手机通讯簿中-----------------------" << endl;
            C = &A;
            C->addperson();
        }
        if (choice == 2 || choice == 3)
        {
            system("cls");
            cout << "-----------------------添加至手机卡通讯簿中----------------------" << endl;
            C = &B;
            C->addperson();
        }
    }
    void del()//删除联系人
    {
        int choice;
        system("cls");
        string name1;
        cout << "请输入要删除联系人的姓名:";
        cin >> name1;
        cout << "请选择删除哪个通讯录中的该联系人:1---手机     2---手机卡     3---两个都删除" << endl;
        cin >> choice;
        if (choice == 1 || choice == 3)
        {
            system("cls");
            C = &A;
            C->deleteperson(name1);
        }
        if (choice == 2 || choice == 3)
        {
            system("cls");
            C = &B;
            C->deleteperson(name1);
        }
    }
    void display()
    {
        int choice;
        system("cls");
        cout << "请选择显示哪个通讯录中的全部联系人:1---手机     2---手机卡     3---两个都显示" << endl;
        cin >> choice;
        if (choice == 1 || choice == 3)
        {
            system("cls");
            cout << "--------------------------手机中全部联系人-------------------------" << endl;
            C = &A;
            C->Displayinfo();
            system("pause");
            system("cls");
        }
        if (choice == 2 || choice == 3)
        {
            system("cls");
            cout << "-------------------------手机卡中全部联系人------------------------" << endl;
            C = &B;
            C->Displayinfo();
            system("pause");
            system("cls");
        }
    }
    void modify()
    {
        int choice;
        system("cls");
        string name1;
        cout << "请输入要修改的联系人姓名:";
        cin >> name1;
        cout << "请选择修改哪个通讯录中该联系人的信息:1---手机     2---手机卡     3---两个都修改" << endl;
        cin >> choice;
        if (choice == 1 || choice == 3)
        {
            system("cls");
            cout << "--------------------------手机中全部联系人-------------------------" << endl;
            C = &A;
            C->modifyinfo(name1);
            system("pause");
            system("cls");
        }
        if (choice == 2 || choice == 3)
        {
            system("cls");
            cout << "-------------------------手机卡中全部联系人------------------------" << endl;
            C = &B;
            C->modifyinfo(name1);
            system("pause");
            system("cls");
        }
    }
    void searchshow()
    {
        int choice;
        system("cls");
        string name1;
        cout << "请输入要查询的联系人姓名:";
        cin >> name1;
        cout << "请选择查询哪个通讯录中该联系人的信息:1---手机     2---手机卡     3---两个都查询" << endl;
        cin >> choice;
        if (choice == 1 || choice == 3)
        {
            system("cls");
            cout << "--------------------------手机中全部联系人-------------------------" << endl;
            C = &A;
            C->searchshow(name1);
            system("pause");
            system("cls");
        }
        if (choice == 2 || choice == 3)
        {
            system("cls");
            cout << "-------------------------手机卡中全部联系人------------------------" << endl;
            C = &B;
            C->searchshow(name1);
            system("pause");
            system("cls");
        }
    }
    void simtophone()
    {
        string name;
        system("cls");
        cout << "请输入要迁移的联系人姓名:";
        cin >> name;
        int num;
        num = B.getcount();
        if (num == 0)
        {
            system("cls");
            cout << "------------------手机卡通讯簿中暂无联系人无法迁移------------------" << endl;
            return;
        }
        for (int i = 0; i < num; i++)
        {
            if (A.has(name))
            {
                system("cls");
                cout << "------------------手机通讯簿中已存在该联系人------------------" << endl;
                system("pause");
                system("cls");
                return;
            }
            else
            {
                system("cls");
                string num1 = B.getnum(i);
                A.add1(name, num1);
                cout << "------------------联系人信息已成功从手机卡移动到手机中!------------------" << endl;
                system("pause");
                system("cls");
            }
        }
    }
    void phonetosim()
    {
        string name;
        system("cls");
        cout << "请输入要迁移的联系人姓名:";
        cin >> name;
        int num;
        num = A.getcount();
        if (num == 0)
        {
            system("cls");
            cout << "------------------手机通讯簿中暂无联系人无法迁移------------------" << endl;
            system("pause");
            system("cls");
            return;
        }
        for (int i = 0; i < num; i++)
        {
            if (B.has(name))
            {
                system("cls");
                cout << "------------------手机卡通讯簿中已存在该联系人------------------" << endl;
                system("pause");
                system("cls");
                return;
            }
            else
            {
                system("cls");
                string num1 = A.getnum(i);
                B.add1(name, num1);
                cout << "------------------联系人信息已成功从手机移动到手机卡中!------------------" << endl;
                system("pause");
                system("cls");
            }
        }
    }
    void allsimtophone()
    {
        int num;
        system("cls");
        num = B.getcount();
        if (num == 0)
        {
            system("cls");
            cout << "------------------手机卡通讯簿中暂无联系人无法迁移------------------" << endl;
            system("pause");
            system("cls");
            return;
        }
        for (int i = 0; i < num; i++)
        {
            system("cls");
            string n = B.getname(i);
            string num = B.getnum(i);
            if (!A.has(n))
            {
                A.add1(n, num);
            }
        }
        cout << "------------------全部联系人信息已成功从手机卡复制到手机中!------------------" << endl;
        system("pause");
        system("cls");
        return;
    }
    void allphonetosim()
    {
        int num;
        system("cls");
        num = A.getcount();
        if (num == 0)
        {
            system("cls");
            cout << "------------------手机通讯簿中暂无联系人无法迁移------------------" << endl;
            system("pause");
            system("cls");
            return;
        }
        for (int i = 0; i < num; i++)
        {
            string n = A.getname(i);
            string num = A.getnum(i);
            if (!B.has(n))
            {
                B.add1(n, num);
            }
        }
        cout << "------------------全部联系人信息已成功从手机复制到手机卡中!------------------" << endl;
        system("pause");
        system("cls");
        return;
    }
};
int main()
{
    ofstream outFile("phonebook.txt");
    ofstream out("simbook.txt");
    user u;
    int select;
    while (true)
    {
        u.Displaymenu();
        cout << "请输入功能序号:";
        cin >> select;
        switch (select)
        {
        case 1://新建联系人
            u.add();
            break;
        case 2://查询联系人
            u.searchshow();
            break;
        case 3://删除联系人
            u.del();
            break;
        case 4://修改联系人信息
            u.modify();
            break;
        case 5://浏览联系人信息
            u.display();
            break;
        case 6://将联系人的信息从手机转存到手机卡
            u.phonetosim();
            break;
        case 7://将联系人的信息从手机卡转存到手机
            u.simtophone();
            break;
        case 8://将手机卡中存储的联系人信息复制到手机中
            u.allsimtophone();
            break;
        case 9://将手机中存储的联系人信息复制到手机卡中
            u.allphonetosim();
            break;
        case 0://退出管理系统
            system("cls");
            cout << " ---------您已退出通讯录管理系统--------- " << endl;
            system("pause");
            system("cls");
            break;
        default:
            system("cls");
            break;
        }
    }
    system("pause");
    return 0;
}
