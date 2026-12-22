#include "todoabi.h"
#include <cstring>

namespace {
    struct Counter {
        int value = 0;
    };
}

extern "C" {

    MYCORE_API int TodoListCore_Add(int a, int b) {
        try { return a + b; }
        catch (...) { return -1; }
    }

    MYCORE_API int TodoListCore_StrLen(const char* utf8) {
        try {
            if (!utf8) return -1;
            return static_cast<int>(std::strlen(utf8));
        }
        catch (...) { return -1; }
    }

    MYCORE_API void* TodoListCore_Counter_Create() {
        try { return new Counter(); }
        catch (...) { return nullptr; }
    }

    MYCORE_API void TodoListCore_Counter_Destroy(void* handle) {
        delete static_cast<Counter*>(handle);
    }

    MYCORE_API int TodoListCore_Counter_Increment(void* handle) {
        try {
            auto* c = static_cast<Counter*>(handle);
            return ++c->value;
        }
        catch (...) { return -1; }
    }
}