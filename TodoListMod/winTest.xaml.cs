using System;
using System.Windows;

namespace VPet.Plugin.TodoListMod
{
    public partial class winTest : Window
    {
        private IntPtr _counter = IntPtr.Zero;

        public winTest()
        {
            InitializeComponent();
        }

        private void BtnAdd_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int r = Native.Add(2, 3);
                ResultText.Text = $"TodoListMod_Add(2, 3) = {r}";
            }
            catch (Exception ex) { ResultText.Text = $"Error: {ex.GetType().Name}: {ex.Message}"; }
        }

        private void BtnStrLen_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                int n = Native.StrLen("привет");
                ResultText.Text = $"TodoListMod_StrLen(\"привет\") = {n} bytes (UTF-8)";
            }
            catch (Exception ex) { ResultText.Text = $"Error: {ex.GetType().Name}: {ex.Message}"; }
        }

        private void BtnCounter_Click(object sender, RoutedEventArgs e)
        {
            try
            {
                if (_counter == IntPtr.Zero) _counter = Native.Counter_Create();
                int a = Native.Counter_Increment(_counter);
                int b = Native.Counter_Increment(_counter);
                int c = Native.Counter_Increment(_counter);
                ResultText.Text = $"Counter: {a}, {b}, {c}";
            }
            catch (Exception ex) { ResultText.Text = $"Error: {ex.GetType().Name}: {ex.Message}"; }
        }

        protected override void OnClosed(EventArgs e)
        {
            if (_counter != IntPtr.Zero)
            {
                Native.Counter_Destroy(_counter);
                _counter = IntPtr.Zero;
            }
            base.OnClosed(e);
        }
    }
}