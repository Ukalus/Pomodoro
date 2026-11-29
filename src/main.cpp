
#include <chrono>
#include <iostream>
#include <thread>
#include <map>
#include <utility>


enum EcurrentMode {
    MAIN,
    WORKING,
    PAUSE
};

void pauseLoop(EcurrentMode mode, int pauseseconds);
void workLoop(EcurrentMode mode, int workseconds, int pauseseconds);

std::map<EcurrentMode, const std::string> CURRENT_MODE = {
    {EcurrentMode::MAIN, "Main"},
    {EcurrentMode::WORKING, "Working"},
    {EcurrentMode::PAUSE, "Pause"}
};


std::pair<int,int> askForIntervals(){
    int workTime=25;
    int pauseTime=5;
    
    std::cout << "Bitte Angeben Wie viele Minuten Du Lernen möchtest: (Standard:" << workTime << ")\n";
    std::cin >> workTime;
    std::cout << "Bitte Angeben Wie viele Minuten Du Pause machen möchtest: (Standard:" << pauseTime << ")\n";
    std::cin >> pauseTime;

    std::cout << "Du hast gewählt Arbeitszeit: " << workTime << "m | Pausezeit: " << pauseTime << "m\n";

    return {workTime*60, pauseTime*60};

}

void workLoop(EcurrentMode mode, int workseconds, int pauseseconds){
    const auto start{std::chrono::system_clock::now()};
    auto startSeconds = std::chrono::duration_cast<std::chrono::seconds>(start.time_since_epoch()).count();
    mode = EcurrentMode::WORKING;
    std::cout << "Starting...\n";
    while(true)
    {   
        
        auto currentTime = std::chrono::system_clock::now();
        const int currentTimeSeconds = std::chrono::duration_cast<std::chrono::seconds>(currentTime.time_since_epoch()).count();
        const int elapsedSeconds = currentTimeSeconds - startSeconds;
        if(elapsedSeconds > workseconds){
            std::cout << "\033[2K" << "Fertig mit der Arbeit Zeit für eine Pause!\n" << std::flush;
            mode = EcurrentMode::PAUSE;
            pauseLoop(mode, pauseseconds);
            currentTime = std::chrono::system_clock::now();
            startSeconds = std::chrono::duration_cast<std::chrono::seconds>(currentTime.time_since_epoch()).count();
            mode = EcurrentMode::WORKING;
            continue;
        }

        std::cout << "\033[2K" << "Current Mode:" + CURRENT_MODE.at(mode) << "\n";
        std::cout << "\033[2K" << (elapsedSeconds / 60) << "m" << elapsedSeconds % 60 << "s\n";
        std::cout << "\033[2A" << std::flush;
        
        std::this_thread::sleep_for(std::chrono::nanoseconds(10));
        std::this_thread::sleep_until(std::chrono::system_clock::now() + std::chrono::seconds(1));
    }
}

void pauseLoop(EcurrentMode mode, int pauseseconds){
    const auto start = std::chrono::system_clock::now();
    const auto startSeconds = std::chrono::duration_cast<std::chrono::seconds>(start.time_since_epoch()).count();

    while(true){
        const auto currentTime = std::chrono::system_clock::now();
        const int currentTimeSeconds = std::chrono::duration_cast<std::chrono::seconds>(currentTime.time_since_epoch()).count();
        const int elapsedSeconds = currentTimeSeconds - startSeconds;
        if(elapsedSeconds > pauseseconds){
            std::cout << "\033[2K" << "Zeit Weiter zu Arbeiten!\n" << std::flush;
            break;
        }
        std::cout << "\033[2K" << "Current Mode:" + CURRENT_MODE.at(mode) << "\n";
        std::cout << "\033[2K" << (elapsedSeconds / 60) << "m" << elapsedSeconds % 60 << "s\n";
        std::cout << "\033[2A" << std::flush;
        std::this_thread::sleep_for(std::chrono::nanoseconds(10));
        std::this_thread::sleep_until(std::chrono::system_clock::now() + std::chrono::seconds(1));
    }

}


int main(){
    EcurrentMode mode = EcurrentMode::MAIN;
    auto [workseconds, pauseseconds] = askForIntervals();
    
    workLoop(mode, workseconds, pauseseconds);
        
}