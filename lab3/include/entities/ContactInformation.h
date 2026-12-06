#pragma once

#include <string>

class ContactInformation {
public:
    ContactInformation() = default;
    ContactInformation(const std::string& phone, const std::string& email,
                       const std::string& website = "");

    bool isValid() const;
    void updatePhone(const std::string& phone);
    void updateEmail(const std::string& email);
    void updateWebsite(const std::string& website);

    const std::string& getPhone() const;
    const std::string& getEmail() const;
    const std::string& getWebsite() const;

private:
    std::string phone;
    std::string email;
    std::string website;
};
