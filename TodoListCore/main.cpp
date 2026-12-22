#include "todoabi.h"
#include <cstdio>
#include <conio.h>

int main() {
    int ok = 1;

    int s = TodoListCore_Add(2, 3);
    std::printf("TodoListCore_Add(2, 3) = %d\n", s);
    if (s != 5) ok = 0;

    // UTF-8 байты для "привет" 
    const char* cyr = "\xD0\xBF\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82";
    int len = TodoListCore_StrLen(cyr);
    std::printf("TodoListCore_StrLen(\"привет\") = %d bytes\n", len);
    if (len != 12) ok = 0;

    void* h = TodoListCore_Counter_Create();
    int a = TodoListCore_Counter_Increment(h);
    int b = TodoListCore_Counter_Increment(h);
    int c = TodoListCore_Counter_Increment(h);
    std::printf("Counter inc: %d, %d, %d\n", a, b, c);
    if (a != 1 || b != 2 || c != 3) ok = 0;
    TodoListCore_Counter_Destroy(h);

    std::printf(ok ? "ALL OK\n" : "FAILED\n");
    getch();
    return ok ? 0 : 1;
}