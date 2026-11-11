#include "magazine.h"
Magazine::Magazine() : Book() {}
Magazine::Magazine(int id, string name, string author, string publisher,
    double price, int stock, string subject,int issue, string issn)
    : Book(id, name, author, publisher, price, stock,subject), 
    issue(issue),
    issn(issn)
{
    
}
int Magazine::bookkind() const { 
    return 2; }
int Magazine::getIssue() const { 
    return issue; }
string Magazine::getIssn() const { 
    return issn; }
void Magazine::show(ostream& os) const {
    os << "=== 杂 志 ===" << endl;
    Book::show(os);
    os << "期   数：" << issue << endl;
    os << "ISSN号：" << issn << endl;
}
void Magazine::addbook_input() {
    cout << "请输入期数：";
    cin >> issue;
    cout << "请输入ISSN刊号：";
    cin >> issn;
}
Magazine::~Magazine() {}

//========= 文件持久化=========
void Magazine::writeToFile(ofstream& out) const {
    Book::writeToFile(out);         // 共有字段
    out << " " << issue;            // 期数
    out << " \"" << issn << "\"";   // ISSN刊号
}
void Magazine::readFromFile(ifstream& in) {
    Book::readFromFile(in);        
    in >> issue;
    issn = readQuoted(in);
}
