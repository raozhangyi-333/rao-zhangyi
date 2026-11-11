#include"Book.h"
using namespace std;
Book::Book(){}
Book::Book(int id1, string name1, string author1,
	string publisher1, double price1, int stock1,string subject1) {
	book_id = id1;
	book_name = name1;
	author = author1;
	publisher = publisher1;
	price = price1;
	stock = stock1;
	subject = subject1;
}//初始化书本

int Book::getstock()const {
	return stock;
}
int Book::getid() const{
	return book_id;
};
string Book::getname() {
	return book_name;
};
void Book::show(ostream& os) const{
	os << "name:" << book_name << endl;
	os << "id:" << book_id << endl;
	os << "publisher:" << publisher << endl;
	os << "stock:" << stock << endl;
	os << "price:" << price << endl;
}
string Book::getauthor()const { 
	return author; }
string Book::getpublisher()const { 
	return publisher; }
string Book::getsubject() const{
	return subject; }
double Book::getprice()const { 
	return price; }

//查询书本信息
void Book::addstock(int add1) {
	stock += add1;

}
void Book::deplete(int dep1) {
	stock -= dep1;
}//修改书本信息

bool Book::isIdValid()
{
	if (book_id >= 10000 && book_id <= 19999)
	{
		return true;  // 合法
	}
	else
	{
		return false; // 非法
	}
}
//判断id合法性
Book::~Book() {}

//========= 文件持久化：基类写/读共有字段 =========
void Book::writeToFile(ofstream& out) const {
    out << bookkind() << " " << book_id
        << " \"" << book_name << "\""
        << " \"" << author << "\""
        << " \"" << publisher << "\""
        << " \"" << subject << "\""
        << " " << price << " " << stock;
}
void Book::readFromFile(ifstream& in) {
    in >> book_id;
    book_name = readQuoted(in);
    author = readQuoted(in);
    publisher = readQuoted(in);
    subject = readQuoted(in);
    in >> price >> stock;
}