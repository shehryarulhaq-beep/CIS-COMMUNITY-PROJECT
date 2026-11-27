#include "Utils.h"
#include <algorithm>
#include <cctype>

namespace Utils {

std::vector<std::string> splitCSV(const std::string& line) {
    std::vector<std::string> fields;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') { cur += '"'; ++i; }
            else inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    fields.push_back(cur);
    return fields;
}

std::string escapeCSV(const std::string& field) {
    if (field.find_first_of(",\"\n") == std::string::npos) return field;
    std::string out = "\"";
    for (char c : field) { if (c == '"') out += '"'; out += c; }
    return out + "\"";
}

std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::string toLower(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return r;
}

bool containsIgnoreCase(const std::string& text, const std::string& keyword) {
    return toLower(text).find(toLower(keyword)) != std::string::npos;
}

bool isNotEmpty(const std::string& s) { return !trim(s).empty(); }

bool isValidDate(const std::string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (size_t i = 0; i < d.size(); ++i)
        if (i != 4 && i != 7 && !std::isdigit((unsigned char)d[i])) return false;
    int month = std::stoi(d.substr(5, 2)), day = std::stoi(d.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

bool isValidTime(const std::string& t) {
    if (t.size() != 5 || t[2] != ':') return false;
    if (!std::isdigit((unsigned char)t[0]) || !std::isdigit((unsigned char)t[1]) ||
        !std::isdigit((unsigned char)t[3]) || !std::isdigit((unsigned char)t[4])) return false;
    int h = std::stoi(t.substr(0, 2)), m = std::stoi(t.substr(3, 2));
    return h < 24 && m < 60;
}

} // namespace Utils
