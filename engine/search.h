#ifndef ATAXX_SEARCH_H
#define ATAXX_SEARCH_H
#include "constants.h"
#include "eval.h"
#include "movesort.h"
#include "timer.h"
#include "tt.h"
#include "../src/ataxx.h"


namespace Tungsten {
    enum NodeType : bool {PV,nonPV};
    template<NodeType N>
    int search(Ataxx::Board &pos,GlobalState &state,int alph,int beta,int depth,int ply) {
        //final depth reached return eval
        if (depth<=0||ply>=MAXPLY){return eval(pos);}
        //stopflag set or time limit is reached
        if (stopFlag.load()||timer.checkTimer(state.searchState)){return ABORTSCORE;}
        //set search state flags
        state.searchState.nodes++;
        state.searchState.seldepth=std::max(state.searchState.seldepth,ply);
        //access transposition table
        const u64 hash=pos.hash();
        Entry *entry=tt.probe(hash);
        const int alphOrig=alph;
        const bool tthit=entry->key==key(hash);
        auto ttMove=Ataxx::Move();
        if (tthit) {
            if (entry->depth>=depth&&N!=PV&&ply!=0) {
                const int value=ttValueCorrectionProbe(entry->value,ply);
                if (entry->flag==Exact||
                    entry->flag==Lower&&value>=beta||
                    entry->flag==Upper&&value<=alph) {
                    return value;
                    }
            }
            ttMove=entry->move;
        }
        //generate movelist
        auto moves=Ataxx::Movelist();
        Ataxx::movegen::legalMoves(pos,moves);
        movesort(pos,moves,ttMove);
        //return endgame value
        if (moves.empty()) {
            int ret=0;
            const int score=pos.count();
            if (score>0){ret=BOUND-ply;}
            if (score<0){ret=-BOUND+ply;}
            return ret;
        }
        //iterate over moves
        int value=-BOUND;
        auto bestMove=Ataxx::Move();
        for (int m=0;m<moves.size();m++) {
            swapmove(moves,m);// O(n^2) swap-sort for early terminating lists

            //late move pruning
            if (__builtin_popcount(moves[m].getCaptures())==0&&m>0&&depth<6){break;}
            pos.makeMove(moves[m]);
            int child=-BOUND;
            if (N==nonPV||m>0) {
                child=-search<nonPV>(pos,state,-alph-1,-alph,depth-1,ply+1);
            }
            if (N==PV&&(m==0||child>alph)) {
                child=-search<PV>(pos,state,-beta,-alph,depth-1,ply+1);
            }
            //child=-search<PV>(pos,state,-beta,-alph,depth-1,ply+1);
            pos.unmakeMove(moves[m]);
            if (stopFlag.load()||timer.checkTimer(state.searchState)){return ABORTSCORE;}
            if (child>value) {
                value=child;
                if (ply==0){bestMove=moves[m];}
            }
            if (value>alph) {
                bestMove=moves[m];
                if (value>=beta) {
                    break;
                }
                alph=value;
            }
        }
        Flag flag=Exact;
        if (value<=alphOrig){flag=Upper;}
        else if (value>=beta){flag=Lower;}
        entry->value=ttValueCorrectionStore(value,ply);
        entry->flag=flag;
        entry->depth=depth;
        if (bestMove!=Ataxx::Move()) {entry->move=bestMove;}
        entry->key=key(hash);
        //info depth 10 score cp -200 nodes 5875592 time 2150 nps 2731562

        return value;
    }
}




#endif //ATAXX_SEARCH_H
