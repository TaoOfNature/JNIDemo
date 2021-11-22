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

class IObjectListener {
public:
    virtual void onInitDone() = 0;

    virtual void onStartDone() = 0;

    virtual void onStopDone() = 0;
};

class Objects {
public:
    Objects();

    ~Objects();

    void setListener(IObjectListener *listener);

    void setUser(User &user);

    User getUser();

    string setString(string msg);

    void init();

    void start();

    void stop();

private:
    IObjectListener *m_spListener;
};

#endif //JNI_OBJECTS_H
