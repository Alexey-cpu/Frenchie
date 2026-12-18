#include <FrenchieFileSystemWatcherLayer.hpp>
#include <FrenchieImmediateUserInterface.hpp>

using namespace Frenchie::Application;

class Frenchie2DemoTabs : public Frenchie::Application::Layer
{
public:

    Frenchie2DemoTabs() : Frenchie::Application::Layer("Frenchie2DemoTabs"){}
    virtual ~Frenchie2DemoTabs(){}

    virtual bool allows_multiple_instances() const override
    {
        return false;
    }
    
    virtual void frame_update() override
    {
        if(GUI::begin_window(GUI::next_id("TabsWindow"), "Tabs", &m_Opened))
        {
            if (GUI::begin_tabs(GUI::next_id("Tabs")))
            {
                if (GUI::begin_tab(GUI::next_id("Buttons"), "Buttons"))
                {
                    if(GUI::begin_scroll_area("Contents"))
                    {
                        if(GUI::push_button(GUI::next_id("PushButton"), "PushButton")) m_CheckBoxState = !m_CheckBoxState;
                        GUI::check_box(GUI::next_id("CheckBox"), &m_CheckBoxState);
                        GUI::radio_button(GUI::next_id("RadioButton"), &m_CheckBoxState);
                        GUI::slider_button(GUI::next_id("SliderButton"), &m_CheckBoxState);

                        GUI::end_scroll_area();
                    }

                    GUI::end_tab();
                }

                if (GUI::begin_tab(GUI::next_id("TextEdit"), "TextEdit"))
                {
                    if(GUI::begin_vertical_stack(GUI::next_id("Contents")))
                    {
                        if(GUI::begin_scroll_area(GUI::next_id("Settings"), GUI::UINodeSettings_ResizeToContentVertically))
                        {
                            GUI::check_box(GUI::next_id("NoInput"), &m_InputTextNoInput);
                            GUI::same_line();
                            GUI::label(GUI::next_id("NoInputLabel"), "No input");

                            GUI::check_box(GUI::next_id("Password"), &m_InputTextPassword);
                            GUI::same_line();
                            GUI::label(GUI::next_id("PasswordLabel"), "Password");

                            GUI::check_box(GUI::next_id("NoSelection"), &m_InputTextNoSelection);
                            GUI::same_line();
                            GUI::label(GUI::next_id("NoSelectionLabel"), "No selection");

                            GUI::check_box(GUI::next_id("NoClipBoard"), &m_InputTextNoClipBoard);
                            GUI::same_line();
                            GUI::label(GUI::next_id("NoClipBoardLabel"), "No clip board");

                            GUI::check_box(GUI::next_id("ReturnTrueOnEdit"), &m_InputTextReturnTrueOnEdit);
                            GUI::same_line();
                            GUI::label(GUI::next_id("ReturnTrueOnEditLabel"), "Return true on edit");

                            GUI::check_box(GUI::next_id("StopEditOnEscape"), &m_InputTextStopEditOnEscape);
                            GUI::same_line();
                            GUI::label(GUI::next_id("StopEditOnEscapeLabel"), "Stop edit on escape");

                            GUI::check_box(GUI::next_id("ReturnTrueOnEnter"), &m_InputTextReturnTrueOnEnter);
                            GUI::same_line();
                            GUI::label(GUI::next_id("ReturnTrueOnEnterLabel"), "Return true on enter");

                            GUI::end_scroll_area();
                        }

                        int settings = 
                            (m_InputTextNoInput           ? GUI::UIInputStringSettings_NoInput           : 0) |
                            (m_InputTextPassword          ? GUI::UIInputStringSettings_Password          : 0) |
                            (m_InputTextNoSelection       ? GUI::UIInputStringSettings_NoSelection       : 0)|
                            (m_InputTextNoClipBoard       ? GUI::UIInputStringSettings_NoClipBoard       : 0)|
                            (m_InputTextReturnTrueOnEdit  ? GUI::UIInputStringSettings_ReturnTrueOnEdit  : 0)|
                            (m_InputTextStopEditOnEscape  ? GUI::UIInputStringSettings_StopEditOnEscape  : 0)|
                            (m_InputTextReturnTrueOnEnter ? GUI::UIInputStringSettings_ReturnTrueOnEnter : 0);

                        GUI::input_string_singleline(GUI::next_id("SingleLineEdit"), &m_SingleLineText, settings);
                        GUI::input_string_multiline(GUI::next_id("MultilinieText"), &m_MultilinieText, settings);

                        GUI::end_vertical_stack();
                    }

                    GUI::end_tab();
                }

                GUI::end_tabs();
            }

            GUI::end_window();
        }
    }

private:

    // buttons tabs
    bool        m_CheckBoxState {true};

    // input text tab
    std::string m_MultilinieText{"Hello, I am multiline text"};
    std::string m_SingleLineText{"Hello, I am singleline text"};
    bool        m_InputTextNoInput{false};
    bool        m_InputTextPassword{false};
    bool        m_InputTextNoSelection{false};
    bool        m_InputTextNoClipBoard{false};
    bool        m_InputTextReturnTrueOnEdit{true};
    bool        m_InputTextStopEditOnEscape{true};
    bool        m_InputTextReturnTrueOnEnter{true};
};

class Frenchie2Demo : public Frenchie::Application::Layer
{
public:

    Frenchie2Demo() : Frenchie::Application::Layer("Frenchie2Demo"){}
    virtual ~Frenchie2Demo(){}
    
    virtual bool allows_multiple_instances() const override
    {
        return false;
    }

    virtual void frame_update() override
    {
        if(GUI::begin_menubar(GUI::next_id("Menubar")))
        {
            if(GUI::begin_menu(GUI::next_id("Windows"), "Windows"))
            {
                if(GUI::menu_action(GUI::next_id("Tabs"), "Tabs"))
                    Frenchie::Application::App::push_layer<Frenchie2DemoTabs>();

                if(GUI::menu_action(GUI::next_id("Tree"), "Tree")){}

                if(GUI::menu_action(GUI::next_id("Style"), "Style")){}

                GUI::end_menu();
            }

            GUI::end_menubar();
        }
    }
};

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    #ifdef ASSETS_PATH
    std::filesystem::path              path(ASSETS_PATH);
    std::vector<std::filesystem::path> paths;

    std::cout << "assets path: " << path.string() << "\n";

    try
    {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(path, std::filesystem::directory_options::skip_permission_denied))
        {
            std::cout << entry.path() << "\n";

            if(!entry.is_directory())
                paths.push_back(entry.path());
        }
    } 
    catch (const std::filesystem::filesystem_error& e)
    {
        std::cerr << "File system error: " << e.what() << "\n";
    }

    Frenchie::Application::App::push_layer<Frenchie::Application::FileSystemWatcher>(
        paths,
        [](const std::filesystem::path& _File)
        {
            try
            {
                auto thisPath = _File;
                auto newPath  = std::filesystem::path(
                    std::filesystem::current_path().u32string()
                        .append(U"/assets/")
                        .append(_File.parent_path().stem().u32string()));

                if(!std::filesystem::exists(newPath))
                {
                    try
                    {
                        std::filesystem::create_directories(newPath);
                    }
                    catch(const std::exception& e)
                    {
                        std::cerr << "could not create directory " << e.what() << '\n';
                    }
                }

                std::filesystem::copy_file(
                    _File,
                    newPath.u32string().append(U"/").append(_File.filename().u32string()),
                    std::filesystem::copy_options::overwrite_existing);
            }
            catch(const std::exception& e)
            {
                std::cerr << "could not copy file " << e.what() << '\n';
            }
            
        }
    );

    #endif

    Frenchie::Application::App::push_layer<Frenchie2Demo>();

    return Frenchie::Application::App::execute();
}