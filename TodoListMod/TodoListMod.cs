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
            // 1) Сначала создаём меню — оно точно появится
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

            // 2) Настройки
            Set = new Setting(MW.Set["TodoListMod"]);
            MW.Set["TodoListMod"] = Set;

            // 3) Нативка — в try/catch, чтобы увидеть ошибку
            try
            {
                TodoList = new TodoListHandle();
                if (!string.IsNullOrEmpty(Set.TodoListData))
                {
                    TodoList.Deserialize(Set.TodoListData);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show(
                    $"TodoListCore init failed:\n{ex.GetType().Name}\n{ex.Message}",
                    "TodoListMod");
                TodoList = null; // чтобы окно потом не упало
            }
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