//
// Created by djy on 2021/11/22.
//

#include "../include/Objects.h"

Objects::Objects() {
}

Objects::~Objects() {
    if (m_spListener) {
        delete m_spListener;
    }
}

void Objects::setListener(IObjectListener *listener) {
    if (listener == nullptr) {
        delete m_spListener;
    }
    m_spListener = listener;
}

void Objects::setUser(User &user) {
    LOGE("setUser");
    LOGE("%s,%s,%d,%d", user.name.c_str(), user.address.c_str(), user.age, user.count);
}

User Objects::getUser() {
    LOGE("getUser");
    User user = {"amani", 32, "beyond", 100};
    return user;
}

string Objects::setString(string msg) {
    LOGE("setString");
    return msg + ":jni";
}

void Objects::init() {
    LOGE("init");
    if (m_spListener) {
        m_spListener->onInitDone();
    }
}

void Objects::start() {
    LOGE("start");
    if (m_spListener) {
        m_spListener->onStartDone();
    }
}

void Objects::stop() {
    LOGE("stop");
    if (m_spListener) {
        m_spListener->onStopDone();
    }
}