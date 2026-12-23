using System;
using System.Collections.Generic;
using System.Linq;
using System.Windows;
using System.Windows.Controls;

namespace VPet.Plugin.TodoListMod
{
    public partial class winTest : Window
    {
        private readonly TodoListMod _plugin;
        private string _filter = "all"; // "all" | "active" | "done"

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

        // === Add ===
        private void BtnAdd_Click(object sender, RoutedEventArgs e)
        {
            string name = NewTaskName.Text?.Trim() ?? "";
            if (string.IsNullOrEmpty(name)) return;

            string desc = NewTaskDescription.Text ?? "";

            if (string.IsNullOrEmpty(desc))
                _plugin.TodoList.Add(name);
            else
                _plugin.TodoList.Add(name, desc);

            _plugin.SaveList();
            NewTaskName.Text = "";
            NewTaskDescription.Text = "";
            RefreshList();
        }

        // === Remove ===
        private void BtnRemove_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn && btn.DataContext is TodoItemView item)
            {
                _plugin.TodoList.RemoveById(item.Id);
                _plugin.SaveList();
                RefreshList();
            }
        }

        // === Edit ===
        private void BtnEdit_Click(object sender, RoutedEventArgs e)
        {
            if (sender is Button btn && btn.DataContext is TodoItemView item)
            {
                var dialog = new EditTaskWindow(item.Name, item.Description)
                {
                    Owner = this
                };

                bool? ok = dialog.ShowDialog();
                if (ok == true)
                {
                    string newName = dialog.ResultName;
                    if (string.IsNullOrEmpty(newName))
                        return;

                    // Меняем только то, что реально изменилось — меньше вызовов ABI
                    if (newName != item.Name)
                        _plugin.TodoList.SetName(item.Id, newName);
                    if (dialog.ResultDescription != item.Description)
                        _plugin.TodoList.SetDescription(item.Id, dialog.ResultDescription);

                    _plugin.SaveList();
                    RefreshList();
                }
            }
        }

        // === Toggle done ===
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
            _filter = "all";
            RefreshList();
        }
        private void BtnFilterActive_Click(object sender, RoutedEventArgs e)
        {
            _filter = "active";
            RefreshList();
        }
        private void BtnFilterDone_Click(object sender, RoutedEventArgs e)
        {
            _filter = "done";
            RefreshList();
        }

        private void Window_Closed(object sender, EventArgs e)
        {
            _plugin.SaveList();
            _plugin.winTest = null;
        }
    }
}