//
// Created by djy on 2021/11/22.
//

#ifndef JNI_BASICDATA_H
#define JNI_BASICDATA_H
#define LOG_TAG "BasicData"

#include "Log.h"

class BasicData {
public:
    BasicData();

    ~BasicData();

    char setByte(char nunmer);

    short setShort(short number);

    int setInt(int number);

    long setLong(long number);

    float setFloat(float number);

    double setDouble(double number);

    bool setBoolean(bool number);

private:

};


#endif //JNI_BASICDATA_H
