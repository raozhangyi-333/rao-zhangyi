#include"Teacher.h"
using namespace std;
Teacher::Teacher() : Person() {}
Teacher::Teacher(string name, string id,string email1, string department1)
	: Person(name, id, 50,email1),  t_department(department1) {
}
string Teacher::getDepartment() const { 
	return t_department; }
int Teacher::borrowDays() const { 
	return 60; }   // 教师借期60天

void Teacher::show(ostream& os) const{
	Person::show(os);
	os << "department:" << t_department << endl;
}

//=========修改个人信息=========
void Teacher::modifyInfo() {
	Person::modifyInfo();              
	string newDept;
	cout << "请输入新的部门：";
	cin >> newDept;
	t_department = newDept;
	cout << "部门修改成功！" << endl;
}

Teacher::~Teacher() {}

//========= 文件持久化 =========
void Teacher::writeToFile(ofstream& out) const {
	Person::writeToFile(out);             
	out << " \"" << t_department << "\"";  
}
void Teacher::readFromFile(ifstream& in) {
	Person::readFromFile(in);              
	t_department = readQuoted(in);
}
int Teacher::persontype() const { return 2; }