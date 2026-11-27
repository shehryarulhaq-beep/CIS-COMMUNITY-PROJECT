#include "Resource.h"
#include "Utils.h"
#include <iostream>

Resource::Resource(const std::string& i, const std::string& t, const std::string& c,
                   const std::string& l, const std::string& d)
    : id(i), title(t), category(c), link(l), description(d) {}

std::string Resource::csvHeader() { return "id,title,category,link,description"; }

bool Resource::fromFields(const std::vector<std::string>& f, Resource& out) {
    if (f.size() != FIELD_COUNT) return false;
    out = Resource(f[0], f[1], f[2], f[3], f[4]);
    return true;
}

std::string Resource::toCSV() const {
    using Utils::escapeCSV;
    return escapeCSV(id) + "," + escapeCSV(title) + "," + escapeCSV(category) + "," +
           escapeCSV(link) + "," + escapeCSV(description);
}

void Resource::display() const {
    std::cout << "[" << id << "] " << title << " (" << category << ")\n"
              << "    " << description << "\n"
              << "    Link: " << link << "\n";
}

std::string Resource::searchText() const {
    return id + " " + title + " " + category + " " + description;
}
