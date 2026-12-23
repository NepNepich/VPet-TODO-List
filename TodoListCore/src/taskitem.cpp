#include "taskitem.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace Todolist {
    TaskItem::TaskItem(uint32_t id, std::string name)
        : _id(id)
        , _name(truncate(name, TASKITEM_MAX_NAME_LENGTH))
        , _description("Nopahhh")
    {}

    TaskItem::TaskItem(uint32_t id, std::string name, std::string description)
        : _id(id)
        , _name(truncate(name, TASKITEM_MAX_NAME_LENGTH))
        , _description(truncate(description, TASKITEM_MAX_DESCRIPTION_LENGTH))
    {}

    uint32_t TaskItem::id() const {
        return _id;
    }

    const std::string& TaskItem::name() const {
        return _name;
    }

    const std::string& TaskItem::description() const {
        return _description;
    }

    bool TaskItem::is_done() const {
        return _is_done;
    }

    void TaskItem::set_name(std::string new_name) {
        _name = truncate(new_name, TASKITEM_MAX_NAME_LENGTH);
    }

    void TaskItem::set_description(std::string new_description) {
        _description = truncate(new_description, TASKITEM_MAX_DESCRIPTION_LENGTH);
    }

    void TaskItem::set_done() {
        _is_done = true;
    }

    void TaskItem::set_not_done() {
        _is_done = false;
    }

    int TaskItem::copy_string(const std::string& str, char* buffer, uint32_t buffer_size) {
        if (buffer == nullptr) {
            return -1; // buffer is null
        }
        if (str.size() >= UINT32_MAX) {
            return -1; // prevent overflow of cast
        }
        uint32_t needed_bytes_amount = static_cast<uint32_t>(str.size()) + 1;
        if (buffer_size < needed_bytes_amount) {
            return -1; // buffer is too small
        }
        std::memcpy(buffer, str.c_str(), needed_bytes_amount);

        return static_cast<int>(str.size());
    }

    std::string TaskItem::truncate(std::string str, std::size_t max) {
        if (str.size() > max) {
            str.resize(max);
        }
        return str;
    }
}
