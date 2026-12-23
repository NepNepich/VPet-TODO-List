namespace VPet.Plugin.TodoListMod
{
    public sealed class TodoItemView
    {
        public uint Id { get; init; }
        public string Name { get; init; } = "";
        public string Description { get; init; } = "";
        public bool IsDone { get; init; }
    }
}