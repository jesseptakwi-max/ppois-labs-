#include "IDGenerator.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>

IDGenerator::IDGenerator(const std::string& prefix,
                         std::uint64_t startNumber)
    : prefix(prefix), nextNumber(startNumber) {
    if (!hasValidPrefix() || startNumber == 0) {
        throw std::invalid_argument("Invalid ID generator configuration.");
    }
}

std::string IDGenerator::generate() {
    std::ostringstream result;
    result << prefix << std::setw(3) << std::setfill('0') << nextNumber;
    ++nextNumber;
    return result.str();
}

void IDGenerator::setNextNumber(std::uint64_t number) {
    if (number == 0) {
        throw std::invalid_argument("ID number must be greater than zero.");
    }

    nextNumber = number;
}

std::uint64_t IDGenerator::getNextNumber() const {
    return nextNumber;
}

bool IDGenerator::hasValidPrefix() const {
    if (prefix.empty()) {
        return false;
    }

    for (const char character : prefix) {
        if (!std::isalnum(static_cast<unsigned char>(character))) {
            return false;
        }
    }

    return true;
}
