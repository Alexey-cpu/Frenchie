/** @file FrenchieImmediateUserInterfaceLayouts.hpp
 *  @brief Immediate-mode API for GUI layout containers.
 */
#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

/*! \defgroup <ApplicationLayers> (Application layers)
*  @brief The module contains main application layers.
    @{
*/

/*! @} */

/*! \defgroup <ApplicationImmediateModeUserInterfaceV2> (Application immediate mode user interface version 2)
* @ingroup ApplicationLayers
* @brief The module provides classes and utilities for creating UI in immediate mode.
    @{
*/

/*! @} */

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            /*! \defgroup <ApplicationImmediateModeUserInterfaceLayouts> (Immediate mode user interface layouts)
            *  @ingroup ApplicationImmediateModeUserInterfaceV2
            *  @brief Immediate-mode API for GUI layout containers.
            *  @{
            */

            /** Options controlling tree-node rendering and activation. */
            enum UITreeSettrings_
            {
                /** Draws connecting lines between tree nodes. */
                UITreeSettrings_RenderLines       = 1 << 1,
                /** Toggles a tree node when clicked. */
                UITreeSettrings_OpenOnClick       = 1 << 2,
                /** Toggles a tree node when double-clicked. */
                UITreeSettrings_OpenOnDoubleClick = 1 << 3,

                /** Default tree behavior: draw lines and toggle on click. */
                UITreeSettrings_Defaults =
                      UITreeSettrings_RenderLines
                    | UITreeSettrings_OpenOnClick
            };

            /** Begins a panel container.
             *  Place its child widgets between this call and end_panel().
             *  @param _ID Stable container identifier.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_panel(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current panel container. */
            void end_panel();

            /** Begins a floating window with a title label.
             *  The window is detached from the current layout parent. Its children
             *  should be submitted between this call and end_window().
             *  @param _ID Stable window identifier.
             *  @param _Title Text displayed at the start of the window contents.
             *  @param _Opened ptional open state. When supplied, the window can be closed.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the window is available for submitting children.
             */
            bool begin_window(const std::string_view _ID, const std::string& _Title, bool* _Opened = nullptr, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current window. */
            void end_window();

            /** Begins a tab container. Pair with end_tabs().
             *  @param _ID Stable container identifier.
             *  @param _Settings Node settings for the tab container.
             *  @return `true` when the container is available for submitting tabs.
             */
            bool begin_tabs(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current tab container. */
            void end_tabs();

            /** Adds a tab and begins its content when it is selected.
             *  @param _ID Stable tab identifier.
             *  @param _Label Text displayed in the tab header.
             *  @param _Opened Optional open state. When supplied, the tab can be closed.
             *  @param _Settings Layout settings for the tab content.
             *  @return `true` if this tab is selected and its content may be submitted.
             */
            bool begin_tab(
                const std::string_view _ID,
                const std::string&     _Label,
                bool*                  _Opened   = nullptr,
                const int              _Settings = UINodeSettings_Defaults);
            /** Ends the current selected tab's content. */
            void end_tab();

            /** Begins a scrollable area; pair with end_scroll_area().
             *  @param _ID Stable container identifier.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_scroll_area(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current scroll area. */
            void end_scroll_area();

            /** Begins a vertical child stack; pair with end_vertical_stack().
             *  @param _ID Stable container identifier.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_vertical_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current vertical stack. */
            void end_vertical_stack();

            /** Begins a horizontal child stack; pair with end_horizontal_stack().
             *  @param _ID Stable container identifier.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_horizontal_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current horizontal stack. */
            void end_horizontal_stack();

            /** Begins a grid container; pair with end_grid().
             *  @param _ID Stable container identifier.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_grid(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current grid container. */
            void end_grid();

            /** Begins a grid cell at the given row and column.
             *  @param _Row Zero-based row index.
             *  @param _Column Zero-based column index.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the cell is available for submitting children.
             */
            bool begin_grid_place(const int _Row, const int _Column, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current grid cell. */
            void end_grid_place();

            /** Begins a popup container.
             *  @param _ID Stable container identifier.
             *  @param _Show Requests that the popup be shown.
             *  @param _Hide Requests that the popup be hidden.
             *  @param _Settings Bitwise combination of UINodeSettings_ values.
             *  @return `true` when the popup is available for submitting children.
             */
            bool begin_popup(const std::string_view _ID, bool _Show, bool _Hide, const int _Settings = UINodeSettings_Defaults);
            /** Ends the current popup. */
            void end_popup();

            /** Begins a menu with the supplied display text.
             *  @param _ID Stable menu identifier.
             *  @param _Text Menu label.
             *  @return `true` when the menu is open for submitting children.
             */
            bool begin_menu(const std::string_view _ID, const std::string& _Text = "Menu");
            /** Ends the current menu. */
            void end_menu();

            /** Begins a menubar; pair with end_menubar().
             *  @param _ID Stable container identifier.
             *  @return `true` when the container is available for submitting children.
             */
            bool begin_menubar(const std::string_view _ID);
            /** Ends the current menubar. */
            void end_menubar();

            /** Begins a combobox with the supplied display text.
             *  @param _ID Stable combobox identifier.
             *  @param _Text Combobox label.
             *  @return `true` when the combobox is open for submitting children.
             */
            bool begin_combobox(const std::string_view _ID, const std::string& _Text = "Combobox");
            /** Ends the current combobox. */
            void end_combobox();

            /** Begins a tree node with the supplied label.
             *  @param _ID Stable tree-node identifier.
             *  @param _Text Text displayed for the node.
             *  @param _Settings Bitwise combination of UITreeSettrings_ values.
             *  @return `true` when the tree node is expanded for submitting children.
             */
            bool begin_tree(const std::string_view _ID, const std::string& _Text = "Tree", const int _Settings = UITreeSettrings_Defaults);
            /** Ends the current tree node. */
            void end_tree();

            /*! @} */
        }
    }
}