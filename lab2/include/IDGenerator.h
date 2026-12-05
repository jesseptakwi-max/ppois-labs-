#ifndef ID_GENERATOR_H
#define ID_GENERATOR_H

#include <cstdint>
#include <string>

class IDGenerator {
private:
    std::string prefix;
    std::uint64_t nextNumber;

public:
    explicit IDGenerator(const std::string& prefix,
                         std::uint64_t startNumber = 1);

    std::string generate();
    void setNextNumber(std::uint64_t number);
    std::uint64_t getNextNumber() const;
    bool hasValidPrefix() const;
};

#endif
