#ifndef ATAXX_GLOBALS_H
#define ATAXX_GLOBALS_H
#include <atomic>
#include <thread>
#include "constants.h"
#include "../src/ataxx.h"

namespace Tungsten {
    using u64=uint64_t;
    // struct StackEntry {
    //     Ataxx::Move movePlayed{};
    // };
    struct SearchState {
        //StackEntry stack[MAXPLY]{};
        u64 nodes{};
        int seldepth=0;
        void clear() {
            nodes=0;
            seldepth=0;
            // for (auto &entry:stack) {
            //     entry=StackEntry();
            // }
        }
    };
    struct GlobalState {
        SearchState searchState{};
        //hist/killers go here
    };
    inline std::atomic stopFlag{false};
    inline std::thread searchThread;
    inline int timeLimit=0;

    inline auto globalPos=Ataxx::Board();
    inline GlobalState globalState{};
}



#endif //ATAXX_GLOBALS_H
