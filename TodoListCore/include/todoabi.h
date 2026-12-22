#pragma once

#if defined(MYCORE_EXPORTS)
    #define MYCORE_API __declspec(dllexport)
#elif defined(MYCORE_STATIC)
    #define MYCORE_API
#else
    #define MYCORE_API __declspec(dllimport)
#endif

extern "C" {
    MYCORE_API int TodoListCore_Add(int a, int b);
    MYCORE_API int TodoListCore_StrLen(const char* utf8);

    MYCORE_API void* TodoListCore_Counter_Create();
    MYCORE_API void TodoListCore_Counter_Destroy(void* handle);
    MYCORE_API int TodoListCore_Counter_Increment(void* handle);
}