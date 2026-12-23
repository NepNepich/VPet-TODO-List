#include "tasklist.h"
#include "tasklistconverter.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Todolist {
    TaskList::TaskList() = default;

    uint32_t TaskList::add_task(std::string name) {
        uint32_t id = _next_id++;
        _items.push_back(TaskItem(id, name));
        return id;
    }

    uint32_t TaskList::add_task(std::string name, std::string description) {
        uint32_t id = _next_id++;
        _items.push_back(TaskItem(id, name, description));
        return id;
    }

    uint32_t TaskList::next_id() const {
        return _next_id;
    }

    const TaskItem* TaskList::item_at_position(uint32_t index) const {
        if (index >= _items.size()) {
            return nullptr;
        }
        return &_items[index];
    }

    bool TaskList::remove_by_id(uint32_t id) {
        for (auto iter = _items.begin(); iter != _items.end(); ++iter) {
            if (iter->id() == id) {
                _items.erase(iter);
                return true;
            }
        }
        return false;
    }

    bool TaskList::set_name(uint32_t id, std::string new_name) {
        TaskItem* item = find_by_id_mutable(id);
        if (item == nullptr) {
            return false;
        }
        item->set_name(new_name);
        return true;
    }

    bool TaskList::set_description(uint32_t id, std::string new_description) {
        TaskItem* item = find_by_id_mutable(id);
        if (item == nullptr) {
            return false;
        }
        item->set_description(new_description);
        return true;
    }

    bool TaskList::set_done(uint32_t id) {
        TaskItem* item = find_by_id_mutable(id);
        if (item == nullptr) {
            return false;
        }
        item->set_done();
        return true;
    }

    bool TaskList::set_not_done(uint32_t id) {
        TaskItem* item = find_by_id_mutable(id);
        if (item == nullptr) {
            return false;
        }
        item->set_not_done();
        return true;
    }

    bool TaskList::is_exists(uint32_t id) const {
        return find_by_id(id) != nullptr;
    }

    uint32_t TaskList::count() const {
        return static_cast<uint32_t>(_items.size());
    }

    uint32_t TaskList::id_at_position(uint32_t index) const {
        if (index >= _items.size()) {
            return 0; // out of bounds (?)
        }
        return _items[index].id();
    }

    const TaskItem* TaskList::find_by_id(uint32_t id) const {
        for (const auto& item : _items) {
            if (item.id() == id) {
                return &item;
            }
        }
        return nullptr;
    }

    TaskItem* TaskList::find_by_id_mutable(uint32_t id) {
        for (auto& item : _items) {
            if (item.id() == id) {
                return &item;
            }
        }
        return nullptr;
    }

    std::string TaskList::to_string() const {
        return TaskListConverter::format(*this);
    }

    bool TaskList::from_string(const std::string& data) {
        std::vector<TaskItem> items;
        uint32_t next_id = 0;
        if (!TaskListConverter::parse(data, items, next_id)) {
            return false;
        }
        _items = items;
        _next_id = next_id;
        return true;
    }
}
