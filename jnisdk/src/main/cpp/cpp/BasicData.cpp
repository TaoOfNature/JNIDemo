//
// Created by djy on 2021/11/22.
//

#include "../include/BasicData.h"

BasicData::BasicData() {}

BasicData::~BasicData() {}

char BasicData::setByte(char number) {
    LOGE("setByte");
    return number + 1;
}

short BasicData::setShort(short number) {
    LOGE("setShort");
    return number + 1;
}

int BasicData::setInt(int number) {
    LOGE("setInt");
    return number + 1;
}

long BasicData::setLong(long number) {
    LOGE("setLong");
    return number + 1;
}

float BasicData::setFloat(float number) {
    LOGE("setFloat");
    return number + 1;
}

double BasicData::setDouble(double number) {
    LOGE("setDouble");
    return number + 1;
}

bool BasicData::setBoolean(bool number) {
    LOGE("setBoolean");
    return !number;
}
