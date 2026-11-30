#ifndef ATAXX_SEARCH_H
#define ATAXX_SEARCH_H
#include "engine/constants.h"
#include "src/ataxx.h"


namespace Tungsten {
    inline int search(Ataxx::Board &pos,int alph,int beta,int depth,int ply) {
        if (depth<=0){return pos.count();}
        auto moves=Ataxx::Movelist();
        Ataxx::movegen::legalMoves(pos,moves);
        if (moves.empty()){return pos.count();}
        int value=-BOUND;
        for (int m=0;m<moves.size();m++) {
            pos.makeMove(moves[m]);
            const int child=-search(pos,-beta,-alph,depth-1,ply+1);
            pos.unmakeMove(moves[m]);
            if (child>value) {
                value=child;
            }
            if (value>alph) {
                if (value>=beta) {
                    break;
                }
                alph=value;
            }
        }
        return value;
    }
}




#endif //ATAXX_SEARCH_H
