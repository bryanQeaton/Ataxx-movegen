#ifndef ATAXX_ROOT_H
#define ATAXX_ROOT_H
#include <random>
#include "../src/ataxx.h"


namespace Tungsten {
    using u64=uint64_t;
    struct RootReturn {
        int value{};
        u64 nodes{};
    };
    RootReturn rootNew(const Ataxx::Board &pos,const int timeLimitInternal,const int depthLimitInternal,const int nodeLimitInternal,const bool verbose=true) {

    }



    inline void root(const Ataxx::Board &pos,const int timeLimitInternal,const int depthLimitInternal,const int nodeLimitInternal,const bool verbose=true) {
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
