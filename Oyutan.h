
#ifndef OYUTAN_H
#define OYUTAN_H

class Oyutan {
public:
    char* name;
    int course;

private:
    char* id;
    float gpa;
    static int count;

public:
    Oyutan();
    Oyutan(const char* name, const char* id, int course, float gpa);
    Oyutan(const Oyutan& other);
    ~Oyutan();

    void copy(const Oyutan& other);
    Oyutan& operator=(const Oyutan& other);

    bool greatThan(Oyutan& other);
    bool lessThan(Oyutan& other);
    bool isEqual(Oyutan& other);

    bool before(Oyutan& other);
    bool after(Oyutan& other);

    const char* getName();
    const char* getId();
    int getCourse();
    float getGpa();
    static int getCount();

    void setName(const char* name);
    void setId(const char* id);
    void setCourse(int course);
    void setGpa(float gpa);

    static void printCount();
};

#endif
