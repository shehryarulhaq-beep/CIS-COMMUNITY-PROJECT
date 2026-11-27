#include "Contact.h"
#include "Utils.h"
#include <iostream>

Contact::Contact(const std::string& n, const std::string& r,
                 const std::string& e, const std::string& d)
    : name(n), role(r), email(e), details(d) {}

std::string Contact::csvHeader() { return "name,role,email,details"; }

bool Contact::fromFields(const std::vector<std::string>& f, Contact& out) {
    if (f.size() != FIELD_COUNT) return false;
    out = Contact(f[0], f[1], f[2], f[3]);
    return true;
}

std::string Contact::toCSV() const {
    using Utils::escapeCSV;
    return escapeCSV(name) + "," + escapeCSV(role) + "," + escapeCSV(email) + "," + escapeCSV(details);
}

void Contact::display() const {
    std::cout << name << " - " << role << "\n"
              << "    Email: " << email << "\n"
              << "    " << details << "\n";
}

std::string Contact::searchText() const { return name + " " + role + " " + email + " " + details; }
