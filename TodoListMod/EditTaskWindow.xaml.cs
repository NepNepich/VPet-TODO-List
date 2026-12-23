using System.Windows;

namespace VPet.Plugin.TodoListMod
{
    public partial class EditTaskWindow : Window
    {
        public string ResultName { get; private set; } = "";
        public string ResultDescription { get; private set; } = "";

        public EditTaskWindow(string initialName, string initialDescription)
        {
            InitializeComponent();
            NameBox.Text = initialName ?? "";
            DescriptionBox.Text = initialDescription ?? "";
            Loaded += (_, _) => { NameBox.Focus(); NameBox.SelectAll(); };
        }

        private void BtnSave_Click(object sender, RoutedEventArgs e)
        {
            ResultName = NameBox.Text?.Trim() ?? "";
            ResultDescription = DescriptionBox.Text ?? "";
            DialogResult = true;
        }

        private void BtnCancel_Click(object sender, RoutedEventArgs e)
        {
            DialogResult = false;
        }
    }
}