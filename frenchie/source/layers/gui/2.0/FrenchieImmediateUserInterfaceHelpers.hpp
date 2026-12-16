#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            std::shared_ptr<UIController> controller();

            std::string next_id(const std::string_view);
            
            void next_normal_style (const UIStyle&);
            void next_hovered_style(const UIStyle&);
            void next_pressed_style(const UIStyle&);

            void next_rendering_order(const int);
            void next_indent(const int = 64);
            void next_line  (const int = 1);
            void same_line();

            void next_width(const float& _Value);
            void next_height(const float& _Value);
            void next_size(const gs_vec2f& _Value);
            void next_position(const gs_vec2f& _Value);
            void next_minimum_width(const float& _Value);
            void next_minimum_height(const float& _Value);
            void next_minimum_size(const gs_vec2f& _Value);
            void next_maximum_width(const float& _Value);
            void next_maximum_height(const float& _Value);
            void next_maximum_size(const gs_vec2f& _Value);
            void next_content_margin(const gs_vec4f& _Value);
            void next_content_padding(const gs_vec4f& _Value);

            bool is_next_node_normal_style_overriden ();
            bool is_next_node_hovered_style_overriden();
            bool is_next_node_pressed_style_overriden();

            bool is_current_node_selected(const UINode* _Node = nullptr);
            bool is_current_node_mouse_hovered(const UINode* _Node = nullptr);
            bool does_current_node_has_modifier(const ApplicationPlatformBackendKeyModifier::Modifier& _Modifier, const UINode* _Node = nullptr);
            
            bool is_current_node_mouse_down(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            bool is_current_node_mouse_pressed(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            bool is_current_node_mouse_released(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            bool is_current_node_mouse_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            bool is_current_node_mouse_double_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr);
            
            bool is_current_node_key_pressed(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
            bool is_current_node_key_clicked(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
            bool is_current_node_key_down(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);

            bool is_current_node_mouse_down(const UINode* _Node = nullptr);
            bool is_current_node_mouse_pressed(const UINode* _Node = nullptr);
            bool is_current_node_mouse_released(const UINode* _Node = nullptr);
            bool is_current_node_mouse_clicked(const UINode* _Node = nullptr);
            bool is_current_node_mouse_double_clicked(const UINode* _Node = nullptr);

            bool is_current_node_key_pressed(const UINode* _Node = nullptr);
            bool is_current_node_key_clicked(const UINode* _Node = nullptr);
            bool is_current_node_key_down(const UINode* _Node = nullptr);

            gs_2d_boxf current_bounding_box(const UINode* _Node = nullptr);
            gs_vec2f   current_maximum_size(const UINode* _Node = nullptr);
            gs_vec2f   current_minimum_size(const UINode* _Node = nullptr);

            // Helpers
            float      gizmo_radius();
            gs_color   gizmo_color();

            gs_vec4f   compute_default_margin(float _BorderWidth, float _BorderRadius);
            gs_vec4f   compute_default_padding(float _BorderWidth);
            float      compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize);
            gs_vec2f   compute_aligned_position(const gs_2d_boxf& _MarginBox, const gs_2d_boxf& _PaddingBox, const int _Settings);
            gs_2d_boxf compute_margin_box(const gs_2d_boxf& _Box, const gs_vec4f& _Margin);

            UIStyle    render_request_node_style(const UINode* _Target);
            UIStyle    render_request_node_style(const UINode* _Target, const gs_2d_boxf _BoundingBox);
            void       render_setup_button_style();
            void       render_setup_layout_style();
            void       render_setup_progress_style();
            void       render_setup_labels_style();
            void       render_setup_controlls_style();

            void       layout_nodes_as_panel(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
            void       layout_nodes_as_scroll_area(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec2f& _Offset, const gs_vec4f& _Padding, const gs_vec4f& _Margin);
            void       layout_nodes_as_vertical_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
            void       layout_nodes_as_horizontal_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);

            UIEvent    node_events_catch_resize_event(UINode* _Target);
            void       node_events_process_resize_event(UINode* _Target, const int _Events);
            bool       node_events_if_wants_resize_event(UINode* _Target, const int _Events);

            UIEvent    node_events_catch_move_event(UINode* _Target);
            void       node_events_process_move_event(UINode* _Target, const int _Events);
            bool       node_events_if_wants_move_event(UINode* _Target, const int _Events);
        }
    }
}