#ifndef ATAXX_TT_H
#define ATAXX_TT_H
#include <vector>
#include "constants.h"
#include "../src/ataxx.h"


namespace Tungsten {
    inline uint32_t key(const uint64_t hash){return hash>>32;}
    enum Flag : uint8_t {Upper,Lower,Exact,None};
    struct Entry {
        uint32_t key=0;
        uint8_t depth=0;
        int16_t value=-BOUND;
        Flag flag=None;
        Ataxx::Move move{};
    };
    struct Bucket { alignas(64)
        Entry entries[4]{};
    };
    class TT {
        std::vector<Bucket> table;
        size_t TTSIZE{};

    public:
        Entry *probe(const uint64_t hash) {
            Entry *empty=nullptr;
            Entry *lowest=nullptr;
            auto &bucket=table[hash%TTSIZE];
            for (auto &entry:bucket.entries) {
                if (entry.key==key(hash)) {return &entry;}
                if (lowest==nullptr||entry.depth<lowest->depth) {lowest=&entry;}
                else if (entry.key==0) {empty=&entry;}
            }
            if (empty!=nullptr){return empty;}
            return lowest;
        }
        void clear() {
            for (auto &bucket:table) {
                for (auto &entry:bucket.entries) {
                    entry=Entry();
                }
            }
        }
        void prefetch(const uint64_t hash) const {
            __builtin_prefetch(&table[hash%TTSIZE],0,1);
        }
        explicit TT(const size_t mb) {
            TTSIZE=mb*1024ull*1024ull/sizeof(Bucket);
            table.resize(TTSIZE);
        }
    };
    inline auto tt=TT(16);
    inline int ttValueCorrectionProbe(const int value,const int ply) {
        if (value>BOUND-MAXPLY){return value-ply;}
        if (value<-BOUND+MAXPLY){return value+ply;}
        return value;
    }
    inline int ttValueCorrectionStore(const int value,const int ply) {
        if (value>BOUND-MAXPLY){return value+ply;}
        if (value<-BOUND+MAXPLY){return value-ply;}
        return value;
    }
}

#endif //ATAXX_TT_H
