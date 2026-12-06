#include "entities/RestaurantCompany.h"
#include "exceptions/BranchNotFoundException.h"
#include "exceptions/InvalidRestaurantDataException.h"
#include "utilities/IDGenerator.h"
#include "utilities/ValidationService.h"

#include <algorithm>

RestaurantCompany::RestaurantCompany(const std::string& nameValue,
                                     const std::string& legalNameValue,
                                     const std::string& taxIdentifierValue)
    : id(IDGenerator::generate("CO")) {
    rename(nameValue);
    updateLegalName(legalNameValue);
    updateTaxIdentifier(taxIdentifierValue);
}

RestaurantCompany::RestaurantCompany(
    const std::string& idValue,
    const std::string& nameValue,
    const std::string& legalNameValue,
    const std::string& taxIdentifierValue
) : RestaurantCompany(nameValue, legalNameValue, taxIdentifierValue) {
    if (idValue.empty()) {
        throw InvalidRestaurantDataException("Company ID cannot be empty.");
    }
    id = idValue;
}

void RestaurantCompany::rename(const std::string& value) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException("Company name cannot be empty.");
    }
    name = value;
}

void RestaurantCompany::updateLegalName(const std::string& value) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException("Legal name cannot be empty.");
    }
    legalName = value;
}

void RestaurantCompany::updateTaxIdentifier(const std::string& value) {
    if (!ValidationService::isNotEmpty(value)) {
        throw InvalidRestaurantDataException("Tax identifier cannot be empty.");
    }
    taxIdentifier = value;
}

void RestaurantCompany::addBranch(const RestaurantBranch& branch) {
    if (hasBranch(branch.getId())) {
        throw InvalidRestaurantDataException("Branch is already registered.");
    }
    branches.push_back(branch);
}

bool RestaurantCompany::removeBranch(const std::string& branchId) {
    const auto found = std::find_if(
        branches.begin(), branches.end(),
        [&branchId](const RestaurantBranch& branch) {
            return branch.getId() == branchId;
        }
    );

    if (found == branches.end()) {
        return false;
    }

    branches.erase(found);
    return true;
}

RestaurantBranch& RestaurantCompany::findBranch(const std::string& branchId) {
    for (auto& branch : branches) {
        if (branch.getId() == branchId) {
            return branch;
        }
    }
    throw BranchNotFoundException("Restaurant branch not found: " + branchId);
}

const RestaurantBranch& RestaurantCompany::findBranch(
    const std::string& branchId
) const {
    for (const auto& branch : branches) {
        if (branch.getId() == branchId) {
            return branch;
        }
    }
    throw BranchNotFoundException("Restaurant branch not found: " + branchId);
}

std::size_t RestaurantCompany::getBranchCount() const {
    return branches.size();
}

std::size_t RestaurantCompany::getActiveBranchCount() const {
    return static_cast<std::size_t>(std::count_if(
        branches.begin(), branches.end(),
        [](const RestaurantBranch& branch) {
            return branch.isOperational();
        }
    ));
}

bool RestaurantCompany::hasBranch(const std::string& branchId) const {
    return std::any_of(
        branches.begin(), branches.end(),
        [&branchId](const RestaurantBranch& branch) {
            return branch.getId() == branchId;
        }
    );
}

CompanySettings& RestaurantCompany::getSettings() { return settings; }
const CompanySettings& RestaurantCompany::getSettings() const { return settings; }
const std::vector<RestaurantBranch>& RestaurantCompany::getBranches() const {
    return branches;
}

const std::string& RestaurantCompany::getId() const { return id; }
const std::string& RestaurantCompany::getName() const { return name; }
const std::string& RestaurantCompany::getLegalName() const { return legalName; }
const std::string& RestaurantCompany::getTaxIdentifier() const {
    return taxIdentifier;
}
