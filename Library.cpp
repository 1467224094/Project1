#include "Library.h"

#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>


Library::Library()
{
    admin.user = "admin";
    admin.pass = "123456";
}

Library::~Library() = default;

void Library::addPerson(std::unique_ptr<Person> p)
{
    persons.push_back(std::move(p));
}

void Library::addBook(std::unique_ptr<Book> b)
{
    books.push_back(std::move(b));
}

std::vector<Person*> Library::allPersons() const
{
    std::vector<Person*> result;
    result.reserve(persons.size());
    for (std::size_t i = 0; i < persons.size(); i++)
        result.push_back(persons[i].get());
    return result;
}

std::vector<Book*> Library::allBooks() const
{
    std::vector<Book*> result;
    result.reserve(books.size());
    for (std::size_t i = 0; i < books.size(); i++)
        result.push_back(books[i].get());
    return result;
}

const std::vector<BorrowRecord>& Library::allRecords() const
{
    return records;
}

std::string Library::getAdminUser() const
{
    return admin.user;
}

std::string Library::getAdminPassword() const
{
    return admin.pass;
}

void Library::setAdminPassword(const std::string& p)
{
    admin.pass = p;
}


Person* Library::findPerson(const std::string& id)
{
    for (std::size_t i = 0; i < persons.size(); i++)
        if (persons[i]->getId() == id) return persons[i].get();
    return NULL;
}

Book* Library::findBook(const std::string& id)
{
    for (std::size_t i = 0; i < books.size(); i++)
        if (books[i]->getId() == id) return books[i].get();
    return NULL;
}


bool Library::checkAdmin(const std::string& user, const std::string& pass)
{
    return admin.user == user && admin.pass == pass;
}

bool Library::checkPerson(const std::string& id, const std::string& pass)
{
    Person* p = findPerson(id);
    if (p == NULL) return false;
    return p->getPassword() == pass;
}

