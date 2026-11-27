#include "Event.h"
#include "Utils.h"
#include <iostream>

Event::Event(const std::string& i, const std::string& t, const std::string& d,
             const std::string& tm, const std::string& v, const std::string& desc)
    : id(i), title(t), date(d), time(tm), venue(v), description(desc) {}

std::string Event::csvHeader() { return "id,title,date,time,venue,description"; }

bool Event::fromFields(const std::vector<std::string>& f, Event& out) {
    if (f.size() != FIELD_COUNT) return false;
    out = Event(f[0], f[1], f[2], f[3], f[4], f[5]);
    return true;
}

std::string Event::toCSV() const {
    using Utils::escapeCSV;
    return escapeCSV(id) + "," + escapeCSV(title) + "," + escapeCSV(date) + "," +
           escapeCSV(time) + "," + escapeCSV(venue) + "," + escapeCSV(description);
}

void Event::display() const {
    std::cout << "[" << id << "] " << title << "\n"
              << "    " << date << " " << time << " | " << venue << "\n"
              << "    " << description << "\n";
}

std::string Event::searchText() const {
    return id + " " + title + " " + date + " " + venue + " " + description;
}
