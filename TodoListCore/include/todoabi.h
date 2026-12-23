#ifndef TODOLISTCORE_TODOABI_H
#define TODOLISTCORE_TODOABI_H

#include <cstdint>

#if defined(_WIN32)
    #if defined(TODOLISTCORE_EXPORTS)
        #define TODOLISTCORE_API __declspec(dllexport)
    #elif defined(TODOLISTCORE_STATIC)
        #define TODOLISTCORE_API
    #else
        #define TODOLISTCORE_API __declspec(dllimport)
    #endif
#else
    #if defined(__GNUC__) || defined(__clang__)
        #define TODOLISTCORE_API __attribute__((visibility("default")))
    #else
        #define TODOLISTCORE_API
    #endif
#endif

extern "C" {

    TODOLISTCORE_API void* TodoListCore_TaskList_Create();
    TODOLISTCORE_API void  TodoListCore_TaskList_Destroy(void* list);

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_AddTask(
        void* list,
        const char* name);

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_AddTaskWithDescription(
        void* list,
        const char* name,
        const char* description);

    TODOLISTCORE_API int TodoListCore_TaskList_RemoveById(
        void* list,
        uint32_t id);

    TODOLISTCORE_API int TodoListCore_TaskList_SetName(
        void* list,
        uint32_t id,
        const char* new_name);

    TODOLISTCORE_API int TodoListCore_TaskList_SetDescription(
        void* list,
        uint32_t id,
        const char* new_description);

    TODOLISTCORE_API int TodoListCore_TaskList_SetDone(
        void* list,
        uint32_t id,
        int done);

    TODOLISTCORE_API uint32_t TodoListCore_TaskList_Count(void* list);
    TODOLISTCORE_API uint32_t TodoListCore_TaskList_IdAtPosition(void* list, uint32_t index);
    TODOLISTCORE_API int      TodoListCore_TaskList_IsExists(void* list, uint32_t id);
    TODOLISTCORE_API uint32_t TodoListCore_TaskList_NextId(void* list);
    TODOLISTCORE_API int      TodoListCore_TaskList_IsDone(void* list, uint32_t id);
    TODOLISTCORE_API uint32_t TodoListCore_TaskList_GetNameLen(void* list, uint32_t id);
    TODOLISTCORE_API int      TodoListCore_TaskList_GetName(void* list, uint32_t id, char* buffer, uint32_t buffer_size);
    TODOLISTCORE_API uint32_t TodoListCore_TaskList_GetDescriptionLen(void* list, uint32_t id);
    TODOLISTCORE_API int      TodoListCore_TaskList_GetDescription(void* list, uint32_t id, char* buffer, uint32_t buffer_size);
    TODOLISTCORE_API uint32_t TodoListCore_TaskList_ToFileLen(void* list);
    TODOLISTCORE_API int      TodoListCore_TaskList_ToFile(void* list, char* buffer, uint32_t buffer_size);
    TODOLISTCORE_API int      TodoListCore_TaskList_FromFile(void* list, const char* data);
}

#endif // TODOLISTCORE_TODOABI_H
