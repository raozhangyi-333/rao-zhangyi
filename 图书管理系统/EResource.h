#pragma once
#include "Book.h"

class EResource : public Book
{
private:
    string format;   // 特有：文件格式 PDF/EPUB
    string URL;
    double size;    // 特有：文件大小 MB

public:
    EResource();
    EResource(int id, string name, string author, string publisher,
        double price, int stock, string subject,string format, string url,double size);
    int bookkind() const override;   // 返回3
    string getFormat() const;
    string geturl() const;
    double getSize() const;
    void show(ostream& os) const override;
    void addbook_input() override;
    void writeToFile(ofstream& out) const override;
    void readFromFile(ifstream& in) override;
    ~EResource()override;
};

