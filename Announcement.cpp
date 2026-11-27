#include "Announcement.h"
#include "Utils.h"
#include <iostream>

Announcement::Announcement(const std::string& i, const std::string& t,
                           const std::string& d, const std::string& c)
    : id(i), title(t), date(d), content(c) {}

std::string Announcement::csvHeader() { return "id,title,date,content"; }

bool Announcement::fromFields(const std::vector<std::string>& f, Announcement& out) {
    if (f.size() != FIELD_COUNT) return false;
    out = Announcement(f[0], f[1], f[2], f[3]);
    return true;
}

std::string Announcement::toCSV() const {
    using Utils::escapeCSV;
    return escapeCSV(id) + "," + escapeCSV(title) + "," + escapeCSV(date) + "," + escapeCSV(content);
}

void Announcement::display() const {
    std::cout << "[" << id << "] " << title << " (" << date << ")\n"
              << "    " << content << "\n";
}

std::string Announcement::searchText() const {
    return id + " " + title + " " + date + " " + content;
}
