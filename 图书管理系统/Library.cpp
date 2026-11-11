#include"Library.h"
#include <fstream>
#include <limits>
#include <iostream>
const string ADMIN_KEY = "swust666";   // 管理员密钥
using namespace std;
Library::Library() {
    loadWhitelist();  
}

//=========加载白名单文件=========
void Library::loadWhitelist() {
    // 加载学生白名单
    ifstream sf("student.txt");
    if (sf.is_open()) {
        string id, name;
        while (sf >> id >> name) {
            studentWhitelist[id] = name;
        }
        sf.close();
    }
    // 加载教师白名单
    ifstream tf("teacher.txt");
    if (tf.is_open()) {
        string id, name;
        while (tf >> id >> name) {
            teacherWhitelist[id] = name;
        }
        tf.close();
    }
}
void Library::showMenu()
{
    cout << "===========图书管理系统===========" << endl;
    cout << "1.增加图书 " << endl;
    cout << "2. 显示全部图书" << endl;
    cout << "3. 查询图书" << endl;
    cout << "4. 删除图书" << endl;
    cout << "0. 退出系统" << endl;
}

void Library::addBook() {
    cout << "============添加新图书===========" << endl;
    cout << "请选择资源类型：" << endl;
    cout << "1. 一般图书" << endl;
    cout << "2. 杂志" << endl;
    cout << "3. 电子资源" << endl;
    cout << "请输入您的选择：";

    int type;
    cin >> type;
    int id, stock;
    string name, author, publisher, subject;
    double price;
    cout << "请输入图书编号：";
    cin >> id;
    cout << "请输入图书名称：";
    cin.ignore();                 // 清掉上一条 cin>> 留下的换行符
    getline(cin, name);
    cout << "请输入作者：";
    getline(cin, author);
    cout << "请输入出版社：";
    getline(cin, publisher);
    cout << "请输入学科分类：";
    getline(cin, subject);
    cout << "请输入价格：";
    cin >> price;
    cout << "请输入库存数量：";
    cin >> stock;
    Book* newBook = nullptr;  // 基类指针接收子类对象
    switch (type) {
    case 1:
        newBook = new GeneralBook(id, name, author, publisher, price, stock, subject, "", "");
        break;
    case 2:
        newBook = new Magazine(id, name, author, publisher, price, stock, subject, 0, "");
        break;
    case 3:
        newBook = new EResource(id, name, author, publisher, price, stock, subject, "", "", 0.0);
        break;
    default:
        cout << "类型选择错误，添加失败！" << endl;
        return;
    }
    // 多态：各自子类自己输入自己的特有字段（ISBN/期数/格式等）
    newBook->addbook_input();
    BookList.push_back(newBook);
    cout << "添加成功！" << endl;
}


