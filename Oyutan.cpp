#include <iostream>
#include <cstring>
#include "Oyutan.h"
using namespace std;

int Oyutan::count = 0;

Oyutan::Oyutan() {
    this->name = new char[1];
    this->name[0] = '\0';
    this->id = new char[1];
    this->id[0] = '\0';
    this->course = 1;
    this->gpa = 0;
    count++;
}

Oyutan::Oyutan(const char* name, const char* id, int course, float gpa) {
    this->name = nullptr;
    this->id = nullptr;
    this->course = 1;
    this->gpa = 0;
    this->setName(name);
    this->setId(id);
    this->setCourse(course);
    this->setGpa(gpa);
    count++;
}

Oyutan::Oyutan(const Oyutan& other) {
    this->name = new char[strlen(other.name) + 1];
    strcpy(this->name, other.name);
    this->id = new char[strlen(other.id) + 1];
    strcpy(this->id, other.id);
    this->course = other.course;
    this->gpa = other.gpa;
    count++;
}

Oyutan::~Oyutan() {
    delete[] this->name;
    delete[] this->id;
    count--;
}

void Oyutan::copy(const Oyutan& other) {
    if (this == &other) return;
    this->setName(other.name);
    this->setId(other.id);
    this->course = other.course;
    this->gpa = other.gpa;
}

Oyutan& Oyutan::operator=(const Oyutan& other) {
    this->copy(other);
    return *this;
}

bool Oyutan::greatThan(Oyutan& other) {
    return this->course > other.course;
}

bool Oyutan::lessThan(Oyutan& other) {
    return this->course < other.course;
}

bool Oyutan::isEqual(Oyutan& other) {
    return this->course == other.course;
}

bool Oyutan::before(Oyutan& other) {
    return strcmp(this->name, other.name) < 0;
}

bool Oyutan::after(Oyutan& other) {
    return strcmp(this->name, other.name) > 0;
}

const char* Oyutan::getName() {
    return this->name;
}

const char* Oyutan::getId() {
    return this->id;
}

int Oyutan::getCourse() {
    return this->course;
}

float Oyutan::getGpa() {
    return this->gpa;
}

int Oyutan::getCount() {
    return count;
}

void Oyutan::setName(const char* name) {
    if (name == nullptr) name = "";
    char* temp = new char[strlen(name) + 1];
    strcpy(temp, name);
    delete[] this->name;
    this->name = temp;
}

void Oyutan::setId(const char* id) {
    if (id == nullptr) id = "";
    char* temp = new char[strlen(id) + 1];
    strcpy(temp, id);
    delete[] this->id;
    this->id = temp;
}

void Oyutan::setCourse(int course) {
    if (course > 0) {
        this->course = course;
    } else {
        cout << "Kurs eyreg utga awah ystoi." << endl;
    }
}

void Oyutan::setGpa(float gpa) {
    if (gpa >= 0 && gpa <= 4) {
        this->gpa = gpa;
    } else {
        cout << "Golch 0-4 hoorond baih yostoi." << endl;
    }
}

void Oyutan::printCount() {
    cout << "Uussen oyutnii too: " << count << endl;
}
