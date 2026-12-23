#ifndef TASKLIST_H
#define TASKLIST_H

#include "taskitem.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Todolist {
    class TaskList {
    public:
        TaskList();

        uint32_t next_id() const;
        const TaskItem* item_at_position(uint32_t index) const;

        bool set_name(uint32_t id, std::string new_name);
        bool set_description(uint32_t id, std::string new_description);
        bool set_done(uint32_t id);
        bool set_not_done(uint32_t id);

        uint32_t add_task(std::string name);
        uint32_t add_task(std::string name, std::string description);
        bool remove_by_id(uint32_t id);
        bool is_exists(uint32_t id) const;
        uint32_t id_at_position(uint32_t index) const;
        const TaskItem* find_by_id(uint32_t id) const;
        uint32_t count() const;
        std::string to_string() const;
        bool from_string(const std::string& data);
    private:
        std::vector<TaskItem> _items;
        uint32_t _next_id = 1; // 0 reserved for error
        TaskItem* find_by_id_mutable(uint32_t id);
    };
}

#endif // TASKLIST_H