// ========== 2. 查询图书功能 ==========
void Library::searchBook() {
    cout << "\n请输入待查询的书籍id：" << endl;
    int search;
    cin >> search;
    bool found = false;

    for (const auto& book : BookList) {
        if (book->getid() == search) {
            cout << *book;  // 友元运算符重载，多态展示
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "没有找到该图书" << endl;
    }
}

// ========== 3. 删除图书功能 ==========
void Library::deleteBook() {
    cout << "\n请输入待删除的书籍id：" << endl;
    int search;
    cin >> search;
    bool found = false;

    for (auto it = BookList.begin(); it != BookList.end(); ) {
        if ((*it)->getid() == search) {
            // 先释放堆内存，再删除容器元素
            delete* it;
            it = BookList.erase(it);
            found = true;
            cout << "删除成功" << endl;
            break;
        }
        else {
            ++it;
        }
    }
    if (!found) {
        cout << "没有找到该图书" << endl;
    }
}

//========显示全部图书==============
void Library::showAllBooks() {
    if (BookList.empty()) {
        cout << "当前没有任何图书！" << endl;
        return;
    }
    cout << "========= 全部图书列表 =========" << endl;
    for (const auto& b : BookList) {
        cout << *b;   // 友元运算符重载：每种资源显示各自信息
        cout << "-----------------------------" << endl;
    }
    cout << "共 " << BookList.size() << " 本图书" << endl;
}

//============保存用户==============
void Library::saveUsers() {
    ofstream fout("users.txt");
    if (!fout.is_open()) {
        cout << "打开 users.txt 失败，无法保存用户！" << endl;
        return;
    }
    for (const auto& p : PersonList) {
        p->writeToFile(fout);   // 多态：学生/教师自己写自己的字段（含类型码+major/department）

        // 借阅记录：先写借了几种，再写 (图书id, 数量, 借期, 应还期)
        fout << " " << p->getBorrowSize();
        for (int i = 0; i < p->getBorrowSize(); i++) {
            fout << " " << p->getBorrowBook(i)->getid()
                << " " << p->getBorrowNum(i)
                << " " << p->getBorrowDateY(i)
                << " " << p->getBorrowDateM(i)
                << " " << p->getBorrowDateD(i)
                << " " << p->getDueDateY(i)
                << " " << p->getDueDateM(i)
                << " " << p->getDueDateD(i);
        }

        fout << endl;
    }
    fout.close();
    cout << "用户数据已保存到 users.txt" << endl;
}
//=============读取用户==============
void Library::loadUsers() {
    ifstream fin("users.txt");
    if (!fin.is_open()) {
        return; 
    }
    int kind;
    while (fin >> kind) {
        Person* np = nullptr;
        if (kind == 1)      np = new Student(); 
        else if (kind == 2) np = new Teacher();
        else
        { //处理错误类型码：istream 的成员函数：从输入流里跳过（丢弃）字符，不往变量里读
            fin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        np->readFromFile(fin);   // 多态：+ major/department

        // 读借阅记录：每一条按图书id在BookList里找回书，重建Book*
        int borrowSize;
        fin >> borrowSize;
        for (int i = 0; i < borrowSize; i++) {
            int bid, cnt, by, bm, bd, dy, dm, dd;
            fin >> bid >> cnt >> by >> bm >> bd >> dy >> dm >> dd;
            Book* b = findBook(bid);
            if (b) np->addBorrowRecord(b, cnt, by, bm, bd, dy, dm, dd);
        }
        PersonList.push_back(np);
    }
    fin.close();
    cout << "已从 users.txt 读取 " << PersonList.size() << " 位用户" << endl;
}
//==============保存图书============
void Library::saveBooks() {
    ofstream fout("books.txt");
    if (!fout.is_open()) {
        cout << "打开 books.txt 失败，无法保存图书！" << endl;
        return;
    }
    for (const auto& b : BookList) {
        b->writeToFile(fout);   
        fout << endl;
    }
    fout.close();
    cout << "图书数据已保存到 books.txt" << endl;
}

//=============读取图书==============
void Library::loadBooks() {
    ifstream fin("books.txt");
    if (!fin.is_open()) {
        return;                          /*读取文件思路：
                                            - 先读第一个数字kind（类型码 1/2/3）→ 决定new哪个子类
                                            - 然后nb->readFromFile(fin)→ 把后面的字段一个个读进对象里
                                            - `push_back进BookList`*/
    }
    int kind;
    while (fin >> kind) {
        Book* nb = nullptr;
        switch (kind) {
        case 1:  nb = new GeneralBook(); break;   
        case 2:  nb = new Magazine();     break;
        case 3:  nb = new EResource();    break;
        default: fin.ignore(numeric_limits<streamsize>::max(), '\n'); continue;
        }
        nb->readFromFile(fin);  
        BookList.push_back(nb);
    }
    fin.close();
    cout << "已从 books.txt 读取 " << BookList.size() << " 本图书" << endl;
}

//================查找工具函数============
    // 按ID查找用户，找不到返回nullptr
    Person* Library::findUser(string id) {
        for (auto& user : PersonList)
        {
            if (user->getid() == id)
            {
                return user;
            }
        }
        return nullptr;
    }

    // 按ID查找图书，找不到返回nullptr
    Book* Library::findBook(int id) {
        for (auto& book : BookList) {
            if (book->getid() == id) {
                return book;
            }
        }
        return nullptr;
    }

    //==========系统内借书程序==========
    void Library::borrowBook() {
        string userId;
        int bookId, borrowNum;
        cout << "请输入用户编号：";
        cin >> userId;
        cout << "请输入图书编号：";
        cin >> bookId;
        cout << "请输入借阅数量：";
        cin >> borrowNum;

        // 复用工具函数查找
        Person* user = findUser(userId);
        Book* book = findBook(bookId);

        if (!user) {
            cout << "错误：未找到对应用户！" << endl;
            return;
        }
        if (!book) {
            cout << "错误：未找到对应图书！" << endl;
            return;
        }

        // 多态：自动匹配学生/教师的借阅规则
        user->borrowbook(*book, borrowNum);
    }
    //================系统内还书程序=========
    void Library::returnBook() {
        string userId;
        int bookId, returnNum;
        cout << "请输入用户编号：";
        cin >> userId;
        cout << "请输入图书编号：";
        cin >> bookId;
        cout << "请输入归还数量：";
        cin >> returnNum;

        Person* user = findUser(userId);
        Book* book = findBook(bookId);

        if (!user) {
            cout << "错误：未找到对应用户！" << endl;
            return;
        }
        if (!book) {
            cout << "错误：未找到对应图书！" << endl;
            return;
        }

        // 多态：自动匹配对应身份的归还逻辑
        user->returnbook(*book, returnNum);
    }

   
// =============系统主循环============
    void Library::run() {
        int choice;
        while (true) {
            cout << "===========图书借阅管理系统=========" << endl;
            cout << "1. 教师身份登录" << endl;
            cout << "2. 学生身份登录" << endl;
            cout << "3. 图书管理员登录" << endl;
            cout << "0. 退出系统" << endl;
            cout << "请选择登录身份：";
            cin >> choice;

            switch (choice) {
            case 1:
                runTeacherMenu();  // 进入教师端完整操作循环
                break;
            case 2:
                runStudentMenu();  // 进入学生端完整操作循环
                break;
            case 3: 
                runAdminMenu(); 
                break;
            case 0:
                cout << "感谢使用图书馆管理系统，再见！" << endl;
                return;
            default:
                cout << "输入错误，请选择 0~2 的选项！" << endl;
                break;
            }
        }
    }

void Library::searchUser() {
    string id;
    cout << "请输入用户编号：";
    cin >> id;

    Person* user = findUser(id);
    if (user) {
        cout << *user;  

    }
    else {
        cout << "未找到对应用户" << endl;
    }
}

//=============登录功能=============
// userType 与 persontype() 编号一致：1=学生，2=教师
bool Library::login(int userType) {
    string id;
    cout << "请输入您的" << (userType == 2 ? "工号" : "学号") << "：";
    cin >> id;
    currentUser = findUser(id);
    if (currentUser) {
        if (currentUser->persontype() != userType) {
            cout << "该账号不是" << (userType == 2 ? "教师" : "学生") << "账号！" << endl;
            currentUser = nullptr;
            return false;
        }
        cout << "登录成功，欢迎您，" << currentUser->getname() << "！" << endl;
        return true;
    }
    cout << "该" << (userType == 2 ? "工号" : "学号") << "尚未注册，登录失败！" << endl;
    return false;
}

// ================添加教师=============
void Library::addTeacher() {
    cout << "\n=== 注册教师账号 ===" << endl;

    string id, email, department;
    cout << "请输入工号：";
    cin >> id;
    auto it = teacherWhitelist.find(id);
    if (it == teacherWhitelist.end()) {
        cout << "工号 " << id << " 有误，无法注册！" << endl;
        return;
    }
    string name = it->second;   // 从白名单取姓名
    cout << "姓名：" << name << endl;
    cout << "请输入联系邮箱：";
    cin >> email;
    cout << "请输入所属部门：";
    cin >> department;
    Person* newTeacher = new Teacher(name, id, email, department);
    PersonList.push_back(newTeacher);
    cout << "教师账号创建成功！" << endl;
}
//============教师端主循环============
void Library::runTeacherMenu() {
    int choice2;
    while (true) {
        showMenu_t();  // 显示教师端功能菜单
        cout << "请输入您的选择：";
        cin >> choice2;

        switch (choice2) {
        case 1:
            login(2);      // 登录（教师，persontype=2）
            break;
        case 2:
            addTeacher();   // 注册
            break;
        case 3:
            searchBook();   // 查询图书
            break;
        case 4:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            borrowBook();
            break;
        case 5:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            returnBook();
            break;
        case 6:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            cout << *currentUser;   // 查询个人信息
            break;
        case 7:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            currentUser->modifyInfo();  // 修改个人信息
            break;
        case 0:
            cout << "已退出教师端，返回身份选择界面" << endl;
            currentUser = nullptr;
            return;  // 退出教师端循环，回到上一层身份选择
        default:
            cout << "输入错误，请选择 0~7 的选项！" << endl;
            break;
        }
    }
}

void Library::showMenu_t()
{
    cout << "============教师端管理系统============" << endl;
    cout << "1. 登录" << endl;
    cout << "2. 注册个人信息" << endl;
    cout << "3. 查询图书" << endl;
    cout << "4. 借阅图书" << endl;
    cout << "5. 归还图书" << endl;
    cout << "6. 查询个人信息" << endl;
    cout << "7. 修改个人信息" << endl;
    cout << "0. 退出" << endl;
}
void Library::showMenu_s()
{
    cout << "===========学生端管理系统============" << endl;
    cout << "1. 登录" << endl;
    cout << "2. 注册个人信息" << endl;
    cout << "3. 查询图书" << endl;
    cout << "4. 借阅图书" << endl;
    cout << "5. 归还图书" << endl;
    cout << "6. 查询个人信息" << endl;
    cout << "7. 修改个人信息" << endl;
    cout << "0. 退出" << endl;
}
void Library::addStudent() {
    cout << "========注册学生账号=======" << endl;
    string id, email, majorname;
    cout << "请输入学号：";
    cin >> id;
    auto it = studentWhitelist.find(id);
    if (it == studentWhitelist.end()) {
        cout << "学号 " << id << " 不在学生白名单中，无法注册！" << endl;
        return;
    }
    string name = it->second;   // 从白名单取姓名
    cout << "姓名：" << name << endl;

    cout << "请输入联系邮箱：";
    cin >> email;
    cout << "请输入所在专业：";
    cin >> majorname;

    Person* newStudent = new Student(name, id, email, majorname);
    PersonList.push_back(newStudent);

    cout << "学生账号创建成功！" << endl;
}
//============= 学生端主循环===============
void Library::runStudentMenu() {
    int choice2;
    while (true) {
        showMenu_s();  // 显示功能菜单
        cout << "请输入您的选择：";
        cin >> choice2;

        switch (choice2) {
        case 1:
            login(1);      // 登录（学生，persontype=1）
            break;
        case 2:
            addStudent();   // 注册
            break;
        case 3:
            searchBook();   // 查询图书
            break;
        case 4:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            borrowBook();
            break;
        case 5:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            returnBook();
            break;
        case 6:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            cout << *currentUser;   // 查询个人信息
            break;
        case 7:
            if (!currentUser) { cout << "请先登录！" << endl; break; }
            currentUser->modifyInfo();  // 修改个人信息
            break;
        case 0:
            cout << "已退出学生端，返回身份选择界面" << endl;
            currentUser = nullptr;
            return;  // 退出循环，回到上一层身份选择
        default:
            cout << "输入错误，请选择 0~7 的选项！" << endl;
            break;
        }
    }
}
//============图书管理员端主循环===========
void Library::runAdminMenu() {
    string key;
    cout << "请输入管理员密钥：";
    cin >> key;
    if (key != ADMIN_KEY) {
        cout << "密钥错误，无权限进入管理员系统！" << endl;
        return;
    }
    cout << "管理员验证通过，进入图书管理系统" << endl;

    while (true) {
        showMenu();   
        cout << "请输入您的选择：";
        int c;
        cin >> c;
        switch (c) {
        case 1: addBook(); break;      
        case 2: showAllBooks(); break; 
        case 3: searchBook(); break;   // 查询图书
        case 4: deleteBook(); break;  
        case 0:
            cout << "已退出管理员系统" << endl;
            return;
        default:
            cout << "输入错误，请选择 0~4 的选项！" << endl;
            break;
        }
    }
}

Library::~Library() {
    for (auto book : BookList) {
        delete book;         
    }
    BookList.clear();

    for (auto p : PersonList) {   
        delete p;
    }
    PersonList.clear();
}
