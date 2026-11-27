#pragma once
#include "Record.h"
#include <vector>

class Announcement : public Record {
    std::string id, title, date, content;
public:
    static constexpr size_t FIELD_COUNT = 4;

    Announcement() = default;
    Announcement(const std::string& id, const std::string& title,
                 const std::string& date, const std::string& content);

    static std::string csvHeader();
    static bool fromFields(const std::vector<std::string>& f, Announcement& out);

    std::string toCSV() const override;
    void display() const override;
    std::string searchText() const override;
    std::string typeName() const override { return "Announcement"; }

    const std::string& getId() const { return id; }
    const std::string& getDate() const { return date; }
};
