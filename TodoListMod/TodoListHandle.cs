using System.Text;

namespace VPet.Plugin.TodoListMod
{
    public sealed class TodoListHandle : IDisposable
    {
        private IntPtr _handle;

        public TodoListHandle()
        {
            _handle = Native.TaskList_Create();
            if (_handle == IntPtr.Zero)
                throw new InvalidOperationException("TodoListCore_TaskList_Create returned null");
        }

        private void EnsureAlive()
        {
            if (_handle == IntPtr.Zero)
                throw new ObjectDisposedException(nameof(TodoListHandle));
        }

        public uint Count
        {
            get
            {
                EnsureAlive();
                return Native.TaskList_Count(_handle);
            }
        }
        public uint NextId
        {
            get
            {
                EnsureAlive();
                return Native.TaskList_NextId(_handle);
            }
        }

        public uint Add(string name)
        {
            EnsureAlive();
            return Native.TaskList_AddTask(_handle, name ?? "");
        }
        public uint Add(string name, string description)
        {
            EnsureAlive();
            return Native.TaskList_AddTaskWithDescription(_handle, name ?? "", description ?? "");
        }

        public bool RemoveById(uint id)
        {
            EnsureAlive();
            return Native.TaskList_RemoveById(_handle, id) != 0;
        }
        public bool SetName(uint id, string name)
        {
            EnsureAlive();
            return Native.TaskList_SetName(_handle, id, name ?? "") != 0;
        }
        public bool SetDescription(uint id, string desc)
        {
            EnsureAlive();
            return Native.TaskList_SetDescription(_handle, id, desc ?? "") != 0;
        }
        public bool SetDone(uint id, bool done)
        {
            EnsureAlive();
            return Native.TaskList_SetDone(_handle, id, done ? 1 : 0) != 0;
        }

        public bool IsExists(uint id)
        {
            EnsureAlive();
            return Native.TaskList_IsExists(_handle, id) != 0;
        }
        public bool IsDone(uint id)
        {
            EnsureAlive();
            return Native.TaskList_IsDone(_handle, id) != 0;
        }
        public uint IdAtPosition(uint index)
        {
            EnsureAlive();
            return Native.TaskList_IdAtPosition(_handle, index);
        }

        public string GetName(uint id)
        {
            EnsureAlive();
            uint len = Native.TaskList_GetNameLen(_handle, id);
            if (len == 0)
                return string.Empty;
            var buf = new byte[len + 1];
            int written = Native.TaskList_GetName(_handle, id, buf, (uint)buf.Length);
            if (written < 0)
                return string.Empty;
            return Encoding.UTF8.GetString(buf, 0, written);
        }

        public string GetDescription(uint id)
        {
            EnsureAlive();
            uint len = Native.TaskList_GetDescriptionLen(_handle, id);
            if (len == 0)
                return string.Empty;
            var buf = new byte[len + 1];
            int written = Native.TaskList_GetDescription(_handle, id, buf, (uint)buf.Length);
            if (written < 0)
                return string.Empty;
            return Encoding.UTF8.GetString(buf, 0, written);
        }

        public List<TodoItemView> GetAllItems()
        {
            EnsureAlive();
            uint n = Native.TaskList_Count(_handle);
            var result = new List<TodoItemView>((int)n);
            for (uint i = 0; i < n; i++)
            {
                uint id = Native.TaskList_IdAtPosition(_handle, i);
                if (id == 0)
                    continue;
                result.Add(new TodoItemView
                {
                    Id = id,
                    Name = GetName(id),
                    Description = GetDescription(id),
                    IsDone = Native.TaskList_IsDone(_handle, id) != 0,
                });
            }
            return result;
        }

        public string Serialize()
        {
            EnsureAlive();
            uint len = Native.TaskList_ToFileLen(_handle);
            var buf = new byte[len + 1];
            int written = Native.TaskList_ToFile(_handle, buf, (uint)buf.Length);
            if (written < 0)
                return string.Empty;
            return Encoding.UTF8.GetString(buf, 0, written);
        }

        public bool Deserialize(string data)
        {
            EnsureAlive();
            return Native.TaskList_FromFile(_handle, data ?? "") != 0;
        }

        public void Dispose()
        {
            if (_handle != IntPtr.Zero)
            {
                Native.TaskList_Destroy(_handle);
                _handle = IntPtr.Zero;
            }
            GC.SuppressFinalize(this);
        }

        ~TodoListHandle()
        {
            if (_handle != IntPtr.Zero)
                Native.TaskList_Destroy(_handle);
        }
    }
}