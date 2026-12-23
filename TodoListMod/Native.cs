using System.IO;
using System.Runtime.InteropServices;

namespace VPet.Plugin.TodoListMod
{
    internal static class Native
    {
        private const string Dll = "TodoListCore.dll";

        static Native()
        {
            NativeLibrary.SetDllImportResolver(typeof(Native).Assembly, (name, asm, _) =>
            {
                if (name != Dll) return IntPtr.Zero;

                var pluginDir = Path.GetDirectoryName(asm.Location);
                if (string.IsNullOrEmpty(pluginDir)) return IntPtr.Zero;

                var libPath = Path.Combine(pluginDir, "lib", Dll);
                if (File.Exists(libPath))
                    return NativeLibrary.Load(libPath);

                return IntPtr.Zero;
            });
        }

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_Create")]
        public static extern IntPtr TaskList_Create();

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_Destroy")]
        public static extern void TaskList_Destroy(IntPtr list);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_AddTask")]
        public static extern uint TaskList_AddTask(IntPtr list,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string name);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_AddTaskWithDescription")]
        public static extern uint TaskList_AddTaskWithDescription(IntPtr list,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string name,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string description);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_RemoveById")]
        public static extern int TaskList_RemoveById(IntPtr list, uint id);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_SetName")]
        public static extern int TaskList_SetName(IntPtr list, uint id,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string newName);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_SetDescription")]
        public static extern int TaskList_SetDescription(IntPtr list, uint id,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string newDescription);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_SetDone")]
        public static extern int TaskList_SetDone(IntPtr list, uint id, int done);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_Count")]
        public static extern uint TaskList_Count(IntPtr list);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_IdAtPosition")]
        public static extern uint TaskList_IdAtPosition(IntPtr list, uint index);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_IsExists")]
        public static extern int TaskList_IsExists(IntPtr list, uint id);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_NextId")]
        public static extern uint TaskList_NextId(IntPtr list);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_IsDone")]
        public static extern int TaskList_IsDone(IntPtr list, uint id);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_GetNameLen")]
        public static extern uint TaskList_GetNameLen(IntPtr list, uint id);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_GetName")]
        public static extern int TaskList_GetName(IntPtr list, uint id, byte[] buffer, uint bufferSize);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_GetDescriptionLen")]
        public static extern uint TaskList_GetDescriptionLen(IntPtr list, uint id);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_GetDescription")]
        public static extern int TaskList_GetDescription(IntPtr list, uint id, byte[] buffer, uint bufferSize);



        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_ToFileLen")]
        public static extern uint TaskList_ToFileLen(IntPtr list);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_ToFile")]
        public static extern int TaskList_ToFile(IntPtr list, byte[] buffer, uint bufferSize);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_TaskList_FromFile")]
        public static extern int TaskList_FromFile(IntPtr list,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string data);
    }
}