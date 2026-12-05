#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>


inline std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return s;
}

inline std::string to_upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return s;
}

inline std::string to_title_case(std::string s) {
    bool next_upper = true;
    for (auto& c : s) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            next_upper = true;
        }
        else {
            c = next_upper ? std::toupper(static_cast<unsigned char>(c))
                : std::tolower(static_cast<unsigned char>(c));
            next_upper = false;
        }
    }
    return s;
}


inline std::string trim(const std::string& s) {
    auto first = s.find_first_not_of(" \t\n\r\f\v");
    if (first == std::string::npos) return "";
    auto last = s.find_last_not_of(" \t\n\r\f\v");
    return s.substr(first, last - first + 1);
}

inline std::string trim_left(const std::string& s) {
    auto first = s.find_first_not_of(" \t\n\r\f\v");
    return first == std::string::npos ? "" : s.substr(first);
}

inline std::string trim_right(const std::string& s) {
    auto last = s.find_last_not_of(" \t\n\r\f\v");
    return last == std::string::npos ? "" : s.substr(0, last + 1);
}


inline bool is_blank(const std::string& s) {
    return s.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
}

inline bool starts_with(const std::string& s, const std::string& prefix) {
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

inline bool ends_with(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() &&
        s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

inline bool contains(const std::string& s, const std::string& sub) {
    return s.find(sub) != std::string::npos;
}


inline std::vector<std::string> split(const std::string& s, char delim,
    bool skip_empty = true) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == delim) {
            if (!skip_empty || !cur.empty()) out.push_back(std::move(cur));
            cur.clear();
        }
        else {
            cur += c;
        }
    }
    if (!skip_empty || !cur.empty()) out.push_back(std::move(cur));
    return out;
}

inline std::string join(const std::vector<std::string>& parts,
    const std::string& sep) {
    if (parts.empty()) return "";
    std::string result = parts[0];
    for (size_t i = 1; i < parts.size(); ++i)
        result += sep + parts[i];
    return result;
}


inline std::string replace(std::string s,
    const std::string& from, const std::string& to) {
    if (from.empty()) return s;
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != std::string::npos) {
        s.replace(pos, from.size(), to);
        pos += to.size();
    }
    return s;
}


inline std::string repeat(const std::string& s, int n) {
    std::string out;
    out.reserve(s.size() * static_cast<size_t>(std::max(0, n)));
    for (int i = 0; i < n; ++i) out += s;
    return out;
}

inline std::string reverse(std::string s) {
    std::reverse(s.begin(), s.end());
    return s;
}

inline std::string truncate(const std::string& s, size_t max_len,
    const std::string& ellipsis = "...") {
    if (s.size() <= max_len) return s;
    return s.substr(0, max_len - ellipsis.size()) + ellipsis;
}

inline std::string pad_left(const std::string& s, size_t width, char fill = ' ') {
    if (s.size() >= width) return s;
    return std::string(width - s.size(), fill) + s;
}

inline std::string pad_right(const std::string& s, size_t width, char fill = ' ') {
    if (s.size() >= width) return s;
    return s + std::string(width - s.size(), fill);
}