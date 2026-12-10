#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <memory>
#include <cctype>

#include "Library.h"
#include "Menu.h"



bool readLine(std::string& s)
{
    if (!std::getline(std::cin, s)) return false;
    while (!s.empty() && (s[s.size() - 1] == '\r' || s[s.size() - 1] == '\n'))
        s.erase(s.size() - 1);
    return true;
}

bool parseInt(const std::string& s, int& v)
{
    std::string t = s;
    while (!t.empty() && (t[0] == ' ' || t[0] == '\t')) t.erase(0, 1);
    while (!t.empty() && (t[t.size() - 1] == ' ' || t[t.size() - 1] == '\t')) t.erase(t.size() - 1);

    if (t.empty()) return false;
    for (std::size_t i = 0; i < t.size(); i++)
        if (!isdigit((unsigned char)t[i])) return false;
    v = atoi(t.c_str());
    return true;
}

int inputInt(const std::string& tip)
{
    while (true)
    {
        std::cout << tip;
        std::string s;
        if (!readLine(s)) return -1;
        int v;
        if (parseInt(s, v)) return v;
        std::cout << "  输入有误，请输入一个整数！" << std::endl;
    }
}

int inputIntDefault(const std::string& tip, int def)
{
    while (true)
    {
        std::cout << tip;
        std::string s;
        if (!readLine(s)) return def;
        if (s.empty()) return def;
        int v;
        if (parseInt(s, v)) return v;
        std::cout << "  输入有误，请重新输入！" << std::endl;
    }
}

std::string inputString(const std::string& tip)
{
    while (true)
    {
        std::cout << tip;
        std::string s;
        if (!readLine(s)) return "";
        if (!s.empty()) return s;
        std::cout << "  不能为空，请重新输入！" << std::endl;
    }
}

std::string inputKeepString(const std::string& tip, const std::string& old)
{
    std::cout << tip << "（当前：" << old << "，回车不修改）：";
    std::string s;
    if (!readLine(s)) return old;
    if (s.empty()) return old;
    return s;
}

int inputKeepInt(const std::string& tip, int old)
{
    while (true)
    {
        std::cout << tip << "（当前：" << old << "，回车不修改）：";
        std::string s;
        if (!readLine(s)) return old;
        if (s.empty()) return old;
        int v;
        if (parseInt(s, v)) return v;
        std::cout << "  输入有误，请重新输入！" << std::endl;
    }
}


void personHeader()
{
    std::cout << "编号 | 姓名 | 院系 | 类型 | 借阅情况 | 专业/职称" << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
}

void bookHeader()
{
    std::cout << "编号 | 类型 | 书名 | 作者 | 出版社 | 数量 | 附加信息" << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
}

void recordHeader()
{
    std::cout << "借阅人 | 图书 | 借出日期 | 应还日期 | 状态" << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
}


void addPerson(Library& lib)
{
    std::cout << "  1. 本科生   2. 研究生   3. 教师" << std::endl;
    int type = inputInt("请选择类型：");
    if (type < 0) return;
    if (type < 1 || type > 3)
    {
        std::cout << "  没有这个类型！" << std::endl;
        return;
    }

    std::string id = inputString("学号/工号：");
    if (id == "") return;
    if (lib.findPerson(id) != NULL)
    {
        std::cout << "  这个编号已经存在了！" << std::endl;
        return;
    }

    std::string name = inputString("姓名：");
    std::string dept = inputString("院系：");

    int defMax = 5;
    if (type == 2) defMax = 8;
    if (type == 3) defMax = 15;
    int maxNum = inputIntDefault("最大借阅数量（直接回车默认为 " + std::to_string(defMax) + "）：", defMax);

    std::string extra;
    if (type == 3) extra = inputString("职称：");
    else extra = inputString("专业：");

    std::unique_ptr<Person> p;
    if (type == 1) p = std::make_unique<Undergraduate>(id, name, dept, maxNum, extra);
    else if (type == 2) p = std::make_unique<Graduate>(id, name, dept, maxNum, extra);
    else p = std::make_unique<Teacher>(id, name, dept, maxNum, extra);

    lib.addPerson(std::move(p));
    std::cout << "  添加借阅人成功！" << std::endl;
}

void editPerson(Library& lib)
{
    std::string id = inputString("请输入要修改的借阅人编号：");
    if (id == "") return;

    Person* p = lib.findPerson(id);
    if (p == NULL)
    {
        std::cout << "  没有找到这个借阅人！" << std::endl;
        return;
    }

    std::cout << "  当前信息：" << std::endl;
    p->show();
    std::cout << "  （括号里是原来的值，直接回车表示不修改）" << std::endl;

    p->setName(inputKeepString("姓名", p->getName()));
    p->setDept(inputKeepString("院系", p->getDept()));
    p->setMaxNum(inputKeepInt("最大借阅数量", p->getMaxNum()));
    p->setExtra(inputKeepString(p->getExtraName(), p->getExtra()));

    std::cout << "  修改成功！" << std::endl;
}

void deletePerson(Library& lib)
{
    std::string id = inputString("请输入要删除的借阅人编号：");
    if (id == "") return;

    Person* p = lib.findPerson(id);
    if (p == NULL)
    {
        std::cout << "  没有找到这个借阅人！" << std::endl;
        return;
    }

    std::cout << "  要删除的是：";
    p->show();

    std::string ok = inputString("确定删除吗？（输入 y 删除，其他键取消）：");
    if (ok != "y" && ok != "Y")
    {
        std::cout << "  已经取消。" << std::endl;
        return;
    }

    std::string msg;
    lib.removePerson(id, msg);
    std::cout << "  " << msg << std::endl;
}

void listPersons(Library& lib)
{
    std::vector<Person*> all = lib.allPersons();
    if (all.empty())
    {
        std::cout << "  还没有借阅人信息。" << std::endl;
        return;
    }
    personHeader();
    for (std::size_t i = 0; i < all.size(); i++) all[i]->show();
    std::cout << "  共 " << all.size() << " 个借阅人。" << std::endl;
}

void searchPersonMenu(Library& lib)
{
    std::string key = inputString("请输入学号、姓名或院系中的关键字：");
    if (key == "") return;

    std::vector<Person*> result = lib.searchPersons(key);
    if (result.empty())
    {
        std::cout << "  没有找到符合条件的借阅人。" << std::endl;
        return;
    }
    personHeader();
    for (std::size_t i = 0; i < result.size(); i++) result[i]->show();
    std::cout << "  共找到 " << result.size() << " 条记录。" << std::endl;
}

void personMenu(Library& lib)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "------ 借阅人管理 ------" << std::endl;
        std::cout << "  1. 添加借阅人" << std::endl;
        std::cout << "  2. 修改借阅人" << std::endl;
        std::cout << "  3. 删除借阅人" << std::endl;
        std::cout << "  4. 显示全部借阅人" << std::endl;
        std::cout << "  5. 查询借阅人" << std::endl;
        std::cout << "  0. 返回上一级" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1: addPerson(lib); break;
        case 2: editPerson(lib); break;
        case 3: deletePerson(lib); break;
        case 4: listPersons(lib); break;
        case 5: searchPersonMenu(lib); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}


void addBook(Library& lib)
{
    std::cout << "  1. 图书   2. 期刊   3. 电子资源" << std::endl;
    int type = inputInt("请选择类型：");
    if (type < 0) return;
    if (type < 1 || type > 3)
    {
        std::cout << "  没有这个类型！" << std::endl;
        return;
    }

    std::string id = inputString("图书编号：");
    if (id == "") return;
    if (lib.findBook(id) != NULL)
    {
        std::cout << "  这个编号已经存在了！" << std::endl;
        return;
    }

    std::string name = inputString("书名：");
    std::string author = inputString("作者：");
    std::string publisher = inputString("出版社：");
    int total = inputIntDefault("数量（直接回车默认为 1）：", 1);
    if (total <= 0) total = 1;

    std::string extra;
    if (type == 2) extra = inputString("期号：");
    if (type == 3) extra = inputString("访问地址：");

    std::unique_ptr<Book> b;
    if (type == 1) b = std::make_unique<PaperBook>(id, name, author, publisher, total);
    else if (type == 2) b = std::make_unique<Journal>(id, name, author, publisher, total, extra);
    else b = std::make_unique<EBook>(id, name, author, publisher, total, extra);

    lib.addBook(std::move(b));
    std::cout << "  添加图书成功！" << std::endl;
}

void editBook(Library& lib)
{
    std::string id = inputString("请输入要修改的图书编号：");
    if (id == "") return;

    Book* b = lib.findBook(id);
    if (b == NULL)
    {
        std::cout << "  没有找到这本书！" << std::endl;
        return;
    }

    std::cout << "  当前信息：" << std::endl;
    b->show();
    std::cout << "  （括号里是原来的值，直接回车表示不修改）" << std::endl;

    b->setName(inputKeepString("书名", b->getName()));
    b->setAuthor(inputKeepString("作者", b->getAuthor()));
    b->setPublisher(inputKeepString("出版社", b->getPublisher()));

    int newTotal = inputKeepInt("数量", b->getTotal());
    int borrowed = b->getTotal() - b->getAvail();
    if (newTotal < borrowed)
    {
        std::cout << "  现在还有 " << borrowed << " 本没有还回来，数量不能小于这个数！" << std::endl;
    }
    else
    {
        b->setTotal(newTotal);
    }

    if (b->getExtra() != "" || b->getExtraName() != "")
        b->setExtra(inputKeepString(b->getExtraName(), b->getExtra()));

    std::cout << "  修改成功！" << std::endl;
}

void deleteBook(Library& lib)
{
    std::string id = inputString("请输入要删除的图书编号：");
    if (id == "") return;

    Book* b = lib.findBook(id);
    if (b == NULL)
    {
        std::cout << "  没有找到这本书！" << std::endl;
        return;
    }

    std::cout << "  要删除的是：";
    b->show();

    std::string ok = inputString("确定删除吗？（输入 y 删除，其他键取消）：");
    if (ok != "y" && ok != "Y")
    {
        std::cout << "  已经取消。" << std::endl;
        return;
    }

    std::string msg;
    lib.removeBook(id, msg);
    std::cout << "  " << msg << std::endl;
}

void listBooks(Library& lib)
{
    std::vector<Book*> all = lib.allBooks();
    if (all.empty())
    {
        std::cout << "  还没有图书信息。" << std::endl;
        return;
    }
    bookHeader();
    for (std::size_t i = 0; i < all.size(); i++) all[i]->show();
    std::cout << "  共 " << all.size() << " 种资源。" << std::endl;
}

void searchBookMenu(Library& lib)
{
    std::string key = inputString("请输入图书编号、书名、作者或出版社中的关键字：");
    if (key == "") return;

    std::vector<Book*> result = lib.searchBooks(key);
    if (result.empty())
    {
        std::cout << "  没有找到符合条件的图书。" << std::endl;
        return;
    }
    bookHeader();
    for (std::size_t i = 0; i < result.size(); i++) result[i]->show();
    std::cout << "  共找到 " << result.size() << " 条记录。" << std::endl;
}

void bookMenu(Library& lib)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "------ 图书资源管理 ------" << std::endl;
        std::cout << "  1. 添加图书/资源" << std::endl;
        std::cout << "  2. 修改图书/资源" << std::endl;
        std::cout << "  3. 删除图书/资源" << std::endl;
        std::cout << "  4. 显示全部图书/资源" << std::endl;
        std::cout << "  5. 查询图书/资源" << std::endl;
        std::cout << "  0. 返回上一级" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1: addBook(lib); break;
        case 2: editBook(lib); break;
        case 3: deleteBook(lib); break;
        case 4: listBooks(lib); break;
        case 5: searchBookMenu(lib); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}

void showRecords(Library& lib, const std::vector<BorrowRecord>& list)
{
    if (list.empty())
    {
        std::cout << "  没有借阅记录。" << std::endl;
        return;
    }
    recordHeader();
    for (std::size_t i = 0; i < list.size(); i++)
    {
        const BorrowRecord& r = list[i];
        Person* p = lib.findPerson(r.personId);
        Book* b = lib.findBook(r.bookId);

        std::string pname = (p == NULL ? "(已删除)" : p->getName());
        std::string bname = (b == NULL ? "(已删除)" : b->getName());

        std::cout << r.personId << " " << pname << " | "
             << r.bookId << " " << bname << " | "
             << "借出 " << r.borrowDate << " | "
             << "应还 " << r.dueDate << " | ";

        if (r.returned)
        {
            std::cout << "已归还（" << r.returnDate << "）";
        }
        else
        {
            int late = Library::daysBetween(r.dueDate, Library::today());
            if (late > 0) std::cout << "未归还，超期 " << late << " 天";
            else std::cout << "未归还";
        }
        std::cout << std::endl;
    }
}

void doBorrow(Library& lib, const std::string& personId = "")
{
    std::string pid = personId;
    if (pid == "")
    {
        pid = inputString("借阅人编号：");
        if (pid == "") return;
    }
    std::string bookId = inputString("图书编号：");
    if (bookId == "") return;

    std::cout << "  " << lib.borrowBook(pid, bookId) << std::endl;
}

void doReturn(Library& lib, const std::string& personId = "")
{
    std::string pid = personId;
    if (pid == "")
    {
        pid = inputString("借阅人编号：");
        if (pid == "") return;
    }
    std::string bookId = inputString("图书编号：");
    if (bookId == "") return;

    std::cout << "  " << lib.returnBook(pid, bookId) << std::endl;
}

void showPersonRecords(Library& lib, const std::string& personId = "")
{
    std::string id = personId;
    if (id == "")
    {
        id = inputString("请输入借阅人编号：");
        if (id == "") return;
    }

    Person* p = lib.findPerson(id);
    if (p == NULL)
    {
        std::cout << "  没有找到这个借阅人！" << std::endl;
        return;
    }

    std::cout << "  " << p->getName() << "（" << p->getTypeName() << "）的借阅记录："
         << "在借 " << p->getBorrowedNum() << " 本，最多可以借 " << p->getMaxNum() << " 本" << std::endl;
    showRecords(lib, lib.recordsOf(id));
}

void borrowMenu(Library& lib)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "------ 借阅与归还 ------" << std::endl;
        std::cout << "  1. 借书" << std::endl;
        std::cout << "  2. 还书" << std::endl;
        std::cout << "  3. 查看某个借阅人的记录" << std::endl;
        std::cout << "  4. 查看全部借阅记录" << std::endl;
        std::cout << "  0. 返回上一级" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1: doBorrow(lib); break;
        case 2: doReturn(lib); break;
        case 3: showPersonRecords(lib); break;
        case 4: showRecords(lib, lib.allRecords()); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}


void showOverdue(Library& lib)
{
    std::vector<BorrowRecord> list = lib.allRecords();
    bool found = false;

    recordHeader();
    for (std::size_t i = 0; i < list.size(); i++)
    {
        if (list[i].returned) continue;
        int late = Library::daysBetween(list[i].dueDate, Library::today());
        if (late <= 0) continue;

        found = true;
        Person* p = lib.findPerson(list[i].personId);
        Book* b = lib.findBook(list[i].bookId);
        std::cout << list[i].personId << " "
             << (p == NULL ? "(已删除)" : p->getName()) << " | "
             << list[i].bookId << " "
             << (b == NULL ? "(已删除)" : b->getName()) << " | "
             << "应还 " << list[i].dueDate << " | 超期 " << late << " 天" << std::endl;
    }

    if (!found)
    {
        std::cout << "  现在没有超期的记录。" << std::endl;
    }
}

void showStat(Library& lib)
{
    int undergraduate = 0, graduate = 0, teacher = 0;
    std::vector<Person*> ps = lib.allPersons();
    for (std::size_t i = 0; i < ps.size(); i++)
    {
        if (ps[i]->getType() == 1) undergraduate++;
        else if (ps[i]->getType() == 2) graduate++;
        else teacher++;
    }

    int kinds = 0;
    int totalBooks = 0;
    int availBooks = 0;
    std::vector<Book*> bs = lib.allBooks();
    for (std::size_t i = 0; i < bs.size(); i++)
    {
        kinds++;
        totalBooks += bs[i]->getTotal();
        availBooks += bs[i]->getAvail();
    }

    int recordCount = 0;
    int active = 0;
    int overdue = 0;
    const std::vector<BorrowRecord>& rs = lib.allRecords();
    for (std::size_t i = 0; i < rs.size(); i++)
    {
        recordCount++;
        if (!rs[i].returned)
        {
            active++;
            if (Library::daysBetween(rs[i].dueDate, Library::today()) > 0) overdue++;
        }
    }

    std::cout << "  ---------- 统计信息 ----------" << std::endl;
    std::cout << "  本科生人数：" << undergraduate << std::endl;
    std::cout << "  研究生人数：" << graduate << std::endl;
    std::cout << "  教师人数：  " << teacher << std::endl;
    std::cout << "  借阅人合计：" << ps.size() << std::endl;
    std::cout << "  资源种类：  " << kinds << std::endl;
    std::cout << "  资源总册数：" << totalBooks << std::endl;
    std::cout << "  可借册数：  " << availBooks << std::endl;
    std::cout << "  借阅记录数：" << recordCount << std::endl;
    std::cout << "  未归还：    " << active << std::endl;
    std::cout << "  已超期：    " << overdue << std::endl;
}

void queryMenu(Library& lib)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "------ 查询与统计 ------" << std::endl;
        std::cout << "  1. 按关键字查询图书" << std::endl;
        std::cout << "  2. 按关键字查询借阅人" << std::endl;
        std::cout << "  3. 查看超期未还的记录" << std::endl;
        std::cout << "  4. 统计信息" << std::endl;
        std::cout << "  0. 返回上一级" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1: searchBookMenu(lib); break;
        case 2: searchPersonMenu(lib); break;
        case 3: showOverdue(lib); break;
        case 4: showStat(lib); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}

bool adminLogin(Library& lib)
{
    for (int i = 0; i < 3; i++)
    {
        std::string user = inputString("管理员账号：");
        if (user == "") return false;
        std::string pass = inputString("密码：");
        if (pass == "") return false;

        if (lib.checkAdmin(user, pass))
        {
            std::cout << "  登录成功！" << std::endl;
            return true;
        }
        std::cout << "  账号或密码不对！";
        if (i < 2) std::cout << "还能再试 " << (2 - i) << " 次";
        std::cout << std::endl;
    }
    std::cout << "  登录失败，回到登录界面。" << std::endl;
    return false;
}

Person* personLogin(Library& lib)
{
    for (int i = 0; i < 3; i++)
    {
        std::string id = inputString("学号/工号：");
        if (id == "") return NULL;
        std::string pass = inputString("密码：");
        if (pass == "") return NULL;

        if (lib.checkPerson(id, pass))
        {
            Person* p = lib.findPerson(id);
            std::cout << "  " << p->getName() << " 你好，登录成功！" << std::endl;
            return p;
        }
        std::cout << "  编号或密码不对！";
        if (i < 2) std::cout << "还能再试 " << (2 - i) << " 次";
        std::cout << std::endl;
    }
    std::cout << "  登录失败，回到登录界面。" << std::endl;
    return NULL;
}

void changeAdminPassword(Library& lib)
{
    std::string oldPass = inputString("原密码：");
    if (oldPass == "") return;
    if (oldPass != lib.getAdminPassword())
    {
        std::cout << "  原密码不对！" << std::endl;
        return;
    }

    std::string newPass = inputString("新密码（至少 4 位）：");
    if (newPass.size() < 4)
    {
        std::cout << "  密码太短了！" << std::endl;
        return;
    }
    std::string again = inputString("再输一次：");
    if (again != newPass)
    {
        std::cout << "  两次输入的不一样！" << std::endl;
        return;
    }

    lib.setAdminPassword(newPass);
    std::cout << "  密码修改成功！" << std::endl;
}

void changePersonPassword(Person* p)
{
    std::string oldPass = inputString("原密码：");
    if (oldPass == "") return;
    if (oldPass != p->getPassword())
    {
        std::cout << "  原密码不对！" << std::endl;
        return;
    }

    std::string newPass = inputString("新密码（至少 4 位）：");
    if (newPass.size() < 4)
    {
        std::cout << "  密码太短了！" << std::endl;
        return;
    }
    std::string again = inputString("再输一次：");
    if (again != newPass)
    {
        std::cout << "  两次输入的不一样！" << std::endl;
        return;
    }

    p->setPassword(newPass);
    std::cout << "  密码修改成功！" << std::endl;
}

void adminMenu(Library& lib)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "========== 管理员菜单 ==========" << std::endl;
        std::cout << "  1. 借阅人管理" << std::endl;
        std::cout << "  2. 图书资源管理" << std::endl;
        std::cout << "  3. 借阅与归还" << std::endl;
        std::cout << "  4. 查询与统计" << std::endl;
        std::cout << "  5. 修改密码" << std::endl;
        std::cout << "  0. 注销（回到登录界面）" << std::endl;
        std::cout << "================================" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1: personMenu(lib); break;
        case 2: bookMenu(lib); break;
        case 3: borrowMenu(lib); break;
        case 4: queryMenu(lib); break;
        case 5: changeAdminPassword(lib); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}

void readerMenu(Library& lib, Person* p)
{
    while (true)
    {
        std::cout << std::endl;
        std::cout << "========== 借阅人菜单 ==========" << std::endl;
        std::cout << "  1. 查看我的信息" << std::endl;
        std::cout << "  2. 借书" << std::endl;
        std::cout << "  3. 还书" << std::endl;
        std::cout << "  4. 查看我的借阅记录" << std::endl;
        std::cout << "  5. 查询图书" << std::endl;
        std::cout << "  6. 修改密码" << std::endl;
        std::cout << "  0. 注销（回到登录界面）" << std::endl;
        std::cout << "================================" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) return;

        switch (c)
        {
        case 1:
            personHeader();
            p->show();
            break;
        case 2: doBorrow(lib, p->getId()); break;
        case 3: doReturn(lib, p->getId()); break;
        case 4: showPersonRecords(lib, p->getId()); break;
        case 5: searchBookMenu(lib); break;
        case 6: changePersonPassword(p); break;
        default: std::cout << "  没有这个选项！" << std::endl;
        }
    }
}


void runSystem(Library& lib)
{
    std::cout << "欢迎使用图书管理系统！" << std::endl;

    while (true)
    {
        std::cout << std::endl;
        std::cout << "========== 图书管理系统 ==========" << std::endl;
        std::cout << "  1. 管理员登录" << std::endl;
        std::cout << "  2. 借阅人登录" << std::endl;
        std::cout << "  0. 保存并退出" << std::endl;
        std::cout << "==================================" << std::endl;

        int c = inputInt("请选择：");
        if (c <= 0) break;

        if (c == 1)
        {
            if (adminLogin(lib)) adminMenu(lib);
        }
        else if (c == 2)
        {
            Person* p = personLogin(lib);
            if (p != NULL) readerMenu(lib, p);
        }
        else
        {
            std::cout << "  没有这个选项！" << std::endl;
        }

        lib.save();
    }
}

