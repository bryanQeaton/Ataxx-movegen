#ifndef ATAXX_ROOT_H
#define ATAXX_ROOT_H
#include <random>

#include "search.h"
#include "timer.h"
#include "../src/ataxx.h"


namespace Tungsten {
    using u64=uint64_t;
    struct RootReturn {
        int value{};
        Ataxx::Move move{};
        u64 nodes{};
    };

    inline RootReturn root(Ataxx::Board pos,const int timeLimitInternal,const int depthLimitInternal,const int nodeLimitInternal,const bool verbose=true) {
        auto best=RootReturn();
        timer.startTimer(timeLimitInternal);
        globalState.searchState=SearchState();
        Entry *entry=tt.probe(pos.hash());
        for (int d=1;d<=depthLimitInternal;d++) {
            const int value=search<PV>(pos,globalState,-BOUND,BOUND,d,0);
            if (stopFlag.load()){break;}
            best.value=value;
            best.move=entry->move;
            best.nodes=globalState.searchState.nodes;
            const int time=timer.getElapsed();
            const uint64_t nps=globalState.searchState.nodes*1000/(timer.getElapsed()+1);
            std::cout<<"info depth "<<d<<
                " score cp "<<best.value<<
                    " nodes "<<best.nodes<<
                        " time "<<time<<
                            " nps "<<nps<<
                                "\n"<<std::flush;
        }
        std::cout<<"bestmove "<<Ataxx::utils::moveTostr(best.move)<<"\n"<<std::flush;
        return best;
    }
    inline void rootRandom(const Ataxx::Board &pos,const int timeLimitInternal,const int depthLimitInternal,const int nodeLimitInternal,const bool verbose=true) {
        std::mt19937_64 gen(std::random_device{}());
        auto moves=Ataxx::Movelist();
        Ataxx::movegen::legalMoves(pos,moves);
        if (moves.empty()) {
            std::cout<<"bestmove 0000\n"<<std::flush;
            return;
        }
        std::uniform_int_distribution<int> dist(0,INT_MAX);
        std::cout<<"info depth 0 cp 0 nodes 1 time 0\nbestmove "<<Ataxx::utils::moveTostr(moves[dist(gen)%moves.size()])<<"\n"<<std::flush;
    }
}




#endif //ATAXX_ROOT_H
