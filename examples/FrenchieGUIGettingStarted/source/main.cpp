#include <FrenchieImmediateUserInterface.hpp>

using namespace Frenchie::Application;

class Frenchie2GettingStarted : public Frenchie::Application::Layer
{
public:

    Frenchie2GettingStarted() : Frenchie::Application::Layer("Frenchie2GettingStarted"){}
    virtual ~Frenchie2GettingStarted(){}

    virtual void frame_update() override
    {
        if(GUI::begin_window(GUI::next_id("ColorPickers"), "ColorPickers"))
        {
            if(GUI::begin_menubar(GUI::next_id("MenuBar")))
            {
                if(GUI::begin_menu(GUI::next_id("Menu-1"), "Menu-1"))
                {
                    GUI::menu_action(GUI::next_id("Action-1"), "Action-1");
                    GUI::menu_action(GUI::next_id("Action-2"), "Action-2");
                    GUI::menu_action(GUI::next_id("Action-3"), "Action-3");
                    GUI::end_menu();
                }

                if(GUI::begin_menu(GUI::next_id("Menu-2"), "Menu-2"))
                {
                    GUI::menu_action(GUI::next_id("Action-1"), "Action-1");
                    GUI::menu_action(GUI::next_id("Action-2"), "Action-2");
                    GUI::menu_action(GUI::next_id("Action-3"), "Action-3");
                    GUI::end_menu();
                }

                GUI::end_menubar();
            }

            if(GUI::begin_vertical_stack(GUI::next_id("Stack")))
            {
                if(GUI::begin_horizontal_stack(GUI::next_id("Settings"), GUI::UINodeSettings_ResizeToContentVertically))
                {
                    if(GUI::begin_combobox(GUI::next_id("Selector"), m_RGBA ? "RGBA" : "HSVA"))
                    {
                        if(GUI::combobox_action(GUI::next_id("RGBA"), "RGBA")) m_RGBA = true;
                        if(GUI::combobox_action(GUI::next_id("HSVA"), "HSVA")) m_RGBA = false;
                        GUI::end_combobox();
                    }

                    GUI::label(GUI::next_id("Label"), "Color picker type");

                    GUI::end_horizontal_stack();
                }

                if(m_RGBA)
                    GUI::color_picker_rgba(GUI::next_id("RGBAPicker"), &m_Color);
                else
                    GUI::color_picker_hsva(GUI::next_id("HSVAPicker"), &m_Color);

                GUI::end_vertical_stack();
            }

            GUI::end_window();
        }
    }

    bool     m_RGBA {true};
    gs_color m_Color{gs_color_rgba(255, 255, 255, 255)};
};

int main()
{
    Frenchie::Application::App::push_layer<Frenchie2GettingStarted>();

    return Frenchie::Application::App::execute();
}