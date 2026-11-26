#pragma once
#include <chrono>
#include <string>
#include <iostream>
#include<vector>
#include "Book.h"
using namespace std;
using namespace std::chrono;
struct BorrowRecord {
    Book* book;
    int count;
    year_month_day borrowDate;
    year_month_day dueDate;
};
class Person
{
	protected:
		string id;
		string name;
        string email;
        int max_borrow = 0;          
        double overdue_fee = 0.0;    // 累计欠费（未交的罚款总额）
        vector<BorrowRecord> borrowList;
public:
    Person();
    Person(string name1, string id1,int max_borrow1,string email1);
    
    // 通用借阅行为
    void borrowbook(Book& book, int num);
    void returnbook(Book& book, int num);
    double calcOverdueFee(const BorrowRecord& record, int returnNum) const;  // 计算超期罚款
    string getid()const;
    string getname()const;  
    string getemail()const;
    int getmax_borrow()const;
   
    // 供文件保存读取借阅记录
    int getBorrowSize() const;        // 借了几种书
    Book* getBorrowBook(int i) const; // 第i种是哪本书
    int getBorrowNum(int i) const;    // 第i种借了几本
    void addBorrowRecord(Book* book, int count);
    double getOverdueFee() const;   // 查当前累计欠费
    //供文件加载时重建借阅记录
    int getBorrowDateY(int i) const;
    int getBorrowDateM(int i) const;
    int getBorrowDateD(int i) const;
    int getDueDateY(int i) const;
    int getDueDateM(int i) const;
    int getDueDateD(int i) const;
    void setMaxBorrow(int v);         //加载时恢复剩余额度
    void addBorrowRecord(Book* book, int count,
        int by, int bm, int bd, int dy, int dm, int dd);
    void setOverdueFee(double v);   // 加载文件时恢复欠费
    void clearOverdueFee();         // 欠费清零
    virtual void show(ostream& os) const;
    virtual int borrowDays() const;
    virtual void modifyInfo() = 0;   // 修改个人信息
    // 文件持久化
    virtual void writeToFile(ofstream& out) const;   
    virtual void readFromFile(ifstream& in);         
    virtual int persontype() const = 0;     // 1=学生 2=教师（供保存/读取判断类型）
    virtual ~Person();
    friend ostream& operator<<(ostream& os, const Person& p) {
        p.show(os);
        return os;
    }
    
};