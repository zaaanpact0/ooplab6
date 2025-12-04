#pragma once
#include <string>
#include <vector>
#include <memory>
#include "../../include/config.hpp"

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void update(const std::string& message) = 0;
};

class FileObserver : public IObserver {
private:
    std::string filePath;
public:
    explicit FileObserver(const std::string& filePath = Config::LOG_FILE);
    void update(const std::string& message) override;
};

class ConsoleObserver : public IObserver {
public:
    void update(const std::string& message) override;
};

class CompositeObserver : public IObserver {
private:
    std::vector<std::shared_ptr<IObserver>> observers;
public:
    void addObserver(std::shared_ptr<IObserver> observer);
    void update(const std::string& message) override;
};