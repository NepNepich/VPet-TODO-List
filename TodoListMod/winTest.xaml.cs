using System.Windows;
using System.Windows.Controls;
using VPet_Simulator.Windows.Interface;

namespace VPet.Plugin.TodoListMod
{
    public partial class winTest : Window
    {
        private readonly TodoListMod _plugin;
        private string _filter = "all";

        public winTest(TodoListMod plugin)
        {
            InitializeComponent();
            _plugin = plugin;
            RefreshList();
        }

        private void RefreshList()
        {
            var items = _plugin.TodoList.GetAllItems();

            IEnumerable<TodoItemView> filtered = items;
            if (_filter == "active")
                filtered = items.Where(x => !x.IsDone);
            else if (_filter == "done")
                filtered = items.Where(x => x.IsDone);

            TaskListBox.ItemsSource = filtered.ToList();
            StatusText.Text = $"{items.Count} total, {items.Count(x => x.IsDone)} done";
        }

        private void BtnAdd_Click(object sender, RoutedEventArgs e)
        {
            string name = NewTaskName.Text?.Trim() ?? "";
            if (string.IsNullOrEmpty(name))
                return;

            _plugin.TodoList.Add(name);
            _plugin.SaveList();
            NewTaskName.Text = "";
            RefreshList();
        }

        private void BtnRemove_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn && btn.DataContext is TodoItemView item)
            {
                _plugin.TodoList.RemoveById(item.Id);
                _plugin.SaveList();
                RefreshList();
            }
        }

        private void CheckBox_Click(object sender, RoutedEventArgs e)
        {
            if (sender is CheckBox cb && cb.DataContext is TodoItemView item)
            {
                bool newState = cb.IsChecked ?? false;
                _plugin.TodoList.SetDone(item.Id, newState);
                _plugin.SaveList();
                RefreshList();
            }
        }

        private void BtnFilterAll_Click(object sender, RoutedEventArgs e)
        {
            _filter = "all"; RefreshList();
        }
        private void BtnFilterActive_Click(object sender, RoutedEventArgs e)
        {
            _filter = "active"; RefreshList();
        }
        private void BtnFilterDone_Click(object sender, RoutedEventArgs e)
        {
            _filter = "done"; RefreshList();
        }

        private void Window_Closed(object sender, EventArgs e)
        {
            _plugin.SaveList();
            _plugin.winTest = null;
        }
    }
}