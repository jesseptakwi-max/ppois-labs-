#pragma once

#include <atomic>
#include <string>

class IDGenerator {
public:
    static std::string generate(const std::string& prefix);

private:
    static std::atomic<unsigned long long> nextId;
};
