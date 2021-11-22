//
// Created by djy on 2021/11/22.
//

#ifndef JNI_OBJECTS_H
#define JNI_OBJECTS_H
#define LOG_TAG "Objects"

#include "Log.h"
#include <string>

using namespace std;

struct User {
    string name;
    int age;
    string address;
    int count;
};

class Objects {
public:
    Objects();

    ~Objects();

    void setUser(User &user);

    User getUser();

    string setString(string msg);

};


#endif //JNI_OBJECTS_H
