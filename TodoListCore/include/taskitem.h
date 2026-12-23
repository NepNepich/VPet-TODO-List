#ifndef TASKITEM_H
#define TASKITEM_H

#include <cstddef>
#include <cstdint>
#include <string>

inline constexpr std::size_t TASKITEM_MAX_NAME_LENGTH = 256;
inline constexpr std::size_t TASKITEM_MAX_DESCRIPTION_LENGTH = 1024;

namespace Todolist {
    class TaskItem {
    public:
        TaskItem(uint32_t id, std::string name);
        TaskItem(uint32_t id, std::string name, std::string description);

        uint32_t id() const;
        const std::string& name() const;
        const std::string& description() const;
        bool is_done() const;

        void set_name(std::string new_name);
        void set_description(std::string new_description);
        void set_done();
        void set_not_done();

        static int copy_string(const std::string& str, char* buffer, uint32_t buffer_size);

    private:
        uint32_t _id;
        std::string _name;
        std::string _description;
        bool _is_done = false;

        static std::string truncate(std::string str, std::size_t max);
    };
}
#endif // TASKITEM_H
