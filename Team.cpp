#include "Team.h"
#include "Utils.h"
#include <iostream>

Team::Team(const std::string& i, const std::string& n, const std::string& dom,
           const std::string& desc, const std::string& c)
    : id(i), name(n), domain(dom), description(desc), contact(c) {}

std::string Team::csvHeader() { return "id,name,domain,description,contact"; }

bool Team::fromFields(const std::vector<std::string>& f, Team& out) {
    if (f.size() != FIELD_COUNT) return false;
    out = Team(f[0], f[1], f[2], f[3], f[4]);
    return true;
}

std::string Team::toCSV() const {
    using Utils::escapeCSV;
    return escapeCSV(id) + "," + escapeCSV(name) + "," + escapeCSV(domain) + "," +
           escapeCSV(description) + "," + escapeCSV(contact);
}

void Team::display() const {
    std::cout << "[" << id << "] " << name << " (" << domain << ")\n"
              << "    " << description << "\n"
              << "    Contact: " << contact << "\n";
}

std::string Team::searchText() const {
    return id + " " + name + " " + domain + " " + description;
}
