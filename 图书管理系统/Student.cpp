#include"Student.h"
using namespace std;
Student::Student() : Person() {}
Student::Student(string name1, string id1,string email1, string major1)
	: Person(name1, id1, 10,email1),  major(major1) {
}
string Student::getMajor() const {
	return major; }
int Student::borrowDays() const {
	return 30; }

void Student::show(ostream& os) const {
	Person::show(os);
	os << "major:" << major << endl;
}//查询学生信息

//=========修改个人信息=========
void Student::modifyInfo() {
	Person::modifyInfo();              // 先改邮箱（基类字段）
	string newMajor;
	cout << "请输入新的专业：";
	cin >> newMajor;
	major = newMajor;
	cout << "专业修改成功！" << endl;
}
//========= 文件持久化 =========
void Student::writeToFile(ofstream& out) const {
	Person::writeToFile(out);          // id/name/max_borrow/fee/email
	out << " \"" << major << "\"";    // 专业
}
void Student::readFromFile(ifstream& in) {
	Person::readFromFile(in);          // 先读基类共有字段
	major = readQuoted(in);
}
int Student::persontype() const{ 
	return 1;
}
Student::~Student() {}