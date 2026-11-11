#include "EResource.h"
EResource::EResource() : Book(), format(""), size(0.0) {}
EResource::EResource(int id, string name, string author, string publisher,
    double price, int stock,string subject, string format,string url, double size)
    : Book(id, name, author, publisher, price, stock,subject),
    format(format),
    URL(url),
    size(size) {
}
int EResource::bookkind() const { 
    return 3; }
string EResource::getFormat() const { 
    return format; }
string EResource::geturl() const {
    return URL;
}
double EResource::getSize() const { 
    return size; }

void EResource::show(ostream& os) const {
    os << "======== 电子资源 ========" << endl;
    Book::show(os);
    os << "文件格式：" << format << endl;
    os << "文件大小：" << size << " MB" << endl;
}
void EResource::addbook_input() {
    cout << "请输入文件格式：";
    cin >> format;
    cout << "请输入网址：";
    cin >> URL;
    cout << "请输入文件大小(MB)：";
    cin >> size;
}
EResource::~EResource() {}

//========= 文件持久化=========
void EResource::writeToFile(ofstream& out) const {
    Book::writeToFile(out);            
    out << " \"" << format << "\"";     // 文件格式
    out << " \"" << URL << "\"";        // 访问网址
    out << " " << size;                 // 文件大小
}
void EResource::readFromFile(ifstream& in) {
    Book::readFromFile(in);             // 先读共有字段
    format = readQuoted(in);
    URL = readQuoted(in);
    in >> size;
}