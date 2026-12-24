# VPet TodoList Mod

A todo list plugin for **VPet Simulator** with a C++ core and a C# WPF front-end,
connected via P/Invoke through a plain C ABI.

## Dependencies

Requires (cpp core): CMake >= 3.14, C++17 compiler 

Requires (csharp mod): .NET 8 SDK and VC Redist 2022.

## Build
**Windows (MSVC, x64):**

```powershell
cd TodoListCore
cmake -S . -B build -A x64
cmake --build build --config Release
```
Produces "TodoListCore/build/bin/Release/TodoListCore.dll" 
and ./Release/TodoListTests.exe. Launch the tests, must print "ALL OK"

```powershell
cd TodoListMod
dotnet build
```
Produces "TodoListMod/bin/Debug/net8,0-windows/TodoListMod.dll".

### Deploy into VPet

Copy mod file to the mod folder, create lib/ folder, and copy core file there like this:
```
VPet/mods/TodoListMod/
    lib/TodoListCore.dll
    TodoListMod.dll
```

Launch VPet -> toolbar -> **DIY** -> **TodoListMod** -> **Open**.

## Save data format

```
next_id=4
1|0|Buy milk|not forget the discount
2|1|Call mom|
3|0|Read a book|chapters 3-5
```

## Testing

TodoListCore/main.cpp is the entire test suite

Expected output:
```
=== SUMMARY ===
passed: <N>
failed: 0

ALL OK
```
