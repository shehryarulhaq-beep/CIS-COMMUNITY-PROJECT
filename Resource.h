#pragma once
#include "Record.h"
#include <vector>

class Resource : public Record {
    std::string id, title, category, link, description;
public:
    static constexpr size_t FIELD_COUNT = 5;

    Resource() = default;
    Resource(const std::string& id, const std::string& title, const std::string& category,
             const std::string& link, const std::string& description);

    static std::string csvHeader();
    static bool fromFields(const std::vector<std::string>& f, Resource& out);

    std::string toCSV() const override;
    void display() const override;
    std::string searchText() const override;
    std::string typeName() const override { return "Resource"; }

    const std::string& getId() const { return id; }
    const std::string& getCategory() const { return category; }
};
