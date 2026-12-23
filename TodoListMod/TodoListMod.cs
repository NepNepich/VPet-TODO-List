using System.Windows;
using System.Windows.Controls;
using VPet_Simulator.Windows.Interface;

namespace VPet.Plugin.TodoListMod
{
    public class TodoListMod : MainPlugin
    {
        MenuItem DIYMenuItem;
        public Setting Set;
        public TodoListHandle TodoList;
        public winTest winTest;

        public TodoListMod(IMainWindow mainwin) : base(mainwin) { }

        public override string PluginName => "TodoListMod";

        public override void LoadPlugin()
        {
            Set = new Setting(MW.Set["TodoListMod"]);
            MW.Set["TodoListMod"] = Set;
            TodoList = new TodoListHandle();
            if (!string.IsNullOrEmpty(Set.TodoListData))
                TodoList.Deserialize(Set.TodoListData);

            DIYMenuItem = new MenuItem()
            {
                Header = "TodoListMod",
                HorizontalContentAlignment = HorizontalAlignment.Center,
                Visibility = Visibility.Visible
            };

            var mi = new MenuItem()
            {
                Header = "Open",
                HorizontalContentAlignment = HorizontalAlignment.Center,
            };

            mi.Click += (s, e) => Setting();
            DIYMenuItem.Items.Add(mi);
        }

        public override void Setting()
        {
            if (winTest == null)
            {
                winTest = new winTest(this);
                winTest.Show();
            }
            else
                winTest.Topmost = true;

        }

        public override void LoadDIY()
        {
            MW.Main.ToolBar.MenuDIY.Items.Add(DIYMenuItem);
        }

        public void SaveList()
        {
            if (TodoList != null && Set != null)
                Set.TodoListData = TodoList.Serialize();

        }

        public override void EndGame()
        {
            SaveList();
            TodoList?.Dispose();
            TodoList = null;
            base.EndGame();
        }
    }
}