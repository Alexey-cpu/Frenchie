/** @file FrenchieImmediateUserInterfaceSystems.hpp
 *  @brief Immediate-mode GUI systems.
 */
#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            // UIEventsSystem
            class UIEventsSystem : public UISystem
            {
            public:
                UIEventsSystem();
                virtual ~UIEventsSystem();
                virtual void execute() override;

            private:

                void    set_hovered(UINode*);
                UINode* find_hovered_node();
                UINode* find_selected_node();
            };

            // UILayoutSystem
            class UILayoutSystem : public UISystem
            {
            public:
                UILayoutSystem();
                virtual ~UILayoutSystem();
                virtual void execute() override;

            private:
                void measure(UINode*);
                void layout (UINode*);
            };

            // UIRenderingSystem
            class UIRenderingSystem : public UISystem
            {
            public:
                UIRenderingSystem();
                virtual ~UIRenderingSystem();
                virtual void execute() override;

            private:
                void render(UINode*, int&);
            };

            // UIMaintananceSystem
            class UIMaintananceSystem : public UISystem
            {
            public:
                UIMaintananceSystem();
                virtual ~UIMaintananceSystem();
                virtual void execute() override;

                UIConfiguration& get_config() const;
                std::u32string   get_configuration_file_path() const;
                void reset();
                bool has_normal_style() const;
                bool has_hovered_style() const;
                bool has_pressed_style() const;
                void set_configuration_file_path(const std::u32string& _Path);
                void set_normal_style(const UIStyle& _Style);
                void set_hovered_style(const UIStyle& _Style);
                void set_pressed_style(const UIStyle& _Style);
                void set_indent(const int _Indent);
                void set_order(const int _Order);
                void set_line(const int _Line);
                void set_position(const gs_vec2f& _Position);
                void set_width(const float _Width);
                void set_height(const float _Height);
                void set_minimum_width(const float _Width);
                void set_minimum_height(const float _Height);
                void set_minimum_size(const gs_vec2f& _Size);
                void set_maximum_width(const float _Width);
                void set_maximum_height(const float _Height);
                void set_maximum_size(const gs_vec2f& _Size);
                void set_content_margin(const gs_vec4f& _Margin);
                void set_content_padding(const gs_vec4f& _Padding);
                void submit_to_rendering_node();
                void submit_to_rendered_node();

            private:
                std::optional<UIStyle>  m_NormalStyle;
                std::optional<UIStyle>  m_HoveredStyle;
                std::optional<UIStyle>  m_PressedStyle;

                std::optional<int>      m_Order;
                std::optional<int>      m_Line;
                std::optional<int>      m_Indent;
                std::optional<gs_vec2f> m_Position;
                std::optional<float>    m_Width;
                std::optional<float>    m_Height;
                std::optional<float>    m_MinimumWidth;
                std::optional<float>    m_MinimumHeight;
                std::optional<float>    m_MaximumWidth;
                std::optional<float>    m_MaximumHeight;
                std::optional<gs_vec4f> m_ContentMargin;
                std::optional<gs_vec4f> m_ContentPadding;

                mutable UIConfiguration m_Configuration;
                mutable std::u32string  m_ConfigurationFilePath{U"Frenchie2.ini"};
            };
        }
    }
}