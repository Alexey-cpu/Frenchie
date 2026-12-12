#pragma once

// Application
#include <FrenchieApplication.hpp>
#include <FrenchieRenderingQueue2DLayer.hpp>

// STL
#include <iostream>
#include <algorithm>
#include <memory>
#include <map>

namespace Frenchie
{
    namespace Application
    {
        namespace UserInterface
        {
            class UINode;
            class UISystem;
            class UIController;

            enum UINodeSettings_ : int
            {
                UINodeSettings_None                        = 0,
                UINodeSettings_Movable                     = 1 << 0,
                UINodeSettings_Resizable                   = 1 << 1,
                UINodeSettings_Singletone                  = 1 << 2,
                UINodeSettings_Selectable                  = 1 << 3,

                UINodeSettings_ScrollableByWheel           = 1 << 4,
                UINodeSettings_ScrollableByArrows          = 1 << 5,

                UINodeSettings_HorizontalAlignment_Left    = 1 << 6,
                UINodeSettings_HorizontalAlignment_Center  = 1 << 7,
                UINodeSettings_HorizontalAlignment_Right   = 1 << 8,
                UINodeSettings_VerticalAlignment_Top       = 1 << 9,
                UINodeSettings_VerticalAlignment_Center    = 1 << 10,
                UINodeSettings_VerticalAlignment_Bottom    = 1 << 11,

                UINodeSettings_ResizeToContentHorizontally = 1 << 12,
                UINodeSettings_ResizeToContentVertically   = 1 << 13,

                UINodeSettings_SelectOnDoubleClick         = 1 << 14,
                
                UINodeSettings_Defaults                    =
                  UINodeSettings_Movable
                | UINodeSettings_Resizable
                | UINodeSettings_Selectable
                | UINodeSettings_ScrollableByWheel
                | UINodeSettings_HorizontalAlignment_Center
                | UINodeSettings_VerticalAlignment_Center
            };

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

            enum UINodeRenderingOrder_ : int
            {
                UINodeRenderingOrder_Back,
                UINodeRenderingOrder_Main,
                UINodeRenderingOrder_Focus,
                UINodeRenderingOrder_Modal,
                UINodeRenderingOrder_Popup
            };

            enum UINodeEvents_ : int
            {
                UINodeEvents_None               = 0,
                UINodeEvents_Moved              = 1 << 0,
                UINodeEvents_ResizedTop         = 1 << 1,
                UINodeEvents_ResizedLeft        = 1 << 2,
                UINodeEvents_ResizedRight       = 1 << 3,
                UINodeEvents_ResizedBottom      = 1 << 4,
                UINodeEvents_ResizedTopLeft     = 1 << 5,
                UINodeEvents_ResizedTopRight    = 1 << 6,
                UINodeEvents_ResizedBottomLeft  = 1 << 7,
                UINodeEvents_ResizedBottomRight = 1 << 8,
            };

            enum UINodeHover_ : int
            {
                UINodeHover_None    = 0,
                UINodeHover_Hovered = 1
            };

            struct UIBackgroundStyle final
            {
            public:
                UIBackgroundStyle(
                    gs_color                           _Color   = gs_color_rgb(128, 128, 128),
                    ApplicationRenderingBackendTexture _Texture = ApplicationRenderingBackendTexture()) :
                    Color(_Color),
                    Texture(_Texture){}
                ~UIBackgroundStyle(){}
                gs_color                           color()   const{ return Color;   }
                ApplicationRenderingBackendTexture texture() const{ return Texture; }

            private:
                gs_color                           Color   {gs_color_rgb(128, 128, 128)};
                ApplicationRenderingBackendTexture Texture {ApplicationRenderingBackendTexture()};
            };

            struct UIBorderStyle final
            {
                UIBorderStyle(
                    float    _Width  = 4.f,
                    float    _Radius = 16.f,
                    gs_color _Color  = gs_color_rgb(32, 32, 32)) :
                        Width (_Width),
                        Radius(_Radius),
                        Color (_Color){}
                ~UIBorderStyle(){}

                float    width () const { return gs_clamp(Width, 4.f, 16.f); }
                float    radius() const { return gs_clamp(Radius, 4.f, 32.f);}
                gs_color color () const { return Color; };

            private:
                float    Width {8.f};
                float    Radius{0.f};
                gs_color Color {gs_color_rgb(32, 32, 32)};
            };

            struct UIFontStyle final
            {
            public:
                UIFontStyle(
                    gs_color                        _Color = gs_color_rgb(255, 255, 255),
                    float                           _Size  = 24.f,
                    ApplicationRenderingBackendFont _Font  = ApplicationRenderingBackendFont()) :
                    Color(_Color),
                    Size(_Size),
                    Font(_Font){}
                ~UIFontStyle(){}

                gs_color                        color() const { return Color; }
                float                           size()  const { return gs_clamp(Size, 24.f, 64.f);}
                ApplicationRenderingBackendFont font()  const { return Font.is_null() ? Frenchie::Application::ApplicationRenderingBackend::get_default_font() : Font;}

            private:
                gs_color                        Color {gs_color_rgb(255, 255, 255)};
                float                           Size  {24.f};
                ApplicationRenderingBackendFont Font  {ApplicationRenderingBackendFont()};
            };

            class  UIStyle final
            {
            public:
                UIBackgroundStyle Background;
                UIBorderStyle     Border;
                UIFontStyle       Font;

                UIStyle(
                    const UIBackgroundStyle& _Background = UIBackgroundStyle(),
                    const UIBorderStyle&     _Border     = UIBorderStyle(),
                    const UIFontStyle&       _Font       = UIFontStyle()) :
                        Background(_Background),
                        Border(_Border),
                        Font(_Font){}
                ~UIStyle(){}
            };

            class  UISkin final
            {
            public:
                struct
                {
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(64, 64, 64), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };

                } Layouts;

                struct
                {
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(64, 64, 64), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };

                } Buttons;

                struct
                {
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(64, 64, 64), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };

                } ProgressBars;

                struct
                {
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(64, 64, 64), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };

                } Labels;

                struct
                {
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };

                } Inputs;
            };

            class UINode
            {
            public:
                struct Data final
                {
                    gs_2d_boxf BoundingBox{gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(512.f, 512.f))};
                    int        Depth      {0};
                    int        Thickness  {0};
                    int        GizmoDepth {0};
                };

                UINode(std::string_view _ID);
                ~UINode();

                // API
                virtual void measure  (UIController*);
                virtual void layout   (UIController*);
                virtual void render   (UIController*);
                virtual void gizmos   (UIController*);
                virtual void events   (UIController*);
                virtual bool intercept(UIController*);
                virtual void restore  (UIController*);
                
                int  depth() const;
                void enable();
                void disable();
                bool enabled() const;

                float get_maximum_border_width()  const;
                float get_maximum_border_radius() const;
                float get_maximum_font_size()   const;

                gs_2d_boxf       get_clipping_box(const UIController* _Context) const;
                gs_2d_boxf       get_visible_box(const UIController* _Context) const;
                UINode*          get_parent() const;
                UINode*          get_scope() const;
                int              get_order() const;
                std::string_view get_id() const;

                // setters
                void set_parent(UINode*);
                void set_scope(UINode*);
                void set_order(const int);

                // info
                mutable Data       State;
                mutable Data       Cache;
                mutable UIStyle    NormalStyle;
                mutable UIStyle    HoveredStyle;
                mutable UIStyle    PressedStyle;
                mutable int        Settings       {UINodeSettings_::UINodeSettings_Defaults};
                mutable int        Events         {UINodeEvents_::UINodeEvents_None};
                mutable int        Hover          {UINodeHover_::UINodeHover_None};
                mutable int        Indent         {0};
                mutable int        Line           {1};
                mutable bool       Selected       {false};
                mutable gs_2d_boxf ContentBox     {gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(0.f, 0.f))};
                mutable gs_vec2f   MinimumSize    {gs_vec2f(4.f, 4.f)};
                mutable gs_vec2f   MaximumSize    {gs_vec2f(2048.f, 1024.f)};

            private:
                mutable std::string        ID;
                mutable bool               Enabled{true};
                mutable UINode*            Parent {nullptr};
                mutable UINode*            Scope  {nullptr};
                mutable std::optional<int> Order  {std::optional<int>()};
            };

            class UISystem
            {
            public:
                UISystem(){}
                virtual ~UISystem(){}
                virtual void execute(UIController*){}
            };

            class UIController : public Frenchie::Application::Layer
            {
            public:
                UIController();
                virtual ~UIController();
                virtual bool awake() override;
                virtual bool allows_multiple_instances() const override;

                virtual void frame_start() override
                {
                    // clean-up
                    m_Stack.clear();
                    m_Queue.clear();
                    m_Tree.clear();
                    m_Text.clear();
                }

                virtual void frame_input() override
                {
                    std::stable_sort(
                        m_Tree.begin(),
                        m_Tree.end(),
                        [this](const UINode* _Left, const UINode* _Right)
                        {
                            return std::less<const UINode*>()(_Left->get_parent(), _Right->get_parent());
                        });

                    for(auto system : m_Systems)
                    {
                        if(system != nullptr)
                            system->execute(this);
                    }
                }
                
                auto begin_nodes_of(const UINode* _Node) const
                {
                    return std::lower_bound(
                        m_Tree.begin(),
                        m_Tree.end(),
                        _Node,
                        [this](const UINode* _Item, const UINode* _Parent)
                        {return std::less<const UINode*>()(_Item->get_parent(), _Parent);});
                }
                
                auto end_nodes_of(const UINode* _Node) const
                {
                    return std::upper_bound(
                        m_Tree.begin(),
                        m_Tree.end(),
                        _Node,
                        [this](const UINode* _Parent, const UINode* _Item)
                        {return std::less<const UINode*>()(_Parent, _Item->get_parent());});
                }

                template<typename Callback>
                void foreach_node(const Callback& _Callback)
                {
                    for(auto node : m_Tree)
                    {
                        if(node != nullptr && node->enabled())
                            _Callback(node);
                    }
                }

                template<typename Callback>
                void foreach_node_of(const UINode* _Node, const Callback& _Callback) const
                {
                    auto begin = begin_nodes_of(_Node);
                    auto end   = end_nodes_of(_Node);

                    for(auto it = begin; it != end; ++it)
                    {
                        if((*it) != nullptr && (*it)->enabled())
                            _Callback(*it);
                    }
                }

                size_t count_children_of(const UINode* _Node)
                {
                    size_t count = 0;
                    foreach_node_of(_Node, [&count](const UINode*){++count;});
                    return count;
                }

                void setup_node(UINode*, const int);
                void reset_node();

                template<typename Type>
                Type* request_node(std::string_view _ID)
                {
                    if(auto found = m_Cache.find(std::string(_ID)); found != m_Cache.end())
                        return dynamic_cast<Type*>(found->second.get());
                    return dynamic_cast<Type*>((m_Cache[std::string(_ID)] = std::make_shared<Type>(_ID)).get());
                };

                template<typename Type>
                bool begin_node(std::string_view _ID, const int _Settings = UINodeSettings_Defaults)
                {
                    if(UINode* node = request_node<Type>(_ID); node != nullptr)
                    {
                        node->set_parent(!(node->Settings & UINodeSettings_Singletone) ? rendering_stack_top() : nullptr);
                        node->set_scope(rendering_stack_top());
                        m_Stack.push_back(node);
                        m_Tree.push_back(node);
                        setup_node(node, _Settings);
                        return true;
                    }

                    return false;
                }

                template<typename Type>
                void end_node()
                {
                    if(!m_Stack.empty())
                    {
                        m_Queue.push_back(m_Stack.back());
                        m_Stack.pop_back();
                    }

                    reset_node();
                }

                template<typename Type, typename ...Args>
                void push_system(Args... _Args)
                {
                    if(auto found = std::find_if(
                        m_Systems.begin(),
                        m_Systems.end(),
                        [](const std::shared_ptr<UISystem>& _System)->bool{return std::dynamic_pointer_cast<Type>(_System) != nullptr;}); found == m_Systems.end())
                    {
                        m_Systems.push_back(std::make_shared<Type>(_Args...));
                    }
                }

                template<typename Type>
                Type* find_system() const
                {
                    if(auto found = std::find_if(
                        m_Systems.begin(),
                        m_Systems.end(),
                        [](const std::shared_ptr<UISystem>& _System)->bool{return std::dynamic_pointer_cast<Type>(_System) != nullptr;}); found != m_Systems.end())
                    {
                        return dynamic_cast<Type*>((*found).get());
                    }

                    return nullptr;
                }

                //------------------------------------------------------------------------------------------------------
                // nodes API
                //------------------------------------------------------------------------------------------------------
                void next_normal_style (const UIStyle&);
                void next_hovered_style(const UIStyle&);
                void next_pressed_style(const UIStyle&);

                std::string next_id(const std::string_view);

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

                bool is_next_node_normal_style_overriden () const;
                bool is_next_node_hovered_style_overriden() const;
                bool is_next_node_pressed_style_overriden() const;

                bool is_current_node_selected(const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_hovered(const UINode* _Node = nullptr) const;
                bool does_current_node_has_modifier(const ApplicationPlatformBackendKeyModifier::Modifier& _Modifier, const UINode* _Node = nullptr);
                
                bool is_current_node_mouse_down(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_pressed(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_released(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_double_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node = nullptr) const;
                
                bool is_current_node_key_pressed(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
                bool is_current_node_key_clicked(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);
                bool is_current_node_key_down(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node = nullptr);

                bool is_current_node_mouse_down(const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_pressed(const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_released(const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_clicked(const UINode* _Node = nullptr) const;
                bool is_current_node_mouse_double_clicked(const UINode* _Node = nullptr) const;

                bool is_current_node_key_pressed(const UINode* _Node = nullptr);
                bool is_current_node_key_clicked(const UINode* _Node = nullptr);
                bool is_current_node_key_down(const UINode* _Node = nullptr);

                gs_2d_boxf current_bounding_box(const UINode* _Node = nullptr) const;
                gs_vec2f   current_maximum_size(const UINode* _Node = nullptr) const;
                gs_vec2f   current_minimum_size(const UINode* _Node = nullptr) const;

                std::shared_ptr<RenderingQueue2D>& renderer() const
                {
                    if(m_Renderer == nullptr)
                        m_Renderer = Frenchie::Application::App::push_layer<RenderingQueue2D>();
                    return m_Renderer;
                }

                template<typename Type = UINode>
                Type* rendering_stack_top() const
                {
                    return dynamic_cast<Type*>(!m_Stack.empty() ? m_Stack[m_Stack.size() - 1] : nullptr);
                }

                template<typename Type = UINode>
                Type* rendered_stack_top() const
                {
                    return dynamic_cast<Type*>(!m_Queue.empty() ? m_Queue[m_Queue.size() - 1] : nullptr);
                }

                UISkin& skin() const
                {
                    return m_Skin;
                }

                //------------------------------------------------------------------------------------------------------
                // nodes API
                //------------------------------------------------------------------------------------------------------
                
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

                // widgets
                void label(
                    const std::string_view _ID,
                    const std::string&     _Text           = "Default text",
                    const int              _MaximumSymbols = gs_huge<int>());
                
                bool push_button  (const std::string_view _ID, const std::string& _Label = "Button");
                bool menu_button  (const std::string_view _ID, const std::string& _Label = "Button");

                bool check_box    (const std::string_view _ID, bool* _Checked);
                bool radio_button (const std::string_view _ID, bool* _Checked);
                bool slider_button(const std::string_view _ID, bool* _Checked);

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
                void progressbar_default (std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

                template<typename Type>
                void progressbar_circular(std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

                template<typename Type>
                void input_scalar_slider(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);

                template<typename Type>
                void input_scalar(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);

                std::pair<int, int> absorb_text(const std::string_view _Text);
                std::string_view request_text(const std::pair<int, int>&);

            private:
                mutable std::string                                    m_Text;
                mutable UISkin                                         m_Skin;
                mutable std::map<std::string, std::shared_ptr<UINode>> m_Cache;
                mutable std::vector<UINode*>                           m_Stack;
                mutable std::vector<UINode*>                           m_Queue;
                mutable std::vector<UINode*>                           m_Tree;
                mutable std::vector<std::shared_ptr<UISystem>>         m_Systems;
                mutable std::shared_ptr<RenderingQueue2D>              m_Renderer;
            };
        }

        std::shared_ptr<Frenchie::Application::UserInterface::UIController> GUI();
    }
}