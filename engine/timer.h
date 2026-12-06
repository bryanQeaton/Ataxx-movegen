#ifndef ATAXX_TIMER_H
#define ATAXX_TIMER_H
#include <chrono>

#include "constants.h"
#include "globals.h"

namespace Tungsten {
    struct Timer {
        std::chrono::system_clock::time_point searchStart{};
        int nodesTillTimerCheck=NODESBETWEENTIMERCHECKS;
        int timeLimit=0;
        uint64_t lastNodeCount=0;
        bool checkTimer(const SearchState &state) {
            if (nodesTillTimerCheck<=0) {
                const auto curr=std::chrono::high_resolution_clock::now();
                const int time=static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(curr-searchStart).count());
                nodesTillTimerCheck=NODESBETWEENTIMERCHECKS;
                if (time>=timeLimit&&timeLimit) {
                    stopFlag.store(true);
                    return true;
                }
            }
            else if (state.nodes!=lastNodeCount){
                nodesTillTimerCheck--;
                lastNodeCount=state.nodes;
            }
            return false;
        }
        [[nodiscard]] int getElapsed() const {
            const auto curr=std::chrono::high_resolution_clock::now();
            return static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(curr-searchStart).count());
        }
        void startTimer(const int timeLimitInternal) {
            searchStart=std::chrono::high_resolution_clock::now();
            nodesTillTimerCheck=NODESBETWEENTIMERCHECKS;
            timeLimit=timeLimitInternal;
        }
    };

    inline auto timer=Timer();
}



#endif //ATAXX_TIMER_H
