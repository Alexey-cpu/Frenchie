/** @file FrenchieImmediateUserInterfaceHelpers.hpp
 *  @brief Helpers for configuring, querying, laying out, and rendering GUI nodes.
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
            /*! \defgroup <ApplicationImmediateModeUserInterfaceHelpers> (Immediate mode user interface helpers)
            *  @ingroup ApplicationImmediateModeUserInterfaceV2
            *  @brief Helpers for configuring, querying, laying out, and rendering GUI nodes.
            *  @{
            */

            /** Returns the application's GUI controller. */
            std::shared_ptr<UIController> controller();
            UIConfiguration*              configuration();

            /** Creates an identifier by combining the current scope with @p _ID. */
            std::string next_id(const std::string_view);
            
            /** Sets the normal style override for the next submitted node. */
            void next_normal_style (const UIStyle&);
            /** Sets the hovered style override for the next submitted node. */
            void next_hovered_style(const UIStyle&);
            /** Sets the pressed style override for the next submitted node. */
            void next_pressed_style(const UIStyle&);

            /** Sets the rendering order for the next submitted node. */
            void next_rendering_order(const int);
            /** Sets the indentation for the next submitted node. */
            void next_indent(const int = 64);
            /** Sets the line index for the next submitted node. */
            void next_line  (const int = 1);
            /** Places the next submitted node on the same line as the preceding node. */
            void same_line();

            /** Sets the width for the next submitted node. */
            void next_width(const float& _Value);
            /** Sets the height for the next submitted node. */
            void next_height(const float& _Value);
            /** Sets the size for the next submitted node. */
            void next_size(const gs_vec2f& _Value);
            /** Sets the position for the next submitted node. */
            void next_position(const gs_vec2f& _Value);
            /** Sets the minimum width for the next submitted node. */
            void next_minimum_width(const float& _Value);
            /** Sets the minimum height for the next submitted node. */
            void next_minimum_height(const float& _Value);
            /** Sets the minimum size for the next submitted node. */
            void next_minimum_size(const gs_vec2f& _Value);
            /** Sets the maximum width for the next submitted node. */
            void next_maximum_width(const float& _Value);
            /** Sets the maximum height for the next submitted node. */
            void next_maximum_height(const float& _Value);
            /** Sets the maximum size for the next submitted node. */
            void next_maximum_size(const gs_vec2f& _Value);
            /** Sets the content margin for the next submitted node. */
            void next_content_margin(const gs_vec4f& _Value);
            /** Sets the content padding for the next submitted node. */
            void next_content_padding(const gs_vec4f& _Value);

            /** Reports whether a normal style override is pending for the next node. */
            bool is_next_node_normal_style_overriden ();
            /** Reports whether a hovered style override is pending for the next node. */
            bool is_next_node_hovered_style_overriden();
            /** Reports whether a pressed style override is pending for the next node. */
            bool is_next_node_pressed_style_overriden();

            /** Tests whether the specified node, or current node by default, is selected. */
            bool is_current_node_selected(const UINode* _Node = nullptr);
            /** Tests whether the specified node, or current node by default, is under the pointer. */
            bool is_current_node_mouse_hovered(const UINode* _Node = nullptr);
            /** Tests whether the specified node, or current node by default, has a key modifier active. */
            bool does_current_node_has_modifier(const ApplicationPlatformBackendKeyModifier::Modifier& _Modifier, const UINode* _Node = nullptr);
            
            /** Tests the state of a mouse button over the specified or current node. */
            bool is_current_node_mouse_down(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            /** Tests whether a mouse button was pressed over the specified or current node this frame. */
            bool is_current_node_mouse_pressed(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            /** Tests whether a mouse button was released over the specified or current node this frame. */
            bool is_current_node_mouse_released(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            /** Tests whether a mouse button was clicked on the specified or current node. */
            bool is_current_node_mouse_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            /** Tests whether a mouse button was double-clicked on the specified or current node. */
            bool is_current_node_mouse_double_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            
            /** Tests whether the specified key was pressed for the specified or current node. */
            bool is_current_node_key_pressed(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
            /** Tests whether the specified key was clicked for the specified or current node. */
            bool is_current_node_key_clicked(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
            /** Tests whether the specified key is down for the specified or current node. */
            bool is_current_node_key_down(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);

            /** Tests the default mouse button state for the specified or current node. */
            bool is_current_node_mouse_down(const UINode* _Node = nullptr);
            /** Tests whether the default mouse button was pressed this frame. */
            bool is_current_node_mouse_pressed(const UINode* _Node = nullptr);
            /** Tests whether the default mouse button was released this frame. */
            bool is_current_node_mouse_released(const UINode* _Node = nullptr);
            /** Tests whether the default mouse button was clicked. */
            bool is_current_node_mouse_clicked(const UINode* _Node = nullptr);
            /** Tests whether the default mouse button was double-clicked. */
            bool is_current_node_mouse_double_clicked(const UINode* _Node = nullptr);

            /** Tests whether the default key was pressed for the specified or current node. */
            bool is_current_node_key_pressed(const UINode* _Node = nullptr);
            /** Tests whether the default key was clicked for the specified or current node. */
            bool is_current_node_key_clicked(const UINode* _Node = nullptr);
            /** Tests whether the default key is down for the specified or current node. */
            bool is_current_node_key_down(const UINode* _Node = nullptr);

            /** Returns the bounding box of the specified node, or current node by default. */
            gs_2d_boxf current_bounding_box(const UINode* _Node = nullptr);
            /** Returns the maximum size of the specified node, or current node by default. */
            gs_vec2f   current_maximum_size(const UINode* _Node = nullptr);
            /** Returns the minimum size of the specified node, or current node by default. */
            gs_vec2f   current_minimum_size(const UINode* _Node = nullptr);

            /** Returns the radius used for GUI gizmos. */
            float      gizmo_radius();
            /** Returns the color used for GUI gizmos. */
            gs_color   gizmo_color();

            /** Calculates default margins from the border dimensions. */
            gs_vec4f   compute_default_margin(float _BorderWidth, float _BorderRadius);
            /** Calculates default content padding from the border width. */
            gs_vec4f   compute_default_padding(float _BorderWidth);
            /** Calculates text line height from border and font dimensions. */
            float      compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize);
            /** Calculates a content position aligned within the given boxes. */
            gs_vec2f   compute_aligned_position(const gs_2d_boxf& _MarginBox, const gs_2d_boxf& _PaddingBox, const int _Settings);
            /** Calculates a box inset by the specified margins. */
            gs_2d_boxf compute_margin_box(const gs_2d_boxf& _Box, const gs_vec4f& _Margin);

            /** Resolves the style to use for a node's current state. */
            UIStyle    render_request_node_style(const UINode* _Target);
            /** Resolves the style to use for a node using a supplied bounding box. */
            UIStyle    render_request_node_style(const UINode* _Target, const gs_2d_boxf _BoundingBox);
            /** Installs default button styles for GUI rendering. */
            void       render_setup_button_style();
            /** Installs default layout styles for GUI rendering. */
            void       render_setup_layout_style();
            /** Installs default progress-indicator styles for GUI rendering. */
            void       render_setup_progress_style();
            /** Installs default label styles for GUI rendering. */
            void       render_setup_labels_style();
            /** Installs default control styles for GUI rendering. */
            void       render_setup_controlls_style();

            /** Lays out child nodes as a panel within the given bounds. */
            void       layout_nodes_as_panel(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
            /** Lays out child nodes in a clipped, offset scroll area. */
            void       layout_nodes_as_scroll_area(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec2f& _Offset, const gs_vec4f& _Padding, const gs_vec4f& _Margin);
            /** Lays out child nodes in a vertical stack. */
            void       layout_nodes_as_vertical_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
            /** Lays out child nodes in a horizontal stack. */
            void       layout_nodes_as_horizontal_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);

            /** Captures a resize event affecting @p _Target. */
            UIEvent    node_events_catch_resize_event(UINode* _Target);
            /** Applies resize event flags to @p _Target. */
            void       node_events_process_resize_event(UINode* _Target, const int _Events);
            /** Tests whether @p _Target requests handling of the supplied resize events. */
            bool       node_events_if_wants_resize_event(UINode* _Target, const int _Events);

            /** Captures a move event affecting @p _Target. */
            UIEvent    node_events_catch_move_event(UINode* _Target);
            /** Applies move event flags to @p _Target. */
            void       node_events_process_move_event(UINode* _Target, const int _Events);
            /** Tests whether @p _Target requests handling of the supplied move events. */
            bool       node_events_if_wants_move_event(UINode* _Target, const int _Events);

            /*! @} */
        }
    }
}