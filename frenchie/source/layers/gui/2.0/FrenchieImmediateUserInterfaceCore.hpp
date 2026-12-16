#pragma once

// Application
#include <FrenchieApplication.hpp>
#include <FrenchieRenderingQueue2DLayer.hpp>

// STL
#include <algorithm>
#include <iostream>
#include <memory>
#include <map>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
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
                | UINodeSettings_ScrollableByWheel
                | UINodeSettings_HorizontalAlignment_Center
                | UINodeSettings_VerticalAlignment_Center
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
                UINodeEvents_Other              = 1 << 9,
            };

            enum UINodeHover_ : int
            {
                UINodeHover_None    = 0,
                UINodeHover_Hovered = 1
            };

            enum UISkinColors_ : int
            {
                UISkinColors_Begin,

                // text/labels
                UISkinColors_Text = UISkinColors_Begin,

                UISkinColors_Gizmos,

                // layouts
                UISkinColors_LayoutsBorder,
                UISkinColors_LayoutsBackground,

                // buttons
                UISkinColors_ButtonsBorder,
                UISkinColors_ButtonsBackgroundDefault,
                UISkinColors_ButtonsBackgroundHovered,
                UISkinColors_ButtonsBackgroundPressed,

                // progress bars
                UISkinColors_ProgressBarsBorder,
                UISkinColors_ProgressBarsBackgroundDefault,
                UISkinColors_ProgressBarsBackgroundHovered,
                UISkinColors_ProgressBarsBackgroundPressed,

                // controlls
                UISkinColors_ControllsBorder,
                UISkinColors_ControllsBackgroundDefault,
                UISkinColors_ControllsBackgroundSelected,

                UISkinColors_End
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

                float    width () const { return Width; }
                float    radius() const { return Radius;}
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
                float                           size()  const { return Size;}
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
                UISkin()
                {
                    Colors.resize(UISkinColors_End);

                    Colors[UISkinColors_Text                         ] = gs_color_rgb(255, 255, 255);

                    Colors[UISkinColors_Gizmos                       ] = gs_color_rgba(32, 32, 255, 128);

                    Colors[UISkinColors_LayoutsBorder                ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_LayoutsBackground            ] = gs_color_rgb(128, 128, 128);

                    Colors[UISkinColors_ButtonsBorder                ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ButtonsBackgroundDefault     ] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ButtonsBackgroundHovered     ] = gs_color_rgb(164, 164, 164);
                    Colors[UISkinColors_ButtonsBackgroundPressed     ] = gs_color_rgb(64, 64, 64);

                    Colors[UISkinColors_ProgressBarsBorder           ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ProgressBarsBackgroundDefault] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ProgressBarsBackgroundHovered] = gs_color_rgb(164, 164, 164);
                    Colors[UISkinColors_ProgressBarsBackgroundPressed] = gs_color_rgb(64, 64, 64);

                    Colors[UISkinColors_ControllsBorder              ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ControllsBackgroundDefault   ] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ControllsBackgroundSelected  ] = gs_color_rgb(164, 164, 164);
                }       

                ~UISkin(){}

                struct UINodeSkin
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
                };

                UINodeSkin labels() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                UINodeSkin layouts() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(Colors[UISkinColors_Text], FontHeight, FontRef)),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                UINodeSkin buttons() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundHovered), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundPressed), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                UINodeSkin progress_bars() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundHovered), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundPressed), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                UINodeSkin controlls() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), Colors[UISkinColors_ControllsBorder]),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundSelected), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ControllsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundSelected), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ControllsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }
            
                gs_color& color(const int _Color) const
                {
                    return Colors[gs_clamp<int>(_Color, (int)UISkinColors_Begin, (int)UISkinColors_End - 1)];
                }

                float& border_width() const
                {
                    return (BorderWidth = gs_clamp(BorderWidth, border_width_minimum(), border_width_maximum()));
                }

                float border_width_minimum() const
                {
                    return 1.f;
                }

                float border_width_maximum() const
                {
                    return 4.f;
                }

                float& border_radius() const
                {
                    return (BorderRadius = gs_clamp(BorderRadius, border_radius_minimum(), border_radius_maximum()));
                }

                float border_radius_minimum() const
                {
                    return 16.f;
                }

                float border_radius_maximum() const
                {
                    return 32.f;
                }

                float& font_height() const
                {
                    return (FontHeight = gs_clamp(FontHeight, font_height_minimum(), font_height_maximum()));
                }

                float font_height_minimum() const
                {
                    return font().SizeInPixels * 0.5f;
                }

                float font_height_maximum() const
                {
                    return font().SizeInPixels * 2.f;
                }

                ApplicationRenderingBackendFont font() const
                {
                    return FontRef.is_null() ? Frenchie::Application::ApplicationRenderingBackend::get_default_font() : FontRef;
                }

                std::string color_name(const int _Color) const
                {
                    switch (_Color)
                    {
                    case UISkinColors_Text:
                        return "Text";
                    case UISkinColors_Gizmos:
                        return "Gizmos";
                    case UISkinColors_LayoutsBorder:
                        return "Layouts border";
                    case UISkinColors_LayoutsBackground:
                        return "Layouts background";
                    case UISkinColors_ButtonsBorder:
                        return "Buttons border";
                    case UISkinColors_ButtonsBackgroundDefault:
                        return "Buttons background default";
                    case UISkinColors_ButtonsBackgroundHovered:
                        return "Buttons background hovered";
                    case UISkinColors_ButtonsBackgroundPressed:
                        return "Buttons background pressed";
                    case UISkinColors_ProgressBarsBorder:
                        return "Progress bars border";
                    case UISkinColors_ProgressBarsBackgroundDefault:
                        return "Progress bars background default";
                    case UISkinColors_ProgressBarsBackgroundHovered:
                        return "Progress bars background hovered";
                    case UISkinColors_ProgressBarsBackgroundPressed:
                        return "Progress bars background pressed";
                    case UISkinColors_ControllsBorder:
                        return "Controlls border";
                    case UISkinColors_ControllsBackgroundDefault:
                        return "Controlls background default";
                    case UISkinColors_ControllsBackgroundSelected:
                        return "Controlls background selected";
                    }

                    return "Unknown color";
                }

            private:
                mutable std::vector<gs_color>           Colors;
                mutable float                           BorderWidth {1.f};
                mutable float                           BorderRadius{16.f};
                mutable float                           FontHeight  {24.f};
                mutable ApplicationRenderingBackendFont FontRef;
            };

            class  UINode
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
                virtual void measure  ();
                virtual void layout   ();
                virtual void render   ();
                virtual void gizmos   ();
                virtual void events   ();
                virtual bool intercept();
                virtual void restore  ();
                
                int  depth() const;
                void enable();
                void disable();
                bool enabled() const;

                float get_maximum_border_width()  const;
                float get_maximum_border_radius() const;
                float get_maximum_font_size()   const;

                virtual gs_2d_boxf get_clipping_box() const;
                gs_2d_boxf       get_visible_box() const;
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
                mutable gs_vec4f   Padding {gs_vec4f(0.f)};
                mutable gs_vec4f   Margin  {gs_vec4f(0.f)};

            private:
                mutable std::string        ID;
                mutable bool               Enabled{true};
                mutable UINode*            Parent {nullptr};
                mutable UINode*            Scope  {nullptr};
                mutable int                Order  {UINodeRenderingOrder_Main};
            };

            struct UIEvent
            {
                UINode* Node  {nullptr};
                int     Events{UINodeEvents_None};
            };

            class  UISystem
            {
            public:
                UISystem(){}
                virtual ~UISystem(){}
                virtual void execute(){}
            };

            class  UIController : public Frenchie::Application::Layer
            {
            public:
                UIController();
                virtual ~UIController();
                virtual bool awake() override;
                virtual bool allows_multiple_instances() const override;
                virtual void frame_start() override;
                virtual void frame_input() override;
                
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

                size_t count_children_of(const UINode* _Node);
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

                UISkin& skin() const;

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
    }
}