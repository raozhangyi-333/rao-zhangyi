#pragma once
#include<iostream>
#include<string>
#include<fstream>
using namespace std;

// 读取一个 "..." 引号包裹的字符串（如 "C++ Primer" -> 返回 C++ Primer）
// 放到头文件里：Book 及其子类、Person、Library 都能用，多重包含用 inline 防重定义
inline string readQuoted(istream& in) {
    char c;
    in >> c;              // 读掉开头的 "
    string s;
    getline(in, s, '"');  // 读到下一个 " 为止
    return s;
}

class Book
{
protected:
	int book_id;
	string book_name;
	int stock;
    string subject;
	string author;
	double price;
	string publisher;
public:
    Book();
    Book(int id1, string name1, string author1,
        string publisher1, double price1, int stock1,string subject1);
    int getid()const;
    string getname();
    string getauthor()const;
    string getpublisher()const;
    string getsubject()const;
    double getprice()const;
    int getstock()const;
    void addstock(int add1);
    void deplete(int dep1);
    bool isIdValid();
    virtual void show(ostream& os) const;
    virtual int bookkind() const = 0;// 返回图书类型码（1一般图书 / 2杂志 / 3电子资源）供给保存信息判断
    virtual void addbook_input() = 0; // 子类自己输入特有字段（多态）
    // 文件持久化：基类写/读共有字段，子类 override 后追加自己的特有字段
    virtual void writeToFile(ofstream& out) const;   // 保存到文件（多态）
    virtual void readFromFile(ifstream& in);         // 从文件恢复（多态）
    virtual ~Book();

    // 友元运算符重载：cout << *b 自动调 show(os)，多态分发
    friend ostream& operator<<(ostream& os, const Book& b) {
        b.show(os);
        return os;
    }

};
	//所借图书自超期之日起，按每天0.05元的标准收取超期使用费，10日内归还的免收超期使用费；
	// 超期11日(含)以上的图书， 自第11日起，按每天0.1元的标准收取超期使用费；归还日期若处于寒暑假期间，
	// 可在开学后2周内归还，2周内仍未归还的图书，将继续计算超期。