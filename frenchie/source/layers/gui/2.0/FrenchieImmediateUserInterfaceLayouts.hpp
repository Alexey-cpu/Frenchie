#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            enum UITreeSettrings_
            {
                UITreeSettrings_RenderLines       = 1 << 0,
                UITreeSettrings_RenderEllipses    = 1 << 1,
                UITreeSettrings_RenderTriangles   = 1 << 2,
                UITreeSettrings_OpenOnClick       = 1 << 3,
                UITreeSettrings_OpenOnDoubleClick = 1 << 4,

                UITreeSettrings_Defaults =
                      UITreeSettrings_RenderLines
                    | UITreeSettrings_RenderTriangles
                    | UITreeSettrings_OpenOnClick
            };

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

            bool begin_menu(const std::string_view _ID, const std::string& _Text = "Menu");
            void end_menu();

            bool begin_combobox(const std::string_view _ID, const std::string& _Text = "Combobox");
            void end_combobox();

            bool begin_tree(const std::string_view _ID, const std::string& _Text = "Tree", const int _Settings = UITreeSettrings_Defaults);
            void end_tree();
        }
    }
}