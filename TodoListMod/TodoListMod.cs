using System.Windows;
using System.Windows.Controls;
using VPet_Simulator.Windows.Interface;

namespace VPet.Plugin.TodoListMod
{
    public class TodoListMod : MainPlugin
    {
        MenuItem DIYMenuItem;

        public TodoListMod(IMainWindow mainwin) : base(mainwin)
        {
        }

        public override string PluginName => "TodoListMod";

        public override void LoadPlugin()
        {
            // Called once when VPet loads the plugin.
            // Nothing needed for a blank window.
            DIYMenuItem = new MenuItem()
            {
                Header = "TodoListMod",
                HorizontalContentAlignment = HorizontalAlignment.Center,
                Visibility = Visibility.Visible
            };

            var mi = new MenuItem()
            {
                Header = "Settings",
                HorizontalContentAlignment = HorizontalAlignment.Center,
            };
            mi.Click += (s, e) => { Setting(); };
            DIYMenuItem.Items.Add(mi);
        }

        // VPet calls this when the user clicks "Settings" for your mod.
        // This is the cleanest place to open your window — matches how
        // DemoClock shows winSetting.
        public override void Setting()
        {
            var w = new winTest();
            w.Show();
        }

        public override void LoadDIY()
        {
            MW.Main.ToolBar.MenuDIY.Items.Add(DIYMenuItem);
        }
    }
}
