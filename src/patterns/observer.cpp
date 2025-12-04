#include "observer.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>

FileObserver::FileObserver(const std::string& filePath) : filePath(filePath) {}

void FileObserver::update(const std::string& message) {
    std::ofstream file(filePath, std::ios::app);
    if(file.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        file << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
             << " | " << message << std::endl;
    }
}

void ConsoleObserver::update(const std::string& message) {
    std::cout << "[BATTLE] " << message << std::endl;
}

void CompositeObserver::addObserver(std::shared_ptr<IObserver> observer) {
    observers.push_back(observer);
}

void CompositeObserver::update(const std::string& message) {
    for(auto& obs : observers) obs->update(message);
}