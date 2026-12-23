#include "tasklistconverter.h"
#include "tasklist.h"
#include "texthelpers.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Todolist {
    std::string TaskListConverter::format(const TaskList& list) {
        std::string out = "next_id=" + std::to_string(list.next_id()) + "\n";
        for (uint32_t i = 0; i < list.count(); ++i) {
            const TaskItem* item = list.item_at_position(i);
            out += std::to_string(item->id());
            out += '|';
            out += (item->is_done() ? '1' : '0');
            out += '|';
            out += TextHelpers::escape_field(item->name());
            out += '|';
            out += TextHelpers::escape_field(item->description());
            out += '\n';
        }
        return out;
    }

    bool TaskListConverter::parse(const std::string& data,
                                  std::vector<TaskItem>& out_items,
                                  uint32_t& out_next_id) {
        out_items.clear();
        out_next_id = 0;
        std::vector<std::string> lines;
        {
            std::string current;
            for (char c : data) {
                if (c == '\n') {
                    lines.push_back(current);
                    current.clear();
                } else {
                    current += c;
                }
            }
            if (!current.empty()) {
                lines.push_back(current);
            }
        }

        std::vector<std::string> nonempty;
        for (auto& l : lines) {
            if (!l.empty() && l.back() == '\r') {
                l.pop_back();
            }
            if (!l.empty()) {
                nonempty.push_back(l);
            }
        }

        if (nonempty.empty()) {
            out_next_id = 1;
            return true;
        }

        std::size_t index = 0;

        if (nonempty[index].rfind("next_id=", 0) != 0) {
            return false;
        }
        uint32_t next_id = 0;
        if (!TextHelpers::parse_uint32(nonempty[index].substr(8), next_id)) {
            return false;
        }
        if (next_id < 1) {
            return false;
        }
        ++index;

        std::vector<uint32_t> seen_ids;
        uint32_t max_id = 0;

        for (uint32_t i = 0; index < nonempty.size(); ++index) {
            std::vector<std::string> fields;
            if (!TextHelpers::split_task_line(nonempty[index], fields)) {
                return false;
            }
            if (fields.size() != 4) {
                return false;
            }

            uint32_t id = 0;
            if (!TextHelpers::parse_uint32(fields[0], id)) {
                return false;
            }
            if (id == 0) {
                return false;
            }

            for (uint32_t existing : seen_ids) {
                if (existing == id) {
                    return false;
                }
            }
            seen_ids.push_back(id);
            if (id > max_id) {
                max_id = id;
            }

            bool done;
            if (fields[1] == "0") {
                done = false;
            }
            else if (fields[1] == "1") {
                done = true;
            }
            else {
                return false;
            }

            std::string name, desc;
            if (!TextHelpers::unescape_field(fields[2], name)) {
                return false;
            }
            if (!TextHelpers::unescape_field(fields[3], desc)) {
                return false;
            }

            out_items.push_back(TaskItem(id, name, desc));
            if (done) {
                out_items.back().set_done();
            }
        }

        if (!seen_ids.empty() && next_id <= max_id) {
            next_id = max_id + 1;
        }

        out_next_id = next_id;

        return true;
    }
}
