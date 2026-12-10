#include "Person.h"
#include "Book.h"
#include <iostream>



Person::Person(std::string id, std::string name, std::string dept, int maxNum)
    : id(id), name(name), dept(dept), borrowedNum(0)
{
    if (maxNum < 0) maxNum = 0;
    this->maxNum = maxNum;
    password = "123456";
}

Person::~Person()
{
}

std::string Person::getId() const
{
    return id;
}

std::string Person::getName() const
{
    return name;
}

std::string Person::getDept() const
{
    return dept;
}

int Person::getMaxNum() const
{
    return maxNum;
}

int Person::getBorrowedNum() const
{
    return borrowedNum;
}

std::string Person::getPassword() const
{
    return password;
}

void Person::setName(std::string v)
{
    name = v;
}

void Person::setDept(std::string v)
{
    dept = v;
}

void Person::setMaxNum(int n)
{
    if (n >= 0) maxNum = n;
}

void Person::setBorrowedNum(int n)
{
    if (n >= 0) borrowedNum = n;
}

void Person::setPassword(std::string v)
{
    password = v;
}

void Person::show() const
{
    std::cout << id << " | " << name << " | " << dept << " | " << getTypeName()
         << " | 已借 " << borrowedNum << "/" << maxNum
         << " | " << getExtraName() << ":" << getExtra()
         << std::endl;
}

bool Person::canBorrow(Book* b) const
{
    return getLevel() >= b->getNeedLevel();
}

bool Person::isFull() const
{
    return borrowedNum >= maxNum;
}


Student::Student(std::string id, std::string name, std::string dept,
                 int maxNum, std::string major)
    : Person(id, name, dept, maxNum), major(major)
{
}

std::string Student::getMajor() const
{
    return major;
}

void Student::setMajor(std::string v)
{
    major = v;
}

std::string Student::getExtraName() const
{
    return "专业";
}

std::string Student::getExtra() const
{
    return major;
}

void Student::setExtra(std::string v)
{
    major = v;
}


Undergraduate::Undergraduate(std::string id, std::string name, std::string dept,
                             int maxNum, std::string major)
    : Student(id, name, dept, maxNum, major)
{
}

int Undergraduate::getType() const
{
    return 1;
}

std::string Undergraduate::getTypeName() const
{
    return "本科生";
}

int Undergraduate::getLevel() const
{
    return 1;
}

int Undergraduate::getBorrowDays() const
{
    return 30;
}


Graduate::Graduate(std::string id, std::string name, std::string dept,
                   int maxNum, std::string major)
    : Student(id, name, dept, maxNum, major)
{
}

int Graduate::getType() const
{
    return 2;
}

std::string Graduate::getTypeName() const
{
    return "研究生";
}

int Graduate::getLevel() const
{
    return 2;
}

int Graduate::getBorrowDays() const
{
    return 45;
}


Teacher::Teacher(std::string id, std::string name, std::string dept,
                 int maxNum, std::string title)
    : Person(id, name, dept, maxNum), title(title)
{
}

std::string Teacher::getTitle() const
{
    return title;
}

void Teacher::setTitle(std::string v)
{
    title = v;
}

int Teacher::getType() const
{
    return 3;
}

std::string Teacher::getTypeName() const
{
    return "教师";
}

int Teacher::getLevel() const
{
    return 3;
}

int Teacher::getBorrowDays() const
{
    return 60;
}

std::string Teacher::getExtraName() const
{
    return "职称";
}

std::string Teacher::getExtra() const
{
    return title;
}

void Teacher::setExtra(std::string v)
{
    title = v;
}
