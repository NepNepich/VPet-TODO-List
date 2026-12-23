#ifndef TEXTHELPERS_H
#define TEXTHELPERS_H

#include <cstdint>
#include <string>
#include <vector>

namespace Todolist {
    class TextHelpers {
    public:
        static std::string escape_field(const std::string& s);
        static bool unescape_field(const std::string& s, std::string& out);
        static bool parse_uint32(const std::string& s, uint32_t& out);
        static bool split_task_line(const std::string& line, std::vector<std::string>& fields);
    };
}
#endif // TEXTHELPERS_H
