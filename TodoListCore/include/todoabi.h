#pragma once

#if defined(_WIN32) || defined(__CYGWIN__)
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
    TODOLISTCORE_API int TodoListCore_Add(int a, int b);
    TODOLISTCORE_API int TodoListCore_StrLen(const char* utf8);
    TODOLISTCORE_API void* TodoListCore_Counter_Create();
    TODOLISTCORE_API void TodoListCore_Counter_Destroy(void* handle);
    TODOLISTCORE_API int TodoListCore_Counter_Increment(void* handle);
}
