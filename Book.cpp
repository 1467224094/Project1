#include "Book.h"
#include <iostream>



Book::Book(std::string id, std::string name, std::string author,
           std::string publisher, int total)
    : id(id), name(name), author(author), publisher(publisher)
{
    if (total < 0) total = 0;
    this->total = total;
    this->avail = total;
}

Book::~Book()
{
}

std::string Book::getId() const
{
    return id;
}

std::string Book::getName() const
{
    return name;
}

std::string Book::getAuthor() const
{
    return author;
}

std::string Book::getPublisher() const
{
    return publisher;
}

int Book::getTotal() const
{
    return total;
}

int Book::getAvail() const
{
    return avail;
}

void Book::setName(std::string v)
{
    name = v;
}

void Book::setAuthor(std::string v)
{
    author = v;
}

void Book::setPublisher(std::string v)
{
    publisher = v;
}


void Book::setTotal(int n)
{
    if (n < 0) n = 0;
    int borrowed = total - avail;
    if (borrowed < 0) borrowed = 0;
    total = n;
    avail = total - borrowed;
    if (avail < 0) avail = 0;
}

void Book::setAvail(int n)
{
    if (n < 0) n = 0;
    if (n > total) n = total;
    avail = n;
}

int Book::getNeedLevel() const
{
    return 1;
}

int Book::getLoanDays() const
{
    return 30;
}

std::string Book::getExtraName() const
{
    return "";
}

std::string Book::getExtra() const
{
    return "";
}

void Book::setExtra(std::string)
{
}

void Book::show() const
{
    std::cout << id << " | " << getTypeName() << " | " << name
         << " | " << author << " | " << publisher
         << " | 总数 " << total << " 本，可借 " << avail << " 本";
    if (getExtra() != "")
    {
        std::cout << " | " << getExtraName() << ":" << getExtra();
    }
    std::cout << std::endl;
}

bool Book::borrowOne()
{
    if (avail <= 0) return false;
    avail = avail - 1;
    return true;
}

bool Book::returnOne()
{
    if (avail >= total) return false;
    avail = avail + 1;
    return true;
}


PaperBook::PaperBook(std::string id, std::string name, std::string author,
                     std::string publisher, int total)
    : Book(id, name, author, publisher, total)
{
}

int PaperBook::getType() const
{
    return 1;
}

std::string PaperBook::getTypeName() const
{
    return "图书";
}


Journal::Journal(std::string id, std::string name, std::string author,
                 std::string publisher, int total, std::string issue)
    : Book(id, name, author, publisher, total), issue(issue)
{
}

int Journal::getType() const
{
    return 2;
}

std::string Journal::getTypeName() const
{
    return "期刊";
}

int Journal::getNeedLevel() const
{
    return 2;
}

int Journal::getLoanDays() const
{
    return 15;
}

std::string Journal::getExtraName() const
{
    return "期号";
}

std::string Journal::getExtra() const
{
    return issue;
}

void Journal::setExtra(std::string v)
{
    issue = v;
}

std::string Journal::getIssue() const
{
    return issue;
}

void Journal::setIssue(std::string v)
{
    issue = v;
}


EBook::EBook(std::string id, std::string name, std::string author,
             std::string publisher, int total, std::string url)
    : Book(id, name, author, publisher, total), url(url)
{
}

int EBook::getType() const
{
    return 3;
}

std::string EBook::getTypeName() const
{
    return "电子资源";
}

int EBook::getNeedLevel() const
{
    return 1;
}

int EBook::getLoanDays() const
{
    return 7;
}

std::string EBook::getExtraName() const
{
    return "访问地址";
}

std::string EBook::getExtra() const
{
    return url;
}

void EBook::setExtra(std::string v)
{
    url = v;
}

std::string EBook::getUrl() const
{
    return url;
}

void EBook::setUrl(std::string v)
{
    url = v;
}
