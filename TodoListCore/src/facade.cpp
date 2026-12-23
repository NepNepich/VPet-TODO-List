#include "todoabi.h"
#include "tasklist.h"
#include "taskitem.h"

#include <string>

using namespace Todolist;

extern "C" {
    TODOLISTCORE_API void* TodoListCore_TaskList_Create() {
        try {
            return new TaskList();
        } catch (...) {
            return nullptr;
        }
    }

    TODOLISTCORE_API void TodoListCore_TaskList_Destroy(void* list) {
        delete static_cast<TaskList*>(list);
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_AddTask(
        void* list, const char* name) {
        if (!list) {
            return 0;
        }
        try {
            std::string n = name ? name : "";
            return static_cast<TaskList*>(list)->add_task(n);
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_AddTaskWithDescription(
        void* list, const char* name, const char* description) {
        if (!list) return 0;
        try {
            std::string n = name ? name : "";
            std::string d = description ? description : "";
            return static_cast<TaskList*>(list)->add_task(n, d);
        } catch (...) {
            return 0;
        }
    }

    // --- Remove ---

    TODOLISTCORE_API int TodoListCore_TaskList_RemoveById(void* list, uint32_t id) {
        if (!list) return 0;
        try {
            return static_cast<TaskList*>(list)->remove_by_id(id) ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    // --- Modify ---

    TODOLISTCORE_API int TodoListCore_TaskList_SetName(
        void* list, uint32_t id, const char* new_name) {
        if (!list) return 0;
        try {
            std::string s = new_name ? new_name : "";
            return static_cast<TaskList*>(list)->set_name(id, s) ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_SetDescription(
        void* list, uint32_t id, const char* new_description) {
        if (!list) return 0;
        try {
            std::string s = new_description ? new_description : "";
            return static_cast<TaskList*>(list)->set_description(id, s) ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_SetDone(
        void* list, uint32_t id, int done) {
        if (!list) return 0;
        try {
            TaskList* tl = static_cast<TaskList*>(list);
            bool ok = done ? tl->set_done(id) : tl->set_not_done(id);
            return ok ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    // --- Query ---

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_Count(void* list) {
        if (!list) return 0;
        try {
            return static_cast<TaskList*>(list)->count();
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_IdAtPosition(void* list, uint32_t index) {
        if (!list) return 0;
        try {
            return static_cast<TaskList*>(list)->id_at_position(index);
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_IsExists(void* list, uint32_t id) {
        if (!list) return 0;
        try {
            return static_cast<TaskList*>(list)->is_exists(id) ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_NextId(void* list) {
        if (!list) return 0;
        try {
            return static_cast<TaskList*>(list)->next_id();
        } catch (...) {
            return 0;
        }
    }

    // --- Item access (by id) ---

    TODOLISTCORE_API int TodoListCore_TaskList_IsDone(void* list, uint32_t id) {
        if (!list) return 0;
        try {
            const TaskItem* item = static_cast<TaskList*>(list)->find_by_id(id);
            if (!item) return 0;
            return item->is_done() ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_GetNameLen(void* list, uint32_t id) {
        if (!list) return 0;
        try {
            const TaskItem* item = static_cast<TaskList*>(list)->find_by_id(id);
            if (!item) return 0;
            return static_cast<uint32_t>(item->name().size());
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_GetName(
        void* list, uint32_t id, char* buffer, uint32_t buffer_size) {
        if (!list) return -1;
        try {
            const TaskItem* item = static_cast<TaskList*>(list)->find_by_id(id);
            if (!item) return -1;
            return TaskItem::copy_string(item->name(), buffer, buffer_size);
        } catch (...) {
            return -1;
        }
    }

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_GetDescriptionLen(void* list, uint32_t id) {
        if (!list) return 0;
        try {
            const TaskItem* item = static_cast<TaskList*>(list)->find_by_id(id);
            if (!item) return 0;
            return static_cast<uint32_t>(item->description().size());
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_GetDescription(
        void* list, uint32_t id, char* buffer, uint32_t buffer_size) {
        if (!list) return -1;
        try {
            const TaskItem* item = static_cast<TaskList*>(list)->find_by_id(id);
            if (!item) return -1;
            return TaskItem::copy_string(item->description(), buffer, buffer_size);
        } catch (...) {
            return -1;
        }
    }

    // --- Serialization ---

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_ToFileLen(void* list) {
        if (!list) return 0;
        try {
            std::string s = static_cast<TaskList*>(list)->to_string();
            return static_cast<uint32_t>(s.size());
        } catch (...) {
            return 0;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_ToFile(
        void* list, char* buffer, uint32_t buffer_size) {
        if (!list) return -1;
        try {
            std::string s = static_cast<TaskList*>(list)->to_string();
            return TaskItem::copy_string(s, buffer, buffer_size);
        } catch (...) {
            return -1;
        }
    }

    TODOLISTCORE_API int TodoListCore_TaskList_FromFile(void* list, const char* data) {
        if (!list || !data) return 0;
        try {
            return static_cast<TaskList*>(list)->from_string(data) ? 1 : 0;
        } catch (...) {
            return 0;
        }
    }
}
