#pragma once
#include "Book.h"
class GeneralBook : public Book
{
private:
    string isbn;
    string CLC_number;// 中图法分类号，如 "TP312"
public:
    GeneralBook();
    GeneralBook(int id, string name, string author, string publisher,
        double price, int stock,string subject, string isbn,string CLC);
    string getIsbn() const;  
    string getCLC() const;// 供保存读取
    int bookkind() const override;   // 返回1
    void show(ostream& os) const override;
    void addbook_input() override;
    void writeToFile(ofstream& out) const override;
    void readFromFile(ifstream& in) override;
    ~GeneralBook() override;
};
