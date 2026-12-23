#ifndef TASKLISTCONVERTER_H
#define TASKLISTCONVERTER_H

#include "taskitem.h"
#include "tasklist.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Todolist {
    class TaskListConverter {
    public:
        static std::string format(const TaskList& list);
        static bool parse(const std::string& data,
                          std::vector<TaskItem>& out_items,
                          uint32_t& out_next_id);
    };
}
#endif // TASKLISTCONVERTER_H
