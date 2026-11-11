#pragma once
#include"Person.h"
using namespace std;
class Teacher : public Person
{
private:
	string t_department;
public:
	Teacher();
	Teacher(string name, string id,string email1,string department1);
	string getDepartment() const;
	void show(ostream& os) const override;
	void modifyInfo() override;
	int borrowDays() const override;
	void writeToFile(ofstream& out) const override;
	void readFromFile(ifstream& in) override;
	int persontype() const override;   // 返回2（教师）
	~Teacher() override;
};