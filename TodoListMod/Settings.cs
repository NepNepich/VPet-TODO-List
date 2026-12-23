using LinePutScript;

namespace VPet.Plugin.TodoListMod
{
    public class Setting : Line
    {
        public Setting() : base("TodoListMod", "") { }
        public Setting(ILine line) : base(line) { }

        public string TodoListData
        {
            get => GetString("todolist_data", "");
            set => SetString("todolist_data", value);
        }
    }
}