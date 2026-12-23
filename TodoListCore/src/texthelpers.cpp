#include "texthelpers.h"

namespace Todolist {
    std::string TextHelpers::escape_field(const std::string& str) {
        std::string out;
        out.reserve(str.size() + 8);
        for (char c : str) {
            switch (c) {
            case '\\':
                out += "\\\\";
                break;
            case '|':
                out += "\\|";
                break;
            case '\n':
                out += "\\n";
                break;
            case '\r':
                out += "\\r";
                break;
            default:
                out += c;
                break;
            }
        }
        return out;
    }

    bool TextHelpers::unescape_field(const std::string& str, std::string& out) {
        out.clear();
        out.reserve(str.size());
        for (std::size_t i = 0; i < str.size(); ++i) {
            char c = str[i];
            if (c == '\\') {
                if (i + 1 >= str.size()) {
                    return false;
                }
                char next = str[i + 1];
                switch (next) {
                case '\\':
                    out += '\\';
                    break;
                case '|':
                    out += '|';
                    break;
                case 'n':
                    out += '\n';
                    break;
                case 'r':
                    out += '\r';
                    break;
                default:
                    return false;
                }
                ++i;
            } else {
                out += c;
            }
        }
        return true;
    }

    bool TextHelpers::parse_uint32(const std::string& str, uint32_t& out) {
        if (str.empty()) {
            return false;
        }
        uint64_t value = 0;
        for (char c : str) {
            if (c < '0' || c > '9') {
                return false;
            }
            value = value * 10 + static_cast<uint64_t>(c - '0');
            if (value > UINT32_MAX) {
                return false;
            }
        }
        out = static_cast<uint32_t>(value);
        return true;
    }

    bool TextHelpers::split_task_line(const std::string& line, std::vector<std::string>& fields) {
        fields.clear();
        std::string current;
        for (std::size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (c == '\\') {
                if (i + 1 >= line.size()) {
                    return false;
                }
                current += c;
                current += line[i + 1];
                ++i;
            } else if (c == '|') {
                fields.push_back(current);
                current.clear();
            } else {
                current += c;
            }
        }
        fields.push_back(current);
        return true;
    }

}
