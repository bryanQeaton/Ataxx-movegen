#ifndef ATAXX_MOVESORT_H
#define ATAXX_MOVESORT_H
#include <algorithm>
#include <cstdint>


#include "../src/ataxx.h"

inline void movesort(const Ataxx::Board &pos,Ataxx::Movelist &moves,const Ataxx::Move &ttMove) {
    for (auto &move:moves) {
        int score=0;
        score+=__builtin_popcount(move.getCaptures());
        if (move==ttMove){move.setScore(32767);}
        else{move.setScore(score);}
    }
}
inline void swapmove(Ataxx::Movelist &moves,const int m) {
    int best_idx{};
    int16_t best_score=INT16_MIN;
    for (int n=m;n<moves.size();n++) {
        if (n==m){continue;}
        if (moves[n].score()>best_score) {
            best_score=moves[n].score();
            best_idx=n;
        }
    }
    if (best_score==INT16_MIN){return;}
    std::swap(moves[m],moves[best_idx]);
}


#endif //ATAXX_MOVESORT_H
