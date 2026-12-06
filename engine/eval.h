#ifndef ATAXX_EVAL_H
#define ATAXX_EVAL_H
#include "../src/ataxx.h"

constexpr int SIDEMULT[2]={1,-1};
inline int eval(const Ataxx::Board &pos) {
    const int stoneScore=pos.sideCount(false)-pos.sideCount(true);
    const int value=stoneScore*100;
    return value*SIDEMULT[pos.stm()];
}

#endif //ATAXX_EVAL_H
