#pragma once

#include "entities/CompanySettings.h"
#include "entities/RestaurantBranch.h"

#include <string>
#include <vector>

class RestaurantCompany {
public:
    RestaurantCompany(const std::string& name, const std::string& legalName,
                      const std::string& taxIdentifier);
    RestaurantCompany(const std::string& id, const std::string& name,
                      const std::string& legalName,
                      const std::string& taxIdentifier);

    void rename(const std::string& name);
    void updateLegalName(const std::string& legalName);
    void updateTaxIdentifier(const std::string& taxIdentifier);

    void addBranch(const RestaurantBranch& branch);
    bool removeBranch(const std::string& branchId);
    RestaurantBranch& findBranch(const std::string& branchId);
    const RestaurantBranch& findBranch(const std::string& branchId) const;

    std::size_t getBranchCount() const;
    std::size_t getActiveBranchCount() const;
    bool hasBranch(const std::string& branchId) const;

    CompanySettings& getSettings();
    const CompanySettings& getSettings() const;
    const std::vector<RestaurantBranch>& getBranches() const;

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getLegalName() const;
    const std::string& getTaxIdentifier() const;

private:
    std::string id;
    std::string name;
    std::string legalName;
    std::string taxIdentifier;
    CompanySettings settings;
    std::vector<RestaurantBranch> branches;
};
