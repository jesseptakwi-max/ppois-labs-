#include "utilities/IDGenerator.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

std::atomic<unsigned long long> IDGenerator::nextId{1};

std::string IDGenerator::generate(const std::string& prefix) {
    if (prefix.empty()) {
        throw std::invalid_argument("ID prefix cannot be empty.");
    }

    const auto id = nextId.fetch_add(1);
    std::ostringstream result;
    result << prefix << std::setw(6) << std::setfill('0') << id;
    return result.str();
}
