#ifndef ATAXX_UAI_H
#define ATAXX_UAI_H
#include <iostream>
#include <sstream>
#include <vector>

#include "constants.h"
#include "globals.h"
#include "root.h"

namespace Tungsten {
    inline std::vector<std::string> chunker(const std::string &line) {
        std::istringstream iss(line);
        std::vector<std::string> chunks;
        if (line.empty()) {
            chunks.emplace_back("");
            return chunks;
        }
        std::string chunk;
        while (iss>>chunk) {chunks.push_back(chunk);}
        return chunks;
    }

    inline int timeManagement(const Ataxx::Board &pos,const int wtime,const int btime,const int winc,const int binc) {
        const int time=pos.stm()?btime/20+binc/2:wtime/20+winc/2;
        if (!pos.stm()&&wtime+winc<=22&&wtime+winc!=0) {return 1;}
        if (pos.stm()&&btime+binc<=22&&btime+binc!=0){return 1;}
        return time;
    }

    inline void uai() {
        std::ios::sync_with_stdio(false);
        std::string line;
        bool running=true;
        while (running) {
            //std::getline(std::cin, line);
            if (!std::getline(std::cin, line)) { std::cerr << "EOF\n"; break; }
            std::cerr << "<< " << line << "\n";
            // ... handle command ...
            std::cerr << ">> done\n";
            const auto command=chunker(line);
            if (command[0]=="quit") {
                stopFlag.store(true);
                if (searchThread.joinable()){searchThread.join();}
                running=false;
            }
            if (command[0]=="uai"){std::cout<<"id name Tungsten\nid author Bryan.E\nuaiok\n"<<std::flush;}
            if (command[0]=="isready"){std::cout<<"readyok\n"<<std::flush;}
            if (command[0]=="show"){std::cout<<globalPos<<"\n"<<std::flush;}
            if (command[0]=="position") {
                int moves_start=0;
                if (command[1]=="startpos") {
                    moves_start=3;
                    globalPos.setFen();
                }
                else if (command[1]=="fen") {
                    std::string fen{};
                    for (int i=2;i<command.size();i++) {
                        if (command[i]=="moves") {
                            moves_start=i+1;
                            break;
                        }
                        fen+=command[i]+" ";
                    }
                    fen.pop_back();
                    globalPos.setFen(fen);
                }
                if (moves_start!=0) {
                    for (int i=moves_start;i<command.size();i++) {
                        globalPos.makeMove(Ataxx::utils::strToMove(globalPos,command[i]));
                    }
                }
            }
            if (command[0]=="uainewgame") {
                stopFlag.store(true);
                if (searchThread.joinable()){searchThread.join();}
                //clear data from tt and other tables
            }
            if (command[0]=="go") {
                stopFlag.store(true);
                if (searchThread.joinable()){searchThread.join();}
                stopFlag.store(false);
                int wtime=0;
                int btime=0;
                int winc=0;
                int binc=0;
                int depthLimit=MAXPLY;
                int nodeLimit=0;
                bool movetime=false;
                for (int i=0;i<command.size()-1;i++) {
                    if (command[i]=="wtime") {wtime=std::stoi(command[i+1]);}
                    if (command[i]=="btime") {btime=std::stoi(command[i+1]);}
                    if (command[i]=="winc") {winc=std::stoi(command[i+1]);}
                    if (command[i]=="binc") {binc=std::stoi(command[i+1]);}
                    if (command[i]=="depth") {depthLimit=std::stoi(command[i+1]);}
                    if (command[i]=="nodes") {nodeLimit=std::stoi(command[i+1]);}
                    if (command[i]=="movetime") {
                        timeLimit=std::stoi(command[i+1]);
                        movetime=true;
                    }
                }
                if (!movetime) {timeLimit=timeManagement(globalPos,wtime,btime,winc,binc);}
                searchThread=std::thread(root,globalPos,timeLimit,depthLimit,nodeLimit,true);
            }
            if (command[0]=="stop") {
                stopFlag.store(true);
            }
        }
        if (searchThread.joinable()){searchThread.join();}
    }
}





#endif //ATAXX_UAI_H
