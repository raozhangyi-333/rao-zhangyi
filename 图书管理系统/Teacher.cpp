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
	Person::modifyInfo();              // 先改邮箱（基类字段）
	string newDept;
	cout << "请输入新的部门：";
	cin >> newDept;
	t_department = newDept;
	cout << "部门修改成功！" << endl;
}

Teacher::~Teacher() {}

//========= 文件持久化：先写基类共有字段，再追加部门 =========
void Teacher::writeToFile(ofstream& out) const {
	Person::writeToFile(out);              // id/name/max_borrow/fee/email
	out << " \"" << t_department << "\"";  // 部门
}
void Teacher::readFromFile(ifstream& in) {
	Person::readFromFile(in);              // 先读基类共有字段
	t_department = readQuoted(in);
}
int Teacher::persontype() const { return 2; }