std::string Library::today()
{
    time_t t = time(NULL);
    tm* lt = localtime(&t);
    char buf[16];
    sprintf(buf, "%04d-%02d-%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
    return std::string(buf);
}

static time_t toTime(const std::string& date)
{
    int y = 1970, m = 1, d = 1;
    sscanf(date.c_str(), "%d-%d-%d", &y, &m, &d);

    tm t;
    memset(&t, 0, sizeof(t));
    t.tm_year = y - 1900;
    t.tm_mon = m - 1;
    t.tm_mday = d;
    t.tm_hour = 12;
    return mktime(&t);
}

std::string Library::addDays(const std::string& date, int days)
{
    time_t t = toTime(date) + (time_t)days * 24 * 60 * 60;
    tm* lt = localtime(&t);
    char buf[16];
    sprintf(buf, "%04d-%02d-%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
    return std::string(buf);
}

int Library::daysBetween(const std::string& a, const std::string& b)
{
    double sec = difftime(toTime(b), toTime(a));
    return (int)(sec / (24 * 60 * 60) + (sec >= 0 ? 0.5 : -0.5));
}


bool Library::removePerson(const std::string& id, std::string& msg)
{
    if (activeCount(id) > 0)
    {
        msg = "该借阅人还有书没有归还，不能删除";
        return false;
    }
    for (std::size_t i = 0; i < persons.size(); i++)
    {
        if (persons[i]->getId() == id)
        {
            persons.erase(persons.begin() + i);
            msg = "删除成功";
            return true;
        }
    }
    msg = "没有找到这个借阅人";
    return false;
}

std::vector<Person*> Library::searchPersons(const std::string& key) const
{
    std::vector<Person*> result;
    for (std::size_t i = 0; i < persons.size(); i++)
    {
        if (persons[i]->getId().find(key) != std::string::npos ||
            persons[i]->getName().find(key) != std::string::npos ||
            persons[i]->getDept().find(key) != std::string::npos)
        {
            result.push_back(persons[i].get());
        }
    }
    return result;
}


bool Library::removeBook(const std::string& id, std::string& msg)
{
    for (std::size_t i = 0; i < records.size(); i++)
    {
        if (records[i].bookId == id && !records[i].returned)
        {
            msg = "这本书还有借阅记录没归还，不能删除";
            return false;
        }
    }
    for (std::size_t i = 0; i < books.size(); i++)
    {
        if (books[i]->getId() == id)
        {
            books.erase(books.begin() + i);
            msg = "删除成功";
            return true;
        }
    }
    msg = "没有找到这本书";
    return false;
}

std::vector<Book*> Library::searchBooks(const std::string& key) const
{
    std::vector<Book*> result;
    for (std::size_t i = 0; i < books.size(); i++)
    {
        if (books[i]->getId().find(key) != std::string::npos ||
            books[i]->getName().find(key) != std::string::npos ||
            books[i]->getAuthor().find(key) != std::string::npos ||
            books[i]->getPublisher().find(key) != std::string::npos)
        {
            result.push_back(books[i].get());
        }
    }
    return result;
}


std::string Library::borrowBook(const std::string& personId, const std::string& bookId)
{
    Person* p = findPerson(personId);
    if (p == NULL) return "借阅失败：没有找到编号为 " + personId + " 的借阅人";

    Book* b = findBook(bookId);
    if (b == NULL) return "借阅失败：没有找到编号为 " + bookId + " 的图书";

    if (b->getAvail() <= 0) return "借阅失败：《" + b->getName() + "》已经全部借出去了";

    if (p->isFull())
    {
        std::ostringstream os;
        os << "借阅失败：已经借了 " << p->getBorrowedNum()
           << " 本，达到最大借阅数量 " << p->getMaxNum() << " 本";
        return os.str();
    }

    if (!p->canBorrow(b))
    {
        return "借阅失败：" + p->getTypeName() + "不能借阅" + b->getTypeName() +
               "（该资源需要权限等级 " + std::to_string(b->getNeedLevel()) + "）";
    }

    for (std::size_t i = 0; i < records.size(); i++)
    {
        if (!records[i].returned && records[i].personId == personId && records[i].bookId == bookId)
            return "借阅失败：这本书已经在手上，还没有归还";
    }

    b->borrowOne();
    p->setBorrowedNum(p->getBorrowedNum() + 1);

    BorrowRecord r;
    r.personId = personId;
    r.bookId = bookId;
    r.borrowDate = today();
    int days = p->getBorrowDays();
    if (b->getLoanDays() < days) days = b->getLoanDays();
    r.dueDate = addDays(r.borrowDate, days);
    r.returnDate = "";
    r.returned = false;
    records.push_back(r);

    return "借阅成功：应还日期 " + r.dueDate + "（可借 " + std::to_string(days) + " 天）";
}



std::string Library::returnBook(const std::string& personId, const std::string& bookId)
{
    Person* p = findPerson(personId);
    if (p == NULL) return "归还失败：没有找到编号为 " + personId + " 的借阅人";

    Book* b = findBook(bookId);
    if (b == NULL) return "归还失败：没有找到编号为 " + bookId + " 的图书";

    for (std::size_t i = 0; i < records.size(); i++)
    {
        if (!records[i].returned && records[i].personId == personId && records[i].bookId == bookId)
        {
            records[i].returned = true;
            records[i].returnDate = today();
            b->returnOne();
            if (p->getBorrowedNum() > 0) p->setBorrowedNum(p->getBorrowedNum() - 1);

            std::string msg = "归还成功：应还日期 " + records[i].dueDate +
                         "，实际归还 " + records[i].returnDate;
            int late = daysBetween(records[i].dueDate, records[i].returnDate);
            if (late > 0) msg += "，已经超期 " + std::to_string(late) + " 天";
            return msg;
        }
    }
    return "归还失败：没有找到这本书的借阅记录";
}


int Library::activeCount(const std::string& personId) const
{
    int count = 0;
    for (std::size_t i = 0; i < records.size(); i++)
        if (!records[i].returned && records[i].personId == personId) count++;
    return count;
}

std::vector<BorrowRecord> Library::recordsOf(const std::string& personId) const
{
    std::vector<BorrowRecord> result;
    for (std::size_t i = 0; i < records.size(); i++)
        if (records[i].personId == personId) result.push_back(records[i]);
    return result;
}


void Library::save() const
{
    std::ofstream fp("persons.txt");
    for (std::size_t i = 0; i < persons.size(); i++)
    {
        Person* p = persons[i].get();
        fp << p->getType() << '\t' << p->getId() << '\t' << p->getName() << '\t'
           << p->getDept() << '\t' << p->getMaxNum() << '\t' << p->getBorrowedNum()
           << '\t' << p->getExtra() << '\t' << p->getPassword() << '\n';
    }
    fp.close();

    fp.open("books.txt");
    for (std::size_t i = 0; i < books.size(); i++)
    {
        Book* b = books[i].get();
        fp << b->getType() << '\t' << b->getId() << '\t' << b->getName() << '\t'
           << b->getAuthor() << '\t' << b->getPublisher() << '\t' << b->getTotal()
           << '\t' << b->getAvail() << '\t' << b->getExtra() << '\n';
    }
    fp.close();

    fp.open("records.txt");
    for (std::size_t i = 0; i < records.size(); i++)
    {
        fp << records[i].personId << '\t' << records[i].bookId << '\t'
           << records[i].borrowDate << '\t' << records[i].dueDate << '\t'
           << records[i].returnDate << '\t' << (records[i].returned ? 1 : 0) << '\n';
    }
    fp.close();

    fp.open("admin.txt");
    fp << admin.user << '\t' << admin.pass << '\n';
    fp.close();
}


static std::vector<std::string> splitLine(const std::string& line)
{
    std::vector<std::string> fields;
    std::string cur;
    for (std::size_t i = 0; i < line.size(); i++)
    {
        if (line[i] == '\t')
        {
            fields.push_back(cur);
            cur = "";
        }
        else cur += line[i];
    }
    fields.push_back(cur);
    return fields;
}

void Library::load()
{
    std::ifstream af("admin.txt");
    std::string adminLine;
    if (std::getline(af, adminLine))
    {
        if (adminLine.size() > 0 && adminLine[adminLine.size() - 1] == '\r')
            adminLine.erase(adminLine.size() - 1);
        std::vector<std::string> f = splitLine(adminLine);
        if (f.size() >= 2 && f[0] != "")
        {
            admin.user = f[0];
            admin.pass = f[1];
        }
    }
    af.close();

    std::ifstream fp("persons.txt");
    std::string line;
    while (std::getline(fp, line))
    {
        if (line.size() > 0 && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line == "") continue;

        std::vector<std::string> f = splitLine(line);
        if (f.size() < 7) continue;

        int type = atoi(f[0].c_str());
        int maxNum = atoi(f[4].c_str());
        int borrowed = atoi(f[5].c_str());
        std::string pw = (f.size() >= 8 ? f[7] : "123456");

        Person* p = NULL;
        std::unique_ptr<Person> holder;
        if (type == 1) holder = std::make_unique<Undergraduate>(f[1], f[2], f[3], maxNum, f[6]);
        else if (type == 2) holder = std::make_unique<Graduate>(f[1], f[2], f[3], maxNum, f[6]);
        else if (type == 3) holder = std::make_unique<Teacher>(f[1], f[2], f[3], maxNum, f[6]);

        if (holder)
        {
            p = holder.get();
            p->setBorrowedNum(borrowed);
            p->setPassword(pw);
            persons.push_back(std::move(holder));
        }
    }
    fp.close();

    fp.open("books.txt");
    while (std::getline(fp, line))
    {
        if (line.size() > 0 && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line == "") continue;

        std::vector<std::string> f = splitLine(line);
        if (f.size() < 8) continue;

        int type = atoi(f[0].c_str());
        int total = atoi(f[5].c_str());
        int avail = atoi(f[6].c_str());

        Book* b = NULL;
        std::unique_ptr<Book> holder;
        if (type == 1) holder = std::make_unique<PaperBook>(f[1], f[2], f[3], f[4], total);
        else if (type == 2) holder = std::make_unique<Journal>(f[1], f[2], f[3], f[4], total, f[7]);
        else if (type == 3) holder = std::make_unique<EBook>(f[1], f[2], f[3], f[4], total, f[7]);

        if (holder)
        {
            b = holder.get();
            b->setAvail(avail);
            books.push_back(std::move(holder));
        }
    }
    fp.close();

    fp.open("records.txt");
    while (std::getline(fp, line))
    {
        if (line.size() > 0 && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line == "") continue;

        std::vector<std::string> f = splitLine(line);
        if (f.size() < 6) continue;

        BorrowRecord r;
        r.personId = f[0];
        r.bookId = f[1];
        r.borrowDate = f[2];
        r.dueDate = f[3];
        r.returnDate = f[4];
        r.returned = (f[5] == "1");
        records.push_back(r);
    }
    fp.close();
}



