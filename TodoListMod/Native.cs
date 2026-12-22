using System;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;

namespace VPet.Plugin.TodoListMod
{
    internal static class Native
    {
        private const string Dll = "TodoListMod.dll";

        static Native()
        {
            NativeLibrary.SetDllImportResolver(typeof(Native).Assembly, (name, asm, _) =>
            {
                if (name != Dll)
                    return IntPtr.Zero;

                var dir = Path.GetDirectoryName(asm.Location);
                if (string.IsNullOrEmpty(dir))
                    return IntPtr.Zero;

                var path = Path.Combine(dir, Dll);

                return File.Exists(path) ? NativeLibrary.Load(path) : IntPtr.Zero;
            });
        }

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_Add")]
        public static extern int Add(int a, int b);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_StrLen")]
        public static extern int StrLen([MarshalAs(UnmanagedType.LPUTF8Str)] string text);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_Counter_Create")]
        public static extern IntPtr Counter_Create();

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_Counter_Destroy")]
        public static extern void Counter_Destroy(IntPtr handle);

        [DllImport(Dll, CallingConvention = CallingConvention.Cdecl, EntryPoint = "TodoListCore_Counter_Increment")]
        public static extern int Counter_Increment(IntPtr handle);
    }
}