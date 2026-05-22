#include<iostream>
#include<windows.h>
#include<conio.h>
#include<fstream>
#include<stdio.h>
#include<cstring>
using namespace std;

//                  GLOBAL ARRAYS

int roll1[20], matric1[20], fsc1[20], ecat1[20], rollnum, password;
string name1[20], username;
string sroll[20], smatric[20], sfsc[20], secat[20], sagg[20];
fstream signup, student, temp;

//                  FUNCTIONS
string getField(string line, int x);
void SignUp();
void LoS();
void Header();
void options();
void add_std();
void addstd1();
void delete_std();
void update_std();
void view_std();
void stu_list();
void stuLogin();
void studentData();
void department(string x);
float agg(int x);
void check();

//                  MAIN

int main()
{
    int choice;
    int opt;
    system("cls");
    system("color 0B");
    Header();
    cout<<"PRESS 1 IF YOU ARE STAFF MEMBER/ADMIN OR 2 IF YOU ARE A STUDENT : ";
    cin>>choice;
    if(choice==1)
    {
        LoS();
    }
    else if(choice==2)
    {
        stuLogin();
    }
    else if (choice!=1 || choice!=2)
    {
        cout<<"INVALID CHOICE !";
        Sleep(350);
        main();
    }
    while(true)
    {
        Header();
        options();
        cout<<"Enter your option = ";
        cin>>opt;
        if(opt==1)
        {
            add_std();
        }
        else if(opt==2)
        {
            system("cls");
            Header();
            view_std();
        }
        else if(opt==3)
        {
            delete_std();
        }
        else if(opt==4)
        {
            update_std();
        }
        else if(opt==5)
        {
            stu_list();

        }
        else if(opt==6)
        {
            system("cls");
            exit(0);
        }
        else if(opt!=1 ||opt!=2 ||opt!=3 ||opt!=4 ||opt!=5 ||opt!=6)
        {
            cout<<"INVALID CHOICE ! ";
            Sleep(500);
        }
    }
}

//                  LOGO
void Header()
{
    cout<<"***********************************************************\n";
    cout<<"*******University Admission Management System (UAMS)*******\n";
    cout<<"***********************************************************\n";
}

//                  LOGIN OR SIGNUP

void LoS()
{
    string u, user;
    int p, opt, pass;
    cout<<"ENTER 1 TO SIGN UP OR 2 TO LOGIN : ";
    cin>>opt;
    if (opt==1)
    {
        SignUp();
    }
    else if (opt==2)
    {
        system("cls");
        Header();
        signup.open("SignUp.txt",ios::in);
        signup>>u;
        signup>>p;
        while(user!=u || pass!=p)
        {
            cout<<"ENTER THE ADMIN USERNAME = ";
            cin>>user;
            cout<<"ENTER THE ADMIN PASSWORD = ";
            cin>>pass;
            if(u!=user || pass!=p)
            {
                cout<<"WRONG, PLEASE TRY AGAIN !\n";
                Sleep(500);
                system("cls");
                Header();
            }
        }

        cout<<"Welcome !";
        Sleep(500);
        system("cls");
    }
    else if (opt!=1 || opt!=2)
    {
        cout<<"\nINVALID CHOICE";
        Sleep(400);
        system("cls");
        Header();
        LoS();
    }
}

//                  OPTIONS
void options()
{
    int opt;
    cout<<"-----------------------------------------------\n";
    cout<<"-----------------Main Menu---------------------\n";
    cout<<"1- Add Student \n";
    cout<<"2- View Record \n";
    cout<<"3- Delete Record \n";
    cout<<"4- Update Record \n";
    cout<<"5- View Student List \n";
    cout<<"6- Exit/Terminate program \n";
    cout<<"----------------------------------------------- \n";
}

//                  ADDING STUDENTS
void add_std()
{
    addstd1();
    system("cls");
    Header();
    cout<<"OK DONE, NOW YOU CAN USE VIEW BUTTON TO SEE THE RECORD\n";
    cout<<"Press any key to continue";
    getch();
    system("cls");
}

//                  VIEW RECORD
void view_std()
{
    check();
    int choice;
    cout<<"WHOSE DATA DO YOU WANT TO SEE ? (Starting from 0) = ";
    cin>>choice;
    if(name1[choice]=="\0")
    {
        cout<<"INVALID";
        Sleep(400);
        system("cls");
        Header();
        view_std();
    }
    else
    {
        cout<<"THE NAME OF THE STUDENT IS = "<<name1[choice]<<endl;
        cout<<"THE ROLL NUMBER OF THE STUDENT IS = "<<sroll[choice]<<endl;
        cout<<"THE MATRIC MARKS OF THE STUDENT IS = "<<smatric[choice]<<endl;
        cout<<"THE FSC MARKS OF THE STUDENT IS = "<<sfsc[choice]<<endl;
        cout<<"THE ECAT MARKS OF THE STUDENT IS = "<<secat[choice]<<endl;
        cout<<"THE AGGREGATE OF THE STUDENT IS = "<<sagg[choice]<<"%"<<endl;
    
    cout<<"Press any key to go back to menu";
    getch();
    system("cls");
    }
}

//                  ADDING STUDENT 1
void addstd1()
{
    int count=0;
    system("cls");
    Header();
    for(int i=0;i<20;i++)
    {
        student.open("StudentData.txt",ios::app);
        count++;
        char opt;
        cout<<"ENTER NAME OF THE STUDENT = ";
        cin.ignore();
        getline(cin,name1[i]);
        cout<<"ENTER ROLL NUMBER OF THE STUDENT = ";
        cin>>roll1[i];
        cout<<"ENTER MATRIC MARKS OF THE STUDENT = ";
        cin>>matric1[i];
        cout<<"ENTER FSC MARKS OF THE STUDENT = ";
        cin>>fsc1[i];
        cout<<"ENTER ECAT MARKS OF THE STUDENT = ";
        cin>>ecat1[i];

        student<<name1[i]<<",";
        student<<roll1[i]<<",";
        student<<matric1[i]<<",";
        student<<fsc1[i]<<",";
        student<<ecat1[i]<<",";
        student<<agg(i)<<endl;       

        cout<<"THE AGGREGATE IS "<<agg(i)<<"%"<<endl;
        cout<<"Press Y to add new student or else press N = ";
        cin>>opt;
        if(opt=='N' || opt=='n')
        {
            {break;}
        }
        system("cls");
        Header();
        student.close();
    }
    check();
}

//                  UPDATE
void update_std()
{
    string line;
    int count = 0;
    int opt;
    cout<<"ENTER THE STUDENT'S NUMBER WHOSE DATA YOU WANT TO UPDATE (Starting from 0) = ";
    cin>>opt;
    system("cls");
    Header();
    check();
    if(name1[opt]=="\0")
    {
        cout<<"NO DATA FOUND ! ";
        Sleep(400);
        system("cls");
        Header();
        update_std();
    }
    else
    {
        student.open("StudentData.txt", ios::in);
        temp.open("Temp.txt", ios::out);
        while (getline(student, line))
        {
            if (count==opt)
            {
                cout<<"ENTER NAME OF THE STUDENT = ";
                cin.ignore();
                cin>>name1[opt];
                cout<<"ENTER ROLL NUMBER OF THE STUDENT = ";
                cin>>roll1[opt];
                cout<<"ENTER MATRIC MARKS OF THE STUDENT = ";
                cin>>matric1[opt];
                cout<<"ENTER FSC MARKS OF THE STUDENT = ";
                cin>>fsc1[opt];
                cout<<"ENTER ECAT MARKS OF THE STUDENT = ";
                cin>>ecat1[opt];
                temp<<name1[opt]<<",";
                temp<<roll1[opt]<<",";
                temp<<matric1[opt]<<",";
                temp<<fsc1[opt]<<",";
                temp<<ecat1[opt]<<",";
                temp<<agg(opt)<<endl;
                cout<<"THE AGGREGATE IS "<<agg(opt)<<"%"<<endl;
            }
            else
            {
                temp<<line<<endl;
            }
            count++;
        }
        student.close();
        temp.close();
        remove("StudentData.txt");
        rename("Temp.txt", "StudentData.txt");

        cout << "DATA UPDATED ! ";
        getch();
        system("cls");
    }
}

//                  DELETE
void delete_std()
{
    int count = 0;
    string line;
    int opt;
    cout << "ENTER THE STUDENT'S NUMBER WHOSE DATA YOU WANT DELETED (Starting from 0) = ";
    cin >> opt;
    check();
    if(name1[opt]=="\0")
    {
        cout<<"NO STUDENT FOUND";
        Sleep(400);
        system("cls");
        Header();
        delete_std();
    }
    student.open("StudentData.txt", ios::in);
    temp.open("Temp.txt", ios::out);
    while (getline(student, line))
    {
        if (count != opt)
        {
            temp << line << endl;
        }
        count++;
    }
    student.close();
    temp.close();
    remove("StudentData.txt");
    rename("Temp.txt", "StudentData.txt");
    cout << "DATA DELETED ! ";
    getch();
    system("cls");
}

//                  STUDENT LIST
void stu_list()
{
    check();
    system("cls");
    Header();
    for(int i = 0;i<20;i++)
    {
        if(name1[i]=="\0")
        {break;}
        cout<<"STUDENT "<<i<<" : "<<name1[i]<<endl;
    }
    cout<<"Press any key to go back to main menu ";
    getch();
    system("cls");
}

//                  AGGREGATE
float agg(int x)
{
    float aggregate = 17*(matric1[x]/1100.0)+50*(fsc1[x]/520.0)+17*(ecat1[x]/400.0);
    return aggregate;
}

//                  STUDENT LOGIN
void stuLogin()
{
    int find=0;
    int x=0;
    check();
    string pass;
    system("cls");
    while(pass!="student")
    {
        Header();
        cout<<" ENTER YOUR ROLL NUMBER : ";
        cin>>rollnum;
        x=0;
        find=0;
        while(x<20)
        {
            if(sroll[x]==to_string(rollnum))
            {
                find++;
                break;
            }
            x++;
        }

        if(find>0)
        {
            cout<<"ENTER YOUR PASSWORD : ";
            cin>>pass;
            if(pass!="student")
            {
                cout<<"WRONG PASSWORD !!!";
                Sleep(550);
            }
            system("cls");
        }
        else
        {
            cout<<"NO DATA FOUND ! ";
            Sleep(400);
            system("cls");
            Header();
            stuLogin();
        }
    }
    cout<<"SUCCESSFUL LOGIN !";
    Sleep(550);
    system("cls");
    studentData();
}

//                  STUDENT DATA VIEW
void studentData()
{
    int count=0;
    string line;
    student.open("StudentData.txt",ios::in);
    while(getline(student,line))
    {
        sroll[count]=getField(line, 2);
        if(sroll[count]==to_string(rollnum))
        {
            break;
        }
        count++;
    }
    student.close();

    check();
    Header();
    cout<<"\n";
    cout<<"NAME          | \t "<<name1[count]<<endl;
    cout<<"MATRIC MARKS  | \t "<<smatric[count]<<endl;
    cout<<"FSC MARKS     | \t "<<sfsc[count]<<endl;
    cout<<"ECAT          | \t "<<secat[count]<<endl;
    cout<<"AGGREGATE     | \t "<<sagg[count]<<endl;
    department(sagg[count]);
    cout<<"Press any key to go back to Login screen ";
    getch();
    system("cls");
    main();
}

//                  DEPARTMENT
void department(string x)
{
    if(stof(x)>=90)
    {
        cout<<"DEPARTMENT    | \t COMPUTER SCIENCE"<<endl;
        cout<<"BRANCH        | \t UET LAHORE"<<endl;
    }
    else if(stof(x)>=80)
    {
        cout<<"DEPARTMENT    | \t COMPUTER SCIENCE"<<endl;
        cout<<"BRANCH        | \t UET KSK"<<endl;
    }
    else if(stof(x)>=70)
    {
        cout<<"DEPARTMENT    | \t COMPUTER SCIENCE"<<endl;
        cout<<"BRANCH        | \t UET FAISALABAD"<<endl;
    }
    else if(stof(x)>=60)
    {
        cout<<"DEPARTMENT    | \t COMPUTER SCIENCE"<<endl;
        cout<<"BRANCH        | \t UET NAROWAL"<<endl;
    }
    else if(stof(x)>=50)
    {
        cout<<"DEPARTMENT    | \t COMPUTER SCIENCE"<<endl;
        cout<<"BRANCH        | \t UET RACHNA CAMPUS"<<endl;
    }
    else if(stof(x)<50)
    {
        cout<<"SORRY YOUR MERIT WAS TOO LOW, BETTER LUCK NEXT TIME"<<endl;
    }
}

//                  SIGN UP
void SignUp()
{
    system("cls");
    Header();
    cout<<"ENTER THE NEW USERNAME : ";
    cin>>username;
    cout<<"ENTER THE NEW PASSWORD : ";
    cin>>password;
    signup.open("SignUp.txt", ios::out);
    {
        signup<<username<<endl;
        signup<<password;
    }
    signup.close();
    cout<<"SIGNUP SUCCESSFUL"<<endl<<endl;
    cout<<"PRESS ANY KEY TO GO BACK TO MAIN MENU ";
    getch();
    system("cls");
    main();
}

//                  GET FIELD
string getField(string line, int x)
{
    string item;
    int comma=1;
    for(int i = 0 ; i < line.length() ; i++)
    {
        if(line[i]==',')
        {
            comma++;
        }
        if(comma==x)
        {
            if(line[i]==',')
            {
                continue;
            }
            item=item+line[i];
        }
    }
    return item;
}

//                  CHECK
void check()
{
    string line;
    student.open("StudentData.txt",ios::in);
    int i=0;
    while(getline(student,line))
    {
        name1[i]=getField(line, 1);
        sroll[i]=getField(line, 2);
        smatric[i]=getField(line, 3);
        sfsc[i]=getField(line, 4);
        secat[i]=getField(line, 5);
        sagg[i]=getField(line, 6);
        i++;
    }
    student.close();
}