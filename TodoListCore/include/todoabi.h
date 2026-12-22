#pragma once

#if defined(TODOLISTCORE_EXPORTS)
    #define TODOLISTCORE_API __declspec(dllexport)
#elif defined(MYCORE_STATIC)
    #define TODOLISTCORE_API
#else
    #define TODOLISTCORE_API __declspec(dllimport)
#endif

extern "C" {
    TODOLISTCORE_API int TodoListCore_Add(int a, int b);
    TODOLISTCORE_API int TodoListCore_StrLen(const char* utf8);

    TODOLISTCORE_API void* TodoListCore_Counter_Create();
    TODOLISTCORE_API void TodoListCore_Counter_Destroy(void* handle);
    TODOLISTCORE_API int TodoListCore_Counter_Increment(void* handle);
}