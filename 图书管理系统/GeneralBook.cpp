#include "GeneralBook.h"

GeneralBook::GeneralBook() : Book() {}   // 默认构造：供 loadBooks 先 new 空对象再 readFromFile

GeneralBook::GeneralBook(int id, string name, string author, string publisher,
    double price, int stock,string subject, string isbn,string CLC)
    : Book(id, name, author, publisher, price, stock,subject) {
    this->isbn = isbn;
    this->CLC_number = CLC;
}
int GeneralBook::bookkind() const { 
    return 1; }
string GeneralBook::getIsbn() const { 
    return isbn; }
string GeneralBook::getCLC() const {
    return CLC_number;
}
void GeneralBook::show(ostream& os) const {
    os << "========= 一般图书 =========" << endl;
    Book::show(os);
    os << "ISBN号：" << isbn << endl;
    os << "CLC号：" << CLC_number << endl;
}
void GeneralBook::addbook_input() {
    cout << "请输入ISBN号：";
    cin >> isbn;
    cout << "请输入分类号(CLC)：";
    cin >> CLC_number;
}
GeneralBook::~GeneralBook() {}

//========= 文件持久化=========
void GeneralBook::writeToFile(ofstream& out) const {
    Book::writeToFile(out);                 
    out << " \"" << isbn << "\"";           // ISBN
    out << " \"" << CLC_number << "\"";     // 中图法分类号
}
void GeneralBook::readFromFile(ifstream& in) {
    Book::readFromFile(in);       
    isbn = readQuoted(in);
    CLC_number = readQuoted(in);
}