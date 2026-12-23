#include "tasklist.h"
#include "taskitem.h"
#include "todoabi.h"

#include <cstdio>
#include <string>
#include <iostream>

using namespace Todolist;

// --- Мини-фреймворк: считаем пройденные/проваленные проверки ---

static int g_passed = 0;
static int g_failed = 0;

static void check(bool condition, const char* what) {
    if (condition) {
        ++g_passed;
        std::printf("  [OK]   %s\n", what);
    } else {
        ++g_failed;
        std::printf("  [FAIL] %s\n", what);
    }
}

static void section(const char* name) {
    std::printf("\n=== %s ===\n", name);
}

// --- Тесты ---

static void test_empty_list() {
    section("empty list");
    TaskList list;

    check(list.count() == 0, "count() == 0 on new list");
    check(!list.is_exists(1), "is_exists(1) == false on new list");
    check(list.find_by_id(1) == nullptr, "find_by_id(1) == nullptr");
    check(list.id_at_position(0) == 0, "id_at_position(0) == 0 (out of range)");
    check(list.id_at_position(999) == 0, "id_at_position(999) == 0 (out of range)");
}

static void test_add_task() {
    section("add_task");

    TaskList list;

    uint32_t id1 = list.add_task("first");
    check(id1 == 1, "first add_task returns id 1");
    check(list.count() == 1, "count() == 1 after first add");

    uint32_t id2 = list.add_task("second", "second desc");
    check(id2 == 2, "second add_task returns id 2");
    check(list.count() == 2, "count() == 2 after second add");

    uint32_t id3 = list.add_task("third");
    check(id3 == 3, "third add_task returns id 3");
    check(list.count() == 3, "count() == 3 after third add");

    // проверяем содержимое через find_by_id
    const TaskItem* t1 = list.find_by_id(id1);
    check(t1 != nullptr, "find_by_id(1) != nullptr");
    check(t1->id() == 1, "t1->id() == 1");
    check(t1->name() == "first", "t1->name() == \"first\"");
    check(t1->description() == "Nopahhh", "t1->description() == \"Nopahhh\" (placeholder for 1-arg add)");
    check(!t1->is_done(), "t1->is_done() == false (default)");

    const TaskItem* t2 = list.find_by_id(id2);
    check(t2 != nullptr, "find_by_id(2) != nullptr");
    check(t2->name() == "second", "t2->name() == \"second\"");
    check(t2->description() == "second desc", "t2->description() == \"second desc\"");

    const TaskItem* t3 = list.find_by_id(id3);
    check(t3 != nullptr, "find_by_id(3) != nullptr");
    check(t3->name() == "third", "t3->name() == \"third\"");
    check(t3->description() == "Nopahhh", "t3->description() == \"Nopahhh\"");
}

static void test_id_at_position() {
    section("id_at_position");

    TaskList list;
    uint32_t a = list.add_task("A");
    uint32_t b = list.add_task("B");
    uint32_t c = list.add_task("C");

    check(list.id_at_position(0) == a, "id_at_position(0) == first id");
    check(list.id_at_position(1) == b, "id_at_position(1) == second id");
    check(list.id_at_position(2) == c, "id_at_position(2) == third id");
    check(list.id_at_position(3) == 0, "id_at_position(3) == 0 (out of range)");
    check(list.id_at_position(100) == 0, "id_at_position(100) == 0 (out of range)");
}

static void test_find_by_id() {
    section("find_by_id");

    TaskList list;
    list.add_task("A");
    list.add_task("B");

    check(list.find_by_id(1) != nullptr, "find_by_id(1) found");
    check(list.find_by_id(2) != nullptr, "find_by_id(2) found");
    check(list.find_by_id(3) == nullptr, "find_by_id(3) not found");
    check(list.find_by_id(0) == nullptr, "find_by_id(0) not found (0 is invalid id)");
    check(list.find_by_id(999) == nullptr, "find_by_id(999) not found");
}

static void test_set_name() {
    section("set_name");

    TaskList list;
    uint32_t id = list.add_task("old name");

    check(list.set_name(id, "new name"), "set_name on existing id returns true");
    check(list.find_by_id(id)->name() == "new name", "name changed to \"new name\"");

    check(!list.set_name(999, "x"), "set_name on missing id returns false");
    check(!list.set_name(0, "x"), "set_name(0) returns false (0 is invalid id)");

    // существующие задачи не пострадали
    check(list.count() == 1, "count unchanged after failed set_name");
}

static void test_set_description() {
    section("set_description");

    TaskList list;
    uint32_t id = list.add_task("task");

    check(list.set_description(id, "new desc"), "set_description on existing id returns true");
    check(list.find_by_id(id)->description() == "new desc", "description changed");
    check(list.find_by_id(id)->name() == "task", "name unchanged");

    check(!list.set_description(999, "x"), "set_description on missing id returns false");
}

static void test_done_toggle() {
    section("set_done / set_not_done");

    TaskList list;
    uint32_t id = list.add_task("task");

    check(!list.find_by_id(id)->is_done(), "initially not done");

    check(list.set_done(id), "set_done returns true");
    check(list.find_by_id(id)->is_done(), "is_done() == true after set_done");

    check(list.set_not_done(id), "set_not_done returns true");
    check(!list.find_by_id(id)->is_done(), "is_done() == false after set_not_done");

    // идемпотентность (повторный set_done не должен ломать)
    check(list.set_done(id), "set_done again returns true");
    check(list.set_done(id), "set_done again returns true");
    check(list.find_by_id(id)->is_done(), "still done");

    // несуществующий id
    check(!list.set_done(999), "set_done on missing id returns false");
    check(!list.set_not_done(999), "set_not_done on missing id returns false");
}

static void test_remove_by_id() {
    section("remove_by_id");

    TaskList list;
    uint32_t a = list.add_task("A");
    uint32_t b = list.add_task("B");
    uint32_t c = list.add_task("C");

    check(list.remove_by_id(b), "remove middle returns true");
    check(list.count() == 2, "count is 2 after remove");
    check(!list.is_exists(b), "removed id no longer exists");
    check(list.is_exists(a), "first id still exists");
    check(list.is_exists(c), "third id still exists");

    check(list.id_at_position(0) == a, "position 0 is still first id");
    check(list.id_at_position(1) == c, "position 1 is now third id (shifted)");

    check(!list.remove_by_id(b), "remove already removed id returns false");
    check(!list.remove_by_id(999), "remove non-existent id returns false");

    // удаление не уменьшает _next_id — новый id продолжают с 4
    uint32_t d = list.add_task("D");
    check(d == 4, "next add_task gets id 4 (next_id did not decrease after remove)");
}

static void test_remove_ends() {
    section("remove from ends");

    TaskList list;
    uint32_t a = list.add_task("A");
    uint32_t b = list.add_task("B");
    uint32_t c = list.add_task("C");

    check(list.remove_by_id(a), "remove first returns true");
    check(list.count() == 2, "count is 2");
    check(list.id_at_position(0) == b, "first element now b");
    check(list.id_at_position(1) == c, "second element now c");

    check(list.remove_by_id(c), "remove last returns true");
    check(list.count() == 1, "count is 1");
    check(list.id_at_position(0) == b, "only b remains");

    check(list.remove_by_id(b), "remove last one returns true");
    check(list.count() == 0, "count is 0");
    check(list.id_at_position(0) == 0, "id_at_position(0) == 0 on empty");
}

static void test_is_exists() {
    section("is_exists");

    TaskList list;
    uint32_t a = list.add_task("A");
    uint32_t b = list.add_task("B");

    check(list.is_exists(a), "is_exists(a) == true");
    check(list.is_exists(b), "is_exists(b) == true");
    check(!list.is_exists(3), "is_exists(3) == false");
    check(!list.is_exists(0), "is_exists(0) == false (0 is invalid id)");
    check(!list.is_exists(999), "is_exists(999) == false");

    list.remove_by_id(a);
    check(!list.is_exists(a), "is_exists(a) == false after remove");
}

static void test_truncate_via_tasklist() {
    section("truncate via add_task / set_name");

    TaskList list;

    // имя длиннее лимита
    std::string long_name(TASKITEM_MAX_NAME_LENGTH + 50, 'a');
    uint32_t id = list.add_task(long_name);
    check(list.find_by_id(id)->name().size() == TASKITEM_MAX_NAME_LENGTH,
          "name truncated to TASKITEM_MAX_NAME_LENGTH on add_task");

    // описание длиннее лимита
    std::string long_desc(TASKITEM_MAX_DESCRIPTION_LENGTH + 50, 'b');
    uint32_t id2 = list.add_task("short", long_desc);
    check(list.find_by_id(id2)->description().size() == TASKITEM_MAX_DESCRIPTION_LENGTH,
          "description truncated to TASKITEM_MAX_DESCRIPTION_LENGTH on add_task");

    // set_name / set_description тоже применяют truncate
    list.set_name(id2, long_name);
    check(list.find_by_id(id2)->name().size() == TASKITEM_MAX_NAME_LENGTH,
          "name truncated on set_name");

    list.set_description(id2, long_desc);
    check(list.find_by_id(id2)->description().size() == TASKITEM_MAX_DESCRIPTION_LENGTH,
          "description truncated on set_description");
}

static void test_utf8_content() {
    section("utf8 content");

    TaskList list;
    // "привет" в UTF-8 — 12 байт
    uint32_t id = list.add_task("привет", "описание");

    const TaskItem* t = list.find_by_id(id);
    check(t->name() == "привет", "utf-8 name survives");
    check(t->description() == "описание", "utf-8 description survives");
    check(t->name().size() == 12, "utf-8 \"привет\" is 12 bytes");
}

static void test_next_id_and_item_at() {
    section("next_id / item_at_position");

    TaskList l;
    check(l.next_id() == 1, "new list: next_id() == 1");
    check(l.item_at_position(0) == nullptr, "new list: item_at_position(0) == nullptr");

    uint32_t a = l.add_task("a");
    check(l.next_id() == 2, "after add: next_id() == 2");
    check(l.item_at_position(0) != nullptr, "item_at_position(0) not null");
    check(l.item_at_position(0)->id() == a, "item_at_position(0)->id() == a");
    check(l.item_at_position(1) == nullptr, "item_at_position(1) == nullptr (out of range)");
    check(l.item_at_position(999) == nullptr, "item_at_position(999) == nullptr");

    l.add_task("b");
    check(l.next_id() == 3, "after second add: next_id() == 3");
    check(l.item_at_position(1)->name() == "b", "item_at_position(1)->name() == \"b\"");
}

static void test_roundtrip_empty() {
    section("serialize: empty list round-trip");

    TaskList a;
    std::string s = a.to_string();
    check(s == "next_id=1\n", "empty list to_string == \"next_id=1\\n\"");

    TaskList b;
    check(b.from_string(s), "from_string == true");
    check(b.count() == 0, "loaded empty");
    check(b.next_id() == 1, "next_id == 1");
    uint32_t id = b.add_task("first");
    check(id == 1, "next add gives id 1");
}

static void test_roundtrip_basic() {
    section("serialize: basic round-trip");

    TaskList a;
    uint32_t id1 = a.add_task("first");
    uint32_t id2 = a.add_task("second", "second desc");
    a.set_done(id2);

    std::string s = a.to_string();

    TaskList b;
    check(b.from_string(s), "from_string == true");
    check(b.count() == 2, "count == 2");
    check(b.id_at_position(0) == id1, "first id preserved");
    check(b.id_at_position(1) == id2, "second id preserved");
    check(b.find_by_id(id1)->name() == "first", "first name");
    check(b.find_by_id(id1)->description() == "Nopahhh", "first desc (placeholder)");
    check(!b.find_by_id(id1)->is_done(), "first not done");
    check(b.find_by_id(id2)->name() == "second", "second name");
    check(b.find_by_id(id2)->description() == "second desc", "second desc");
    check(b.find_by_id(id2)->is_done(), "second done");
}

static void test_roundtrip_gap() {
    section("serialize: next_id preserved across gaps");

    TaskList a;
    uint32_t id1 = a.add_task("first");
    uint32_t id2 = a.add_task("second");
    uint32_t id3 = a.add_task("third");
    a.remove_by_id(id2);

    std::string s = a.to_string();

    TaskList b;
    check(b.from_string(s), "from_string == true");
    check(b.count() == 2, "2 tasks");
    check(b.is_exists(id1), "id1 exists");
    check(b.is_exists(id3), "id3 exists");
    check(!b.is_exists(id2), "id2 does not exist");
    uint32_t id4 = b.add_task("fourth");
    check(id4 == 4, "next add gives id 4 (next_id preserved)");
}

static void test_roundtrip_escape() {
    section("serialize: escape special chars");

    TaskList a;
    uint32_t id1 = a.add_task("name|with|pipes");
    uint32_t id2 = a.add_task("name\\with\\backslashes");
    uint32_t id3 = a.add_task("multi\nline", "desc\r\nwith\r\ncrlf");

    std::string s = a.to_string();

    TaskList b;
    check(b.from_string(s), "from_string == true");
    check(b.count() == 3, "3 tasks");
    check(b.find_by_id(id1)->name() == "name|with|pipes", "pipes preserved");
    check(b.find_by_id(id2)->name() == "name\\with\\backslashes", "backslashes preserved");
    check(b.find_by_id(id3)->name() == "multi\nline", "newline preserved");
    check(b.find_by_id(id3)->description() == "desc\r\nwith\r\ncrlf", "CRLF preserved");
}

static void test_roundtrip_utf8() {
    section("serialize: utf-8 round-trip");

    TaskList a;
    uint32_t id = a.add_task("привет", "описание задачи");

    std::string s = a.to_string();

    TaskList b;
    check(b.from_string(s), "from_string == true");
    check(b.find_by_id(id)->name() == "привет", "utf-8 name");
    check(b.find_by_id(id)->description() == "описание задачи", "utf-8 desc");
}

static void test_from_string_autocorrect() {
    section("from_string: autocorrect next_id");

    TaskList l;
    check(l.from_string("next_id=2\n5|0|task|desc\n"), "from_string == true");
    check(l.count() == 1, "1 task");
    check(l.find_by_id(5) != nullptr, "task id=5 loaded");
    uint32_t id = l.add_task("new");
    check(id == 6, "next add gives id 6 (autocorrect from 2 to 6)");
}

static void test_from_string_errors() {
    section("from_string: errors leave state unchanged");

    auto make_existing = []() {
        TaskList l;
        l.add_task("existing");
        return l;
    };

    // пустой ввод — не ошибка
    { TaskList l; check(l.from_string(""),            "empty → true");           check(l.count() == 0, "empty list"); }
    { TaskList l; check(l.from_string("\n\n"),        "newlines only → true");   check(l.count() == 0, "empty list"); }
    { TaskList l; check(l.from_string("next_id=5\n"), "next_id only → true");    check(l.count() == 0, "no tasks"); }

    // ошибки — состояние не меняется
    { TaskList l = make_existing();
        check(!l.from_string("garbage"), "garbage → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=0\n"), "next_id=0 → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=3\n1|0|a|b\n1|0|c|d\n"), "duplicate id → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=2\n1|2|name|desc\n"), "done=2 → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=2\n1|0|name\n"),      "3 fields → false");
        check(!l.from_string("next_id=2\n1|0|a|b|c\n"),     "5 fields → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=2\n1|0|na\\xme|desc\n"), "unknown escape → false");
        check(l.count() == 1, "state unchanged"); }

    { TaskList l = make_existing();
        check(!l.from_string("next_id=2\n1|0|name|desc\\\n"), "trailing backslash → false");
        check(l.count() == 1, "state unchanged"); }
}

// --- ABI tests ---

static void test_abi_lifecycle() {
    section("ABI: lifecycle");

    void* list = TodoListCore_TaskList_Create();
    check(list != nullptr, "Create returns non-null");
    check(TodoListCore_TaskList_Count(list) == 0, "new list: Count == 0");
    check(TodoListCore_TaskList_NextId(list) == 1, "new list: NextId == 1");
    TodoListCore_TaskList_Destroy(list);

    // null safety
    check(TodoListCore_TaskList_Count(nullptr) == 0, "null list: Count == 0");
    check(TodoListCore_TaskList_RemoveById(nullptr, 1) == 0, "null list: RemoveById == 0");
    check(TodoListCore_TaskList_IsExists(nullptr, 1) == 0, "null list: IsExists == 0");
    TodoListCore_TaskList_Destroy(nullptr); // should not crash
}

static void test_abi_add_and_query() {
    section("ABI: add and query");

    void* list = TodoListCore_TaskList_Create();

    uint32_t id1 = TodoListCore_TaskList_AddTask(list, "first");
    check(id1 == 1, "first AddTask → id 1");
    check(TodoListCore_TaskList_Count(list) == 1, "Count == 1");
    check(TodoListCore_TaskList_IdAtPosition(list, 0) == 1, "IdAtPosition(0) == 1");
    check(TodoListCore_TaskList_IsExists(list, 1) == 1, "IsExists(1) == 1");
    check(TodoListCore_TaskList_IsExists(list, 999) == 0, "IsExists(999) == 0");

    uint32_t id2 = TodoListCore_TaskList_AddTaskWithDescription(list, "second", "desc");
    check(id2 == 2, "AddTaskWithDescription → id 2");
    check(TodoListCore_TaskList_Count(list) == 2, "Count == 2");

    uint32_t id3 = TodoListCore_TaskList_AddTask(list, nullptr);
    check(id3 == 3, "AddTask(nullptr name) → id 3");
    check(TodoListCore_TaskList_IsExists(list, 3) == 1, "id 3 exists");

    TodoListCore_TaskList_Destroy(list);
}

static void test_abi_strings() {
    section("ABI: string access");

    void* list = TodoListCore_TaskList_Create();
    uint32_t id = TodoListCore_TaskList_AddTaskWithDescription(list, "привет", "описание");

    uint32_t len = TodoListCore_TaskList_GetNameLen(list, id);
    check(len == 12, "GetNameLen == 12 (utf-8 bytes)");

    char buf[256];
    int written = TodoListCore_TaskList_GetName(list, id, buf, sizeof(buf));
    check(written == 12, "GetName returns 12");
    check(std::string(buf, written) == "привет", "GetName content");

    char small[4];
    int too_small = TodoListCore_TaskList_GetName(list, id, small, sizeof(small));
    check(too_small == -1, "GetName with small buffer → -1");

    int null_buf = TodoListCore_TaskList_GetName(list, id, nullptr, 0);
    check(null_buf == -1, "GetName with null buffer → -1");

    int not_found = TodoListCore_TaskList_GetName(list, 999, buf, sizeof(buf));
    check(not_found == -1, "GetName for missing id → -1");
    check(TodoListCore_TaskList_GetNameLen(list, 999) == 0, "GetNameLen for missing id → 0");

    TodoListCore_TaskList_Destroy(list);
}

static void test_abi_modify() {
    section("ABI: modify");

    void* list = TodoListCore_TaskList_Create();
    uint32_t id = TodoListCore_TaskList_AddTask(list, "old");

    check(TodoListCore_TaskList_SetName(list, id, "new") == 1, "SetName → 1");
    char buf[256];
    TodoListCore_TaskList_GetName(list, id, buf, sizeof(buf));
    check(std::string(buf) == "new", "name changed");

    check(TodoListCore_TaskList_SetDescription(list, id, "new desc") == 1, "SetDescription → 1");
    TodoListCore_TaskList_GetDescription(list, id, buf, sizeof(buf));
    check(std::string(buf) == "new desc", "description changed");

    check(TodoListCore_TaskList_IsDone(list, id) == 0, "IsDone initially 0");
    check(TodoListCore_TaskList_SetDone(list, id, 1) == 1, "SetDone(1) → 1");
    check(TodoListCore_TaskList_IsDone(list, id) == 1, "IsDone now 1");
    check(TodoListCore_TaskList_SetDone(list, id, 0) == 1, "SetDone(0) → 1");
    check(TodoListCore_TaskList_IsDone(list, id) == 0, "IsDone back to 0");

    check(TodoListCore_TaskList_SetName(list, 999, "x") == 0, "SetName missing → 0");
    check(TodoListCore_TaskList_SetDone(list, 999, 1) == 0, "SetDone missing → 0");

    TodoListCore_TaskList_Destroy(list);
}

static void test_abi_remove() {
    section("ABI: remove");

    void* list = TodoListCore_TaskList_Create();
    uint32_t a = TodoListCore_TaskList_AddTask(list, "a");
    uint32_t b = TodoListCore_TaskList_AddTask(list, "b");
    uint32_t c = TodoListCore_TaskList_AddTask(list, "c");

    check(TodoListCore_TaskList_RemoveById(list, b) == 1, "remove middle → 1");
    check(TodoListCore_TaskList_Count(list) == 2, "Count == 2");
    check(TodoListCore_TaskList_IsExists(list, b) == 0, "b gone");
    check(TodoListCore_TaskList_IsExists(list, a) == 1, "a still there");
    check(TodoListCore_TaskList_IsExists(list, c) == 1, "c still there");

    TodoListCore_TaskList_Destroy(list);
}

static void test_abi_serialize() {
    section("ABI: serialize round-trip");

    void* list1 = TodoListCore_TaskList_Create();
    uint32_t id1 = TodoListCore_TaskList_AddTask(list1, "first");
    uint32_t id2 = TodoListCore_TaskList_AddTaskWithDescription(list1, "second", "desc");
    TodoListCore_TaskList_SetDone(list1, id2, 1);

    uint32_t len = TodoListCore_TaskList_ToFileLen(list1);
    check(len > 0, "ToFileLen > 0");

    char* buf = new char[len + 1];
    int written = TodoListCore_TaskList_ToFile(list1, buf, len + 1);
    check(written == static_cast<int>(len), "ToFile written == len");

    std::string serialized(buf, static_cast<std::size_t>(written));
    check(serialized.find("next_id=3") != std::string::npos, "serialized has next_id=3");
    check(serialized.find("1|0|first|") != std::string::npos, "serialized has first");
    check(serialized.find("2|1|second|desc") != std::string::npos, "serialized has second done");
    delete[] buf;

    TodoListCore_TaskList_Destroy(list1);

    void* list2 = TodoListCore_TaskList_Create();
    check(TodoListCore_TaskList_FromFile(list2, serialized.c_str()) == 1, "FromFile → 1");
    check(TodoListCore_TaskList_Count(list2) == 2, "loaded 2 tasks");
    check(TodoListCore_TaskList_IsExists(list2, id1) == 1, "id1 exists");
    check(TodoListCore_TaskList_IsExists(list2, id2) == 1, "id2 exists");
    check(TodoListCore_TaskList_IsDone(list2, id2) == 1, "id2 done");
    check(TodoListCore_TaskList_NextId(list2) == 3, "next_id == 3");
    TodoListCore_TaskList_Destroy(list2);

    void* list3 = TodoListCore_TaskList_Create();
    check(TodoListCore_TaskList_FromFile(list3, "garbage") == 0, "FromFile garbage → 0");
    check(TodoListCore_TaskList_FromFile(list3, nullptr) == 0, "FromFile null → 0");
    check(TodoListCore_TaskList_FromFile(list3, "") == 1, "FromFile empty string → 1");
    check(TodoListCore_TaskList_Count(list3) == 0, "empty string → empty list");
    TodoListCore_TaskList_Destroy(list3);
}
// --- main ---

int main() {
    std::printf("TaskList test suite\n");

    test_empty_list();
    test_add_task();
    test_id_at_position();
    test_find_by_id();
    test_set_name();
    test_set_description();
    test_done_toggle();
    test_remove_by_id();
    test_remove_ends();
    test_is_exists();
    test_truncate_via_tasklist();
    test_utf8_content();
    test_next_id_and_item_at();
    test_roundtrip_empty();
    test_roundtrip_basic();
    test_roundtrip_gap();
    test_roundtrip_escape();
    test_roundtrip_utf8();
    test_from_string_autocorrect();
    test_from_string_errors();
    test_abi_lifecycle();
    test_abi_add_and_query();
    test_abi_strings();
    test_abi_modify();
    test_abi_remove();
    test_abi_serialize();

    std::printf("\n=== SUMMARY ===\n");
    std::printf("passed: %d\n", g_passed);
    std::printf("failed: %d\n", g_failed);

    if (g_failed == 0) {
        std::printf("\nALL OK\n");
        std::cin.get();
        return 0;
    } else {
        std::printf("\nFAILED\n");
        std::cin.get();
        return 1;
    }
}
