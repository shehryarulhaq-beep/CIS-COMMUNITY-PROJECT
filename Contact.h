#pragma once
#include "Record.h"
#include <vector>

class Contact : public Record {
    std::string name, role, email, details;
public:
    static constexpr size_t FIELD_COUNT = 4;

    Contact() = default;
    Contact(const std::string& name, const std::string& role,
            const std::string& email, const std::string& details);

    static std::string csvHeader();
    static bool fromFields(const std::vector<std::string>& f, Contact& out);

    std::string toCSV() const override;
    void display() const override;
    std::string searchText() const override;
    std::string typeName() const override { return "Contact"; }
};
