#pragma once
#include"Person.h"
using namespace std;
class Student : public Person
{
private:
	string major;
public:
	Student();
	Student(string name1, string id1, string email1, string major1);
	string getMajor() const;  
	int borrowDays() const override;
	void show(ostream& os) const override;
	void modifyInfo() override;
	void writeToFile(ofstream& out) const override;
	void readFromFile(ifstream& in) override;
	int persontype() const override;   // 返回1（学生）
	~Student() override;
};

