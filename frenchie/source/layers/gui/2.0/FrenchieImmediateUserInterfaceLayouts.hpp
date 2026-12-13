#pragma once

#include <FrenchieImmediateUserInterfaceLayer2.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            enum UIInputStringSettings_ : int
            {
                UIInputStringSettings_NoInput           = 1 << 0,
                UIInputStringSettings_Password          = 1 << 1,
                UIInputStringSettings_NoSelection       = 1 << 2,
                UIInputStringSettings_NoClipBoard       = 1 << 3,
                UIInputStringSettings_ReturnTrueOnEdit  = 1 << 4,
                UIInputStringSettings_StopEditOnEscape  = 1 << 5,
                UIInputStringSettings_ReturnTrueOnEnter = 1 << 6,


                UIInputStringSettings_Defaults          =
                      UIInputStringSettings_ReturnTrueOnEnter
                    | UIInputStringSettings_StopEditOnEscape
            };

            bool menu_button  (const std::string_view _ID, const std::string& _Label = "Button");

            bool input_string_mutiline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_Defaults,
                bool                 (*_Filter)(const unsigned int) = nullptr);
            
            bool input_string_singleline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_Defaults,
                bool                 (*_Filter)(const unsigned int) = nullptr);

            template<typename Type>
            void input_scalar(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);

            // layouts
            bool begin_panel(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_panel();

            bool begin_scroll_area(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_scroll_area();

            bool begin_vertical_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_vertical_stack();

            bool begin_horizontal_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_horizontal_stack();

            bool begin_grid(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_grid();

            bool begin_grid_place(const int _Row, const int _Column, const int _Settings = UINodeSettings_Defaults);
            void end_grid_place();

            bool begin_popup(const std::string_view _ID, bool _Show, bool _Hide, const int _Settings = UINodeSettings_Defaults);
            void end_popup();

            bool begin_menu(const std::string_view _ID);
            void end_menu();
        }
    }
}