#include <FrenchieImmediateUserInterfaceLayouts.hpp>
#include <FrenchieImmediateUserInterfaceWidgets.hpp>
#include <FrenchieImmediateUserInterfaceHelpers.hpp>

// STL
#include <functional>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            struct UIScroll final
            {
                UIScroll(){}
                ~UIScroll(){}

                void setup(const float _Viewport, const float _Contents)
                {
                    float ratio  = gs_clamp<float>(Ratio, gs_epsilon<float>(), gs_huge<float>());
                    float offset = gs_clamp<float>(Offset, 0.f, gs_huge<float>());

                    Ratio    = gs_max(gs_abs(_Viewport), 1.f) / gs_max(gs_abs(_Contents), 1.f);
                    Scale    = 1.f / Ratio;
                    Offset   = Ratio / ratio * offset;
                    Viewport = _Viewport;
                }

                float get_slider_size() const
                {
                    return gs_clamp<float>(Viewport * Ratio, gs_epsilon<float>(), Viewport);
                }

                float get_slider_offset() const
                {
                    return Offset;
                }

                float get_slider_position() const
                {
                    return Offset * Scale;
                }

                void set_slider_offset(const float _Value)
                {
                    Offset = gs_clamp(_Value, 0.f, Viewport - get_slider_size());
                }

                float get_slider_offset_ratio() const
                {
                    return Ratio;
                }

                float get_slider_offset_scale() const
                {
                    return Scale;
                }

                bool is_scrollable() const
                {
                    return Ratio < 1.f;
                }

            private:
                float Ratio    {1.f};
                float Scale    {1.f};
                float Offset   {0.f};
                float Viewport {0.f};
            };
        
            void render_close_button(UINode* _Target, const gs_2d_boxf& _ButtonBox)
            {
                if(_Target == nullptr)
                    return;

                const auto styles  = controller()->skin().buttons();
                const bool hovered = _ButtonBox.contains(controller()->renderer()->get_cursor_postion());
                const bool pressed = hovered && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down();

                auto buttonStyle = pressed ? styles.PressedStyle
                    : hovered ? styles.HoveredStyle
                            : styles.NormalStyle;

                // border
                controller()->renderer()->push_rectangle_filled(
                    _ButtonBox.Min,
                    _ButtonBox.Max,
                    buttonStyle.Border.color(),
                    controller()->renderer()->calculate_transform_matrix((float)_Target->depth()),
                    buttonStyle.Border.radius());

                // background
                controller()->renderer()->push_rectangle_filled(
                    _ButtonBox.Min + 1.f,
                    _ButtonBox.Max - 1.f,
                    buttonStyle.Background.color(),
                    controller()->renderer()->calculate_transform_matrix((float)_Target->depth()),
                    buttonStyle.Border.radius(),
                    buttonStyle.Background.texture());
                
                gs_vec2f lineVector = _ButtonBox.size() * 0.25f;
                        
                controller()->renderer()->push_line(
                    _ButtonBox.center() + gs_vec2f(-lineVector.x, -lineVector.y),
                    _ButtonBox.center() + gs_vec2f(+lineVector.x, +lineVector.y),
                    1.f,
                    buttonStyle.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)_Target->depth()));

                controller()->renderer()->push_line(
                    _ButtonBox.center() + gs_vec2f(+lineVector.x, -lineVector.y),
                    _ButtonBox.center() + gs_vec2f(-lineVector.x, +lineVector.y),
                    1.f,
                    buttonStyle.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)_Target->depth()));
            }
        }
    }
}

// UIPanel
class UIPanel : public UINode
{
public:
    UIPanel(std::string_view _ID);
    virtual ~UIPanel();
    virtual void measure() override;
    virtual void layout () override;
};

// UIScrollArea
class UIScrollArea : public UIPanel
{
public:
    UIScrollArea(std::string_view _ID);
    virtual ~UIScrollArea();

    virtual void measure() override;
    virtual void layout() override;
    virtual void gizmos() override;
    virtual void events() override;
    virtual bool intercept() override;

    UIScroll   VerticalScroll;
    gs_2d_boxf VerticalScrollBar;
    gs_2d_boxf VerticalScrollBarSlider;
    bool       VerticalScrollBarSliderMoves{false};
    float      VerticalScrollBarSliderPreviousOffset{0.f};

    UIScroll   HorizontalScroll;
    gs_2d_boxf HorizontalScrollBar;
    gs_2d_boxf HorizontalScrollBarSlider;
    bool       HorizontalScrollBarSliderMoves{false};
    float      HorizontalScrollBarSliderPreviousOffset{0.f};

    mutable std::optional<float> PrevMinimumWidth {std::optional<float>()};
    mutable std::optional<float> PrevMinimumHeight{std::optional<float>()};
    mutable std::optional<float> PrevMaximumWidth {std::optional<float>()};
    mutable std::optional<float> PrevMaximumHeight{std::optional<float>()};
};

// UIVerticalStack
class UIVerticalStack : public UIPanel
{
public:
    UIVerticalStack(std::string_view _ID);
    virtual ~UIVerticalStack();
    virtual void measure() override;
    virtual void layout() override;

    mutable std::optional<float> PrevMinimumWidth {std::optional<float>()};
    mutable std::optional<float> PrevMaximumWidth {std::optional<float>()};
};

// UIHorizontalStack
class UIHorizontalStack : public UIPanel
{
public:
    UIHorizontalStack(std::string_view _ID);
    virtual ~UIHorizontalStack();
    virtual void measure() override;
    virtual void layout() override;

    mutable std::optional<float> PrevMinimumHeight{std::optional<float>()};
    mutable std::optional<float> PrevMaximumHeight{std::optional<float>()};
};

// UIGridPlace
class UIGridPlace : public UIPanel
{
public:
    UIGridPlace(std::string_view _ID);
    virtual ~UIGridPlace();
    int Row   {0};
    int Column{0};
};

// UIGrid
class UIGrid : public UIPanel
{
public:
    UIGrid(std::string_view _ID);
    virtual ~UIGrid();
    virtual void layout () override;

    std::vector<gs_2d_boxf> Cells     {std::vector<gs_2d_boxf>()};
    std::vector<gs_2d_boxf> CellsCache{std::vector<gs_2d_boxf>()};
    int                     ColsCount {4};
    int                     RowsCount {4};
};

// UITabHeader
class UITabHeader final : public UINode
{
public:
    explicit UITabHeader(std::string_view _ID);
    virtual ~UITabHeader();
    virtual void layout() override;
    virtual void render() override;

    std::pair<int, int> Label;
    bool*               Opened{nullptr};
    bool                Active{false};
    gs_2d_boxf          ButtonBox;
};

// UITabPage
class UITabPage final : public UIPanel
{
public:
    explicit UITabPage(std::string_view _ID);
    virtual ~UITabPage();
    virtual void render() override;
};

// UITabs
class UITabs final : public UINode
{
public:
    explicit UITabs(std::string_view _ID);
    virtual ~UITabs();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    virtual bool intercept() override;
    virtual void save() override;
    virtual void load() override;
    virtual gs_2d_boxf get_clipping_box() const override;
    void select_tab(UINode* _Header);
    bool is_tab_active(const UINode* _Header) const;

private:
    gs_2d_boxf HeadersBox;
    gs_2d_boxf PagesBox;
    UINode*    ActiveTab{nullptr};

    UIScroll   HorizontalScroll;
    gs_2d_boxf HorizontalScrollBar;
    gs_2d_boxf HorizontalScrollBarSlider;
    bool       HorizontalScrollBarSliderMoves{false};
    float      HorizontalScrollBarSliderPreviousOffset{0.f};
};

// UIWindowHeader
class UIWindowHeader final : public UINode
{
public:
    explicit UIWindowHeader(std::string_view _ID);
    virtual ~UIWindowHeader();
    virtual void layout() override;
    virtual void render() override;
    virtual void events() override;

    std::pair<int, int> Label;
    bool*               Opened{nullptr};
    gs_2d_boxf          ButtonBox;
};

// UIWindowPage
class UIWindowPage final : public UIVerticalStack
{
public:
    explicit UIWindowPage(std::string_view _ID);
    virtual ~UIWindowPage();
    virtual void render() override;
};

// UIWindow
class UIWindow final : public UINode
{
public:
    explicit UIWindow(std::string_view _ID);
    virtual ~UIWindow();
    virtual void layout() override;
    virtual void save() override;
    virtual void load() override;
private:
    gs_2d_boxf HeadersBox;
    gs_2d_boxf PagesBox;
};

// UIPopup
class UIPopup : public UIScrollArea
{
public:
    UIPopup(std::string_view _ID);
    virtual ~UIPopup();
    virtual void render() override;
    virtual void layout() override;
    bool     Shown{false};
    UIPopup* Child{nullptr};
};

// UIPopupBar
class UIPopupBar final : public UIScrollArea
{
public:
    UIPopupBar(std::string_view _ID);
    virtual ~UIPopupBar();
    virtual void layout() override;
};

// UIPopupButton
class UIPopupButton : public UINode
{
public:
    UIPopupButton(const std::string_view _ID);
    virtual ~UIPopupButton();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    std::pair<int, int> Label;
};

// UIPopupAction
class UIPopupAction : public UIPopupButton
{
public:
    UIPopupAction(const std::string_view _ID);
    virtual ~UIPopupAction();
    virtual void render() override;
    virtual void events() override;
};

// UITree
class UITree : public UIPanel
{
public:
    UITree(const std::string_view _ID) : UIPanel(_ID){}
    virtual ~UITree(){}

    virtual void measure() override
    {
        //UIPanel::measure();

        UINode::measure();

        std::string_view text            = controller()->request_text(Label);
        UIStyle          style           = render_request_node_style(this);
        gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), style.Font.size(), style.Font.font());
        float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

        Padding = gs_clamp(Padding, compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>()));
        Margin  = gs_clamp(Margin, compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>()));

        ContentBox = gs_2d_boxf(
            ContentBox.Min - gs_vec2f(0.f, textLineHeight) - gs_vec2f(Margin.y, Margin.x) * 2.f,
            ContentBox.Max + gs_vec2f(textBoundingBox.width() + textLineHeight * 2.f, 0.f) + gs_vec2f(Margin.z, Margin.w) * 2.f);

        MinimumSize       = ContentBox.size();
        MaximumSize       = MinimumSize;
        State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

        gs_2d_boxf marginBox  = compute_margin_box(State.BoundingBox, Margin);

        Title = gs_2d_boxf(
            marginBox.Min,
            marginBox.Min + gs_vec2f(textBoundingBox.width() + textLineHeight * 2.f, textLineHeight));

        Icon = gs_2d_boxf(
            gs_vec2f(Title.Min.x, Title.center().y) - style.Font.size() * 0.5f,
            gs_vec2f(Title.Min.x, Title.center().y) + style.Font.size() * 0.5f);
    }

    virtual void layout() override
    {
        layout_nodes_as_scroll_area(
            this,
            gs_2d_boxf(
                State.BoundingBox.Min + gs_vec2f(0.f, Title.height()),
                State.BoundingBox.Max),
            gs_vec2f(0.f, 0.f),
            Padding * 2.f,
            Margin * 2.f);
    }

    virtual void render() override
    {
        auto label = controller()->request_text(Label);
        auto style = render_request_node_style(this, Title);

        // fill
        gs_2d_boxf titleBox = gs_2d_boxf(Title.Min, Title.Max, Icon.Min, Icon.Max);

        titleBox = gs_2d_boxf(
            titleBox.Min - style.Border.radius() * 0.5f,
            titleBox.Max + style.Border.radius() * 0.5f);

        controller()->renderer()->push_rectangle_filled(
            titleBox.Min + style.Border.width(),
            titleBox.Max - style.Border.width(),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // button
        controller()->renderer()->push_rectangle(
            Icon.Min,
            Icon.Max,
            style.Font.color(),
            gs_max(style.Border.width() * 0.5f, 1.f),
            controller()->renderer()->calculate_transform_matrix((float)depth()));

        controller()->renderer()->push_line(
            gs_vec2f(Icon.Min.x + 4.f, Icon.center().y),
            gs_vec2f(Icon.Max.x - 4.f, Icon.center().y),
            gs_max(style.Border.width() * 0.5f, 1.f),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()));

        if(!Opened)
        {
            controller()->renderer()->push_line(
                gs_vec2f(Icon.center().x, Icon.Min.y + 4.f),
                gs_vec2f(Icon.center().x, Icon.Max.y - 4.f),
                gs_max(style.Border.width() * 0.5f, 1.f),
                style.Font.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()));
        }

        // text
        gs_2d_boxf textBoundingBox = controller()->renderer()->calculate_bounding_box(
            label.begin(),
            label.end(),
            style.Font.size(),
            style.Font.font());

        controller()->renderer()->push_text_wrapped(
            gs_clamp(
                gs_vec2f(Icon.Max.x + Icon.width(), (Title.center() - textBoundingBox.size() * 0.5f).y),
                Title.Min + style.Border.width(),
                Title.Max - style.Border.width()),
            label.begin(),
            label.end(),
            Title,
            style.Font.size(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos() override
    {
        // render lines
        auto style = render_request_node_style(this, Title);

        if(Config & UITreeSettrings_RenderLines)
        {
            controller()->foreach_node_of(this, [&](const UINode* _Node)
            {
                const UITree* treeNode =
                    dynamic_cast<const UITree*>(_Node);

                if(treeNode == nullptr)
                    return;

                gs_2d_linef line = gs_2d_linef(
                    gs_vec2f(Icon.center().x, Icon.Max.y),
                    gs_vec2f(Icon.center().x, treeNode->Icon.center().y));

                controller()->renderer()->push_line(
                    line.P1,
                    line.P2,
                    style.Border.width() * 0.5f,
                    style.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));

                controller()->renderer()->push_line(
                    line.P2,
                    gs_vec2f(treeNode->Icon.Min.x, treeNode->Icon.center().y),
                    style.Border.width() * 0.5f,
                    style.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                    line);
            });
        }
    }

    virtual void events() override
    {
        if(!get_visible_box().clip_with(Title).contains(controller()->renderer()->get_cursor_postion()))
            return;
            
        if((Config & UITreeSettrings_OpenOnClick) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked())
            Opened = !Opened;
        else if((Config & UITreeSettrings_OpenOnDoubleClick) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked())
            Opened = !Opened;
    }

    std::pair<int,int> Label;
    bool               Opened{false};
    int                Config{UITreeSettrings_Defaults};

private:
    gs_2d_boxf Icon;
    gs_2d_boxf Title;
};

// UIInputString
template<bool Multiline = true>
class UIInputString : public UIScrollArea
{
public:

    UIInputString(const std::string_view _ID) : UIScrollArea(_ID)
    {
        State.BoundingBox =
            Multiline ?
                gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(512.f, 512.f)) :
                    gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 64.f));
    }

    virtual ~UIInputString(){}

    virtual void measure () override
    {
        Edited = (Events != UINodeEvents_None) && Edited;

        // measure self
        UIScrollArea::measure();

        if(TextRef == nullptr)
            return;
        
        gs_2d_boxf marginBox  = compute_margin_box(State.BoundingBox, Margin);
        gs_2d_boxf paddingBox = compute_margin_box(marginBox, Padding);
        UIStyle    style      = render_request_node_style(this);
        
        if(!Multiline)
        {
            MinimumSize       = gs_vec2f(MinimumSize.x, compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
            MaximumSize       = gs_vec2f(MaximumSize.x, compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
            State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
        }

        gs_2d_boxf textBoundingBox(gs_vec2f(0.f), gs_vec2f(0.f));

        controller()->renderer()->push_text(
            gs_vec2f(0.f),
            (*TextRef).begin(),
            (*TextRef).end(),
            style.Font.size(),
            style.Font.color(),
            gs_mat4f(1.f),
            style.Font.font(),
            true,
            [&textBoundingBox](
                const gs_2d_boxf&   _SymbolBoundingBox,
                const gs_vec2f&     _CursorPosition,
                const int&,
                const unsigned int&)
            {
                gs_vec2f minimum(
                    gs_min(_SymbolBoundingBox.Min.x, _CursorPosition.x),
                    gs_min(_SymbolBoundingBox.Min.y, _CursorPosition.y));
                gs_vec2f maximum(
                    gs_max(_SymbolBoundingBox.Max.x, _CursorPosition.x),
                    gs_max(_SymbolBoundingBox.Max.y, _CursorPosition.y));

                textBoundingBox = gs_2d_boxf(
                    gs_vec2f(
                        gs_min(textBoundingBox.Min.x, minimum.x),
                        gs_min(textBoundingBox.Min.y, minimum.y)),
                    gs_vec2f(
                        gs_max(textBoundingBox.Max.x, maximum.x),
                        gs_max(textBoundingBox.Max.y, maximum.y)));
            },
            SymbolChanger);

        if(!Multiline)
        {
            TextPosition =
                gs_vec2f(paddingBox.Min.x, paddingBox.center().y - textBoundingBox.height() * 0.5f) +
                    gs_vec2f(-HorizontalScroll.get_slider_position(), 0.f);

            ContentBox = gs_2d_boxf(
                State.BoundingBox.Min - gs_vec2f(Margin.y, 0.f),
                State.BoundingBox.Min + textBoundingBox.size() + gs_vec2f(Margin.z, 0.f));
        }
        else
        {
            TextPosition =
                paddingBox.Min +
                    gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position());

            ContentBox = gs_2d_boxf(
                State.BoundingBox.Min - gs_vec2f(Margin.y, Margin.x),
                State.BoundingBox.Min + textBoundingBox.size() + gs_vec2f(Margin.z, Margin.w));
        }
    }

    virtual void render () override
    {
        // render text
        std::string& text        = *TextRef;
        UIStyle      style       = render_request_node_style(this);
        float        fontScale   = style.Font.font().get_scale(style.Font.size());
        gs_2d_boxf   clippingBox = get_clipping_box();

        // border
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // text
        controller()->renderer()->push_clip_box(
            gs_2d_boxf(
                clippingBox.Min + get_maximum_border_width(),
                clippingBox.Max - get_maximum_border_width()));

        CursorRenderingData.CursorPosition = TextPosition;
        CursorRenderingData.HoveredSymbolUtf8CursorPosition.reset();

        // render text
        if(text.empty())
        {
            // restore text rendering data
            CursorRenderingData.HoveredSymbolBoundingBox        = gs_2d_boxf(TextPosition, TextPosition);
            CursorRenderingData.HoveredSymbolUtf8CursorPosition = 0;

            // restore widget state
            Cursor.setup(0, 0, text);
        }
        else
        {
            // render text
            controller()->renderer()->push_text(
                TextPosition,
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Font.font(),
                false,
                [&](const gs_2d_boxf& _CurrentSymbolBoundingBox, const gs_vec2f& _CursorPosition, const int& _Utf8IteratorPosition, const unsigned int&)
                {
                    // calculate hovered symbol position and bounding box
                    if(_CurrentSymbolBoundingBox.contains(controller()->renderer()->get_cursor_postion()))
                    {
                        CursorRenderingData.HoveredSymbolBoundingBox        = _CurrentSymbolBoundingBox;
                        CursorRenderingData.HoveredSymbolUtf8CursorPosition = _Utf8IteratorPosition;
                    }

                    // calculate cursor geometrical position
                    if(Cursor.get_left() == _Utf8IteratorPosition)
                        CursorRenderingData.CursorPosition = _CursorPosition;
                },
                SymbolChanger);
        }

        // render selection bounding box
        if(Cursor.has_selection(text))
        {
            controller()->renderer()->push_text(
                TextPosition,
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Font.font(),
                true,
                [&](const gs_2d_boxf&, const gs_vec2f& _CursorPosition, const int& _Utf8IteratorPosition, const unsigned int& _Symbol)
                {
                    if(_Utf8IteratorPosition >= Cursor.get_left() && _Utf8IteratorPosition <= Cursor.get_right())
                    {
                        controller()->renderer()->push_rectangle_filled(
                            _CursorPosition,
                            _CursorPosition + gs_vec2f(
                                (style.Font.font().contains_glyph(_Symbol) ? style.Font.font().retrieve_glyph(_Symbol).Advance * fontScale : 0.f),
                                style.Font.size()),
                            gizmo_color(),
                            controller()->renderer()->calculate_transform_matrix((float)depth()));
                    }
                },
                SymbolChanger);
        }

        // render hovered symbol bounding box
        if(is_current_node_mouse_hovered(this) && CursorRenderingData.HoveredSymbolBoundingBox.has_value())
        {
            controller()->renderer()->push_rectangle_filled(
                CursorRenderingData.HoveredSymbolBoundingBox.value().Min,
                CursorRenderingData.HoveredSymbolBoundingBox.value().Max,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()));
            CursorRenderingData.HoveredSymbolBoundingBox.reset();
        }

        // render cursor
        if(is_current_node_selected(this))
        {
            if(CursorAnimtionTimer == Frenchie::Core::Clock::TimePoint())
                CursorAnimtionTimer = Frenchie::Core::Clock::tic();

            double renderCursorTime = Frenchie::Core::Clock::elapsed<Frenchie::Core::Clock::Milliseconds>(CursorAnimtionTimer, Frenchie::Core::Clock::tic());
            bool   renderCursor     = false;

            if(renderCursorTime > 300)
            {
                if(renderCursorTime < 700)
                    renderCursor = true;
                else
                    CursorAnimtionTimer = Frenchie::Core::Clock::TimePoint();
            }

            if(renderCursor || is_current_node_key_down(this) || is_current_node_mouse_down(this))
            {
                controller()->renderer()->push_rectangle_filled(
                    CursorRenderingData.CursorPosition,
                    CursorRenderingData.CursorPosition + gs_vec2f(4.f, style.Font.size()),
                    style.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)depth()));
            }
        }

        controller()->renderer()->pop_clip_box();
    }

    virtual void gizmos () override
    {
        if(Multiline)
            UIScrollArea::gizmos();
    }

    virtual void events () override
    {
        Events |= UINodeEvents_Other;

        if(catch_textual_events())
        {
            adjust_scroll_bar();
            Events = UINodeEvents_Other;
        }

        if((Config & UIInputStringSettings_ReturnTrueOnEnter))
        {
            if(!Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_Enter))
                Edited   = false;
            else
                Selected = false;
        }
        else if(!(Config & UIInputStringSettings_ReturnTrueOnEdit))
        {
            Edited = false;
        }

        if(Multiline && Events == UINodeEvents_None)
            UIScrollArea::events();
    }

    bool catch_textual_events()
    {
        if(TextRef == nullptr)
            return false;

        auto filterText = [&](const std::string& _Text)->std::string
        {
            std::string filtered;

            for(auto symbol : _Text)
            {
                unsigned int character =
                    static_cast<unsigned int>(symbol);

                if(Multiline)
                {
                    if(Filter == nullptr || Filter(character))
                        filtered.push_back(symbol);
                }
                else
                {
                    if((Filter == nullptr || Filter(character)) && character != '\n')
                        filtered.push_back(symbol);
                }
            }

            return filtered;
        };

        // catch textual events
        const int cursorMovementInterval = 80; // TODO: this MUST BE a setting !!!

        // reset
        Edited = false;

        if(Config & UIInputStringSettings_NoInput)
            return false;

        if(
            (Config & UIInputStringSettings_StopEditOnEscape) &&
            Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_Escape))
        {
            Cursor.deselect();
            Cursor.setup(0, 0, *TextRef);
            Events   = UINodeEvents_None;
            Selected = false;
            return false;
        }

        // deselect
        if( Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_Escape) ||
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            if(!CursorRenderingData.HoveredSymbolUtf8CursorPosition.has_value())
            {
                Cursor.deselect();
                return true;
            }
        }

        // setup cursor postion
        if( Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed() ||
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
        {
            if(CursorRenderingData.HoveredSymbolUtf8CursorPosition.has_value())
            {
                if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
                {
                    Cursor.set_left(CursorRenderingData.HoveredSymbolUtf8CursorPosition.value(), *TextRef);
                    Cursor.set_right(CursorRenderingData.HoveredSymbolUtf8CursorPosition.value(), *TextRef);
                }

                if(Selected && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
                {
                    std::cout << "I AM HERE !!! \n";
                    Cursor.set_right(CursorRenderingData.HoveredSymbolUtf8CursorPosition.value(), *TextRef);
                }
            }

            if(Config & UIInputStringSettings_NoSelection)
                Cursor.deselect();

            return true;
        }

        // move cursor
        if( Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow)  ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow) ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow)    ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow))
        {
            if(Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow))
                Cursor.move_left(*TextRef);
            else if(Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow))
                Cursor.move_right(*TextRef);
            else if(Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow))
                Cursor.move_up(*TextRef);
            else if(Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow))
                Cursor.move_down(*TextRef);

            if(Config & UIInputStringSettings_NoSelection)
                Cursor.deselect();

            return true;
        }

        if( Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow)  ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow) ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow)    ||
            Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow))
        {
            if(CursorMovementTimer == Frenchie::Core::Clock::TimePoint())
            {
                CursorMovementTimer = Frenchie::Core::Clock::tic();
            }
            else if(Frenchie::Core::Clock::elapsed<Frenchie::Core::Clock::Milliseconds>(CursorMovementTimer, Frenchie::Core::Clock::tic()) > cursorMovementInterval)
            {
                if(Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow))
                    Cursor.move_left(*TextRef);
                else if(Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow))
                    Cursor.move_right(*TextRef);
                else if(Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow))
                    Cursor.move_up(*TextRef);
                else if(Frenchie::Application::ApplicationPlatformBackend::is_key_hold(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow))
                    Cursor.move_down(*TextRef);

                CursorMovementTimer = Frenchie::Core::Clock::TimePoint();
            }
    
            if(Config & UIInputStringSettings_NoSelection)
                Cursor.deselect();

            return true;
        }

        // select all
        if( Frenchie::Application::ApplicationPlatformBackend::has_modifier(ApplicationPlatformBackendKeyModifier::ApplicationPlatformBackendKeyModifier_Ctrl) &&
            Frenchie::Application::ApplicationPlatformBackend::is_key_pressed (ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_A))
        {
            Cursor.select_all(*TextRef);
            if(Config & UIInputStringSettings_NoSelection)
                Cursor.deselect();
            return true;
        }

        // insert text
        if(Frenchie::Application::ApplicationPlatformBackend::has_input_text())
        {
            Cursor.insert(filterText(Frenchie::Application::ApplicationPlatformBackend::input_text()), *TextRef);
            Edited = true;
            return true;
        }

        // remove text
        if(Frenchie::Application::ApplicationPlatformBackend::is_key_released(Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_Backspace))
        {
            if(Cursor.has_selection(*TextRef))
                Cursor.remove_selection(*TextRef);
            else
                Cursor.remove_single_symbol(*TextRef);
            Edited = true;
            return true;
        }

        if(!(Config & UIInputStringSettings_NoClipBoard))
        {
            // copy
            if( Frenchie::Application::ApplicationPlatformBackend::has_modifier(ApplicationPlatformBackendKeyModifier::ApplicationPlatformBackendKeyModifier_Ctrl) &&
                Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_C))
            {
                Frenchie::Application::ApplicationPlatformBackend::set_clipboard_text(Cursor.get_selection(*TextRef));
                return true;
            }

            // paste
            if( Frenchie::Application::ApplicationPlatformBackend::has_modifier(ApplicationPlatformBackendKeyModifier::ApplicationPlatformBackendKeyModifier_Ctrl) &&
                Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_V))
            {
                Cursor.insert(filterText(Frenchie::Application::ApplicationPlatformBackend::get_clipboard_text()), *TextRef);
                Edited = true;
                return true;
            }
        }

        return false;
    }

    void adjust_scroll_bar()
    {
        const gs_2d_boxf marginBox      = compute_margin_box(State.BoundingBox, Margin);
        const gs_2d_boxf paddingBox     = compute_margin_box(marginBox, Padding);
        const gs_vec2f   cursorPosition = CursorRenderingData.CursorPosition;

        if(  Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_hold() &&
            !Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            const gs_vec2f mousePosition = controller()->renderer()->get_cursor_postion();

            const float horizontalOverflow =
                mousePosition.x < paddingBox.Min.x ? mousePosition.x - paddingBox.Min.x :
                mousePosition.x > paddingBox.Max.x ? mousePosition.x - paddingBox.Max.x : 0.f;
            const float verticalOverflow =
                mousePosition.y < paddingBox.Min.y ? mousePosition.y - paddingBox.Min.y :
                mousePosition.y > paddingBox.Max.y ? mousePosition.y - paddingBox.Max.y : 0.f;

            HorizontalScroll.set_slider_offset(
                HorizontalScroll.get_slider_offset() +
                horizontalOverflow * HorizontalScroll.get_slider_offset_ratio());
            VerticalScroll.set_slider_offset(
                VerticalScroll.get_slider_offset() +
                verticalOverflow * VerticalScroll.get_slider_offset_ratio());
            return;
        }
        const float horizontalOverflow =
            cursorPosition.x < paddingBox.Min.x ? cursorPosition.x - paddingBox.Min.x :
            cursorPosition.x > paddingBox.Max.x ? cursorPosition.x - paddingBox.Max.x : 0.f;
        const float verticalOverflow =
            cursorPosition.y < paddingBox.Min.y ? cursorPosition.y - paddingBox.Min.y :
            cursorPosition.y > paddingBox.Max.y ? cursorPosition.y - paddingBox.Max.y : 0.f;

        HorizontalScroll.set_slider_offset(
            HorizontalScroll.get_slider_offset() +
            horizontalOverflow * HorizontalScroll.get_slider_offset_ratio());
        VerticalScroll.set_slider_offset(
            VerticalScroll.get_slider_offset() +
            verticalOverflow * VerticalScroll.get_slider_offset_ratio());
    }

    class UTF8Cursor
    {
    public:

        // getters
        int get_left() const
        {
            return gs_min(m_Left, m_Right);
        }

        int get_right() const
        {
            return gs_max(m_Left, m_Right);
        }

        std::string get_selection(const std::string& _Text) const
        {
            if(!has_selection(_Text))
                return std::string();

            return std::string(
                _Text.begin() + m_Left,
                _Text.begin() + gs_clamp(move_cursor_right(m_Right, _Text), 0, (int)_Text.size()));
        }

        // setters
        void set_left(const int _Value, const std::string& _Text)
        {
            m_Left = gs_clamp<int>(_Value, 0, _Text.size());
        }

        void set_right(const int _Value, const std::string& _Text)
        {
            m_Right = gs_clamp<int>(_Value, 0, _Text.size());
        }

        // API
        void deselect()
        {
            m_Right = m_Left;
        }

        void setup(const int _Left, const int _Right, const std::string& _Text)
        {
            m_Left  = gs_clamp(_Left, 0, (int)_Text.size());
            m_Right = gs_clamp(_Right, 0, (int)_Text.size());
        }

        void move_left(const std::string& _Text)
        {
            m_Left  = UTF8Cursor::move_cursor_left(m_Left, _Text);
            m_Right = m_Left;
        }

        void move_right(const std::string& _Text)
        {
            m_Left  = UTF8Cursor::move_cursor_right(m_Left, _Text);
            m_Right = m_Left;
        }

        void move_up(const std::string& _Text)
        {
            m_Left  = UTF8Cursor::move_cursor_up(m_Left, _Text);
            m_Right = m_Left;
        }

        void move_down(const std::string& _Text)
        {
            m_Left  = UTF8Cursor::move_cursor_down(m_Left, _Text);
            m_Right = m_Left;
        }

        void remove_selection(std::string& _Text)
        {
            if(!has_selection(_Text))
                return;

            int first = m_Left;
            int last  = gs_abs(UTF8Cursor::move_cursor_right(m_Right, _Text) - m_Left);

            if(first >= 0 && last <= (int)_Text.size())
                _Text.erase(first, last);

            m_Right = m_Left;
        }

        void remove_single_symbol(std::string& _Text)
        {
            int previousCursorPosition = m_Left;
            m_Left     = UTF8Cursor::move_cursor_left(m_Left, _Text);
            m_Right    = m_Left;

            if(previousCursorPosition - m_Left > 0)
                _Text.erase(m_Left, previousCursorPosition - m_Left);
        }

        void select_all(const std::string& _Text)
        {
            m_Left  = 0;
            m_Right = (int)_Text.size();
        }

        void insert(const std::string& _Insertion, std::string& _Text)
        {
            remove_selection(_Text);

            if(m_Left < 0 || m_Left > _Text.size())
                return;

            _Text.insert(m_Left, _Insertion);
            for(int i = 0; i < (int)_Insertion.size(); i++)
                m_Left = UTF8Cursor::move_cursor_right(m_Left, _Text);
            m_Right = m_Left;
        }

        bool has_selection(const std::string& _Text) const
        {
            return
                gs_abs(m_Right - m_Left) > 0                 &&
                (m_Left  >= 0 && m_Left  <= (int)_Text.size()) &&
                (m_Right >= 0 && m_Right <= (int)_Text.size());
        }

    private:
        int m_Left {0};
        int m_Right{0};

        // service methods
        static int move_cursor_left(const int& _Cursor, const std::string& _Text)
        {
            if(_Text.empty())
                return 0;

            auto iterator = _Text.begin() + _Cursor;
            
            if(iterator != _Text.begin())
                Frenchie::Core::String::utf8_prior(iterator);
            
            return gs_clamp((int)(iterator - _Text.begin()), 0, gs_max((int)_Text.size(), 0));
        }

        static int move_cursor_right(const int& _Cursor, const std::string& _Text)
        {
            if(_Text.empty())
                return 0;

            if(_Cursor > (int)_Text.size())
                return gs_clamp(_Cursor, 0, gs_max((int)_Text.size(), 0));

            auto iterator = _Text.begin() + _Cursor;

            if(iterator != _Text.end())
                Frenchie::Core::String::utf8_next(iterator);
            
            return gs_clamp((int)(iterator - _Text.begin()), 0, gs_max((int)_Text.size(), 0));
        }

        static int move_cursor_up(const int& _Cursor, const std::string& _Text)
        {
            if(_Text.empty())
                return 0;

            const int Cursor = gs_clamp(_Cursor, 0, (int)_Text.size());
            auto cursor = _Text.begin() + Cursor;
            auto currentLineStart = cursor;

            while(currentLineStart > _Text.begin())
            {
                if(Frenchie::Core::String::utf8_prior(currentLineStart) == '\n')
                {
                    Frenchie::Core::String::utf8_next(currentLineStart);
                    break;
                }
            }

            if(currentLineStart == _Text.begin())
                return Cursor;

            int column = 0;
            for(auto iterator = currentLineStart; iterator < cursor; ++column)
                Frenchie::Core::String::utf8_next(iterator);

            auto previousLineEnd = currentLineStart;
            Frenchie::Core::String::utf8_prior(previousLineEnd);

            auto previousLineStart = previousLineEnd;
            while(previousLineStart > _Text.begin())
            {
                if(Frenchie::Core::String::utf8_prior(previousLineStart) == '\n')
                {
                    Frenchie::Core::String::utf8_next(previousLineStart);
                    break;
                }
            }

            auto target = previousLineStart;
            while(target < previousLineEnd && column > 0)
            {
                Frenchie::Core::String::utf8_next(target);
                --column;
            }

            return (int)(target - _Text.begin());
        }

        static int move_cursor_down(const int& _Cursor, const std::string& _Text)
        {
            if(_Text.empty())
                return 0;

            const int Cursor = gs_clamp(_Cursor, 0, (int)_Text.size());
            auto cursor = _Text.begin() + Cursor;
            auto currentLineStart = cursor;

            while(currentLineStart > _Text.begin())
            {
                if(Frenchie::Core::String::utf8_prior(currentLineStart) == '\n')
                {
                    Frenchie::Core::String::utf8_next(currentLineStart);
                    break;
                }
            }

            int column = 0;
            for(auto iterator = currentLineStart; iterator < cursor; ++column)
                Frenchie::Core::String::utf8_next(iterator);

            auto nextLineStart = cursor;
            bool foundNextLine = false;
            while(nextLineStart < _Text.end())
            {
                if(Frenchie::Core::String::utf8_next(nextLineStart) == '\n')
                {
                    foundNextLine = true;
                    break;
                }
            }

            if(!foundNextLine)
                return Cursor;

            auto nextLineEnd = nextLineStart;
            while(nextLineEnd < _Text.end())
            {
                if(Frenchie::Core::String::utf8_next(nextLineEnd) == '\n')
                {
                    Frenchie::Core::String::utf8_prior(nextLineEnd);
                    break;
                }
            }

            auto target = nextLineStart;
            while(target < nextLineEnd && column > 0)
            {
                Frenchie::Core::String::utf8_next(target);
                --column;
            }

            return (int)(target - _Text.begin());
        }
    };

    struct RendererCursor
    {
        gs_vec2f                  CursorPosition;
        std::optional<gs_2d_boxf> HoveredSymbolBoundingBox;
        std::optional<int>        HoveredSymbolUtf8CursorPosition;
    };

    UTF8Cursor                                  Cursor                      {UTF8Cursor()};
    RendererCursor                              CursorRenderingData         {RendererCursor()};
    Frenchie::Core::Clock::TimePoint            CursorAnimtionTimer         {Frenchie::Core::Clock::TimePoint()};
    Frenchie::Core::Clock::TimePoint            CursorMovementTimer         {Frenchie::Core::Clock::TimePoint()};
    gs_vec2f                                    TextPosition                {gs_vec2f(0.0, 0.f)};
    std::string*                                TextRef                     {nullptr};
    bool                                        Edited                      {false};
    int                                         Config                      {UIInputStringSettings_StopEditOnEscape};
    bool                                       (*Filter)(const unsigned int){nullptr};
    std::function<unsigned char(unsigned char)> SymbolChanger               {[this](unsigned char _Symbol){return (Config & UIInputStringSettings_Password) ? '*' : _Symbol;}};

    static bool create(std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
    {
        render_setup_controlls_style();

        if(controller()->begin_node<UIInputString<Multiline>>(_ID))
        {
            UIInputString<Multiline>* widget = controller()->rendering_stack_top<UIInputString<Multiline>>();
            widget->TextRef  = _Input;
            
            if(Multiline)
                widget->Config = _Settings & ~(UIInputStringSettings_Password | UIInputStringSettings_ReturnTrueOnEnter);
            else
                widget->Config = _Settings;
            
            widget->Filter   = _Filter;
            widget->Settings = UINodeSettings_Selectable | UINodeSettings_ScrollableByArrows;
            controller()->end_node<UIInputString<Multiline>>();
            return widget->Edited;
        }

        return false;
    }
};

// UIInputScalar
template<typename Type>
class UIInputScalar : public UIInputString<false>
{
public:
    UIInputScalar(const std::string_view _ID) : UIInputString<false>(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 256.f));      
    }

    virtual ~UIInputScalar(){}

    virtual void measure() override
    {
        Edited = (Events != UINodeEvents_None) && Edited;

        TextRef = Selected ? &EditText : &IdleText;

        if(!Selected && Value != nullptr)
        {
            EditText = Frenchie::Core::String::format(EditFormat, *Value);
            IdleText = Frenchie::Core::String::format(IdleFormat, *Value);
        }

        UIInputString<false>::measure();
    }

    virtual void events() override
    {
        if(Value == nullptr || (Config & UIInputScalarSettings_NoInput))
            return;

        Events |= UINodeEvents_Other;

        bool changed = false;

        if(!Selected)
        {
            EditText = Frenchie::Core::String::format(EditFormat, *Value);
            IdleText = Frenchie::Core::String::format(IdleFormat, *Value);

            if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                Pressed  = true;
                Previous = *Value;
            }

            gs_vec2f delta = Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta();

            if(Pressed)
            {
                *Value = gs_clamp<Type>(Previous + delta.x / State.BoundingBox.width() * (Maximum - Minimum), Minimum, Maximum);
                changed = true;
            }

            if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            {
                Pressed = false;
                changed = false;
                *Value  = gs_clamp(Frenchie::Core::String::from_string<Type>(EditText), Minimum, Maximum);
            }
        }
        else
        {
            *Value = gs_clamp(Frenchie::Core::String::from_string<Type>(EditText), Minimum, Maximum);
        }

        UIInputString<false>::events();

        if(changed && (Config & UIInputScalarSettings_ReturnTrueOnEdit))
            Edited = changed;
    }

    static bool create(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::string& _IdleFormat, const std::string& _EditFormat, const int _Settings)
    {
        render_setup_controlls_style();

        if(controller()->begin_node<UIInputScalar<Type>>(_ID))
        {
            UIInputScalar<Type>* widget = controller()->rendering_stack_top<UIInputScalar<Type>>();
            widget->Value      = _Input;
            widget->Minimum    = _Min;
            widget->Maximum    = _Max;
            widget->Delta      = _Delta;
            widget->IdleFormat = _IdleFormat;
            widget->EditFormat = _EditFormat;
            widget->Settings   = UINodeSettings_Selectable | UIInputStringSettings_StopEditOnEscape;
            widget->Config     = _Settings;
            controller()->end_node<UIInputScalar<Type>>();
            return widget->Edited;
        }

        return false;
    }

private:
    Type*       Value   {nullptr};
    Type        Minimum {(Type)0};
    Type        Maximum {(Type)1};
    Type        Previous{(Type)0};
    int         Delta   {1};
    std::string IdleText;
    std::string EditText;
    std::string IdleFormat;
    std::string EditFormat;
    bool        Pressed{false};
};

// UIPanel
UIPanel::UIPanel(std::string_view _ID) : UINode(_ID){}
UIPanel::~UIPanel(){}

void UIPanel::measure()
{
    // measure self
    UINode::measure();

    if(!(Settings & UINodeSettings_EnableNullMarginsAndPaddings))
    {
        Padding = gs_clamp(Padding, compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>()));
        Margin  = gs_clamp(Margin, compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>()));
    }

    ContentBox = gs_2d_boxf(
        ContentBox.Min - gs_vec2f(Margin.y, Margin.x),
        ContentBox.Max + gs_vec2f(Margin.z, Margin.w));
}

void UIPanel::layout()
{
    // layout self
    State.BoundingBox = gs_2d_boxf(
        State.BoundingBox.Min,
        State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

    // layout children
    layout_nodes_as_panel(
        this,
        State.BoundingBox,
        Padding,
        Margin,
        Settings);
}

// UIScrollArea
UIScrollArea::UIScrollArea(std::string_view _ID) : UIPanel(_ID){}
UIScrollArea::~UIScrollArea(){}

void UIScrollArea::measure()
{
    UIPanel::measure();

    // cache previous layout data
    if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentHorizontally)
    {
        if(!PrevMinimumWidth.has_value())
            PrevMinimumWidth = MinimumSize.x;

        if(!PrevMaximumWidth.has_value())
            PrevMaximumWidth = MaximumSize.x;

        MinimumSize.x = ContentBox.width();
        MaximumSize.x = ContentBox.width();
    }
    else
    {
        if(PrevMinimumWidth.has_value())
            MinimumSize.x = PrevMinimumWidth.value();
        PrevMinimumWidth.reset();

        if(PrevMaximumWidth.has_value())
            MaximumSize.x = PrevMaximumWidth.value();
        PrevMaximumWidth.reset();
    }

    if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentVertically)
    {
        if(!PrevMinimumHeight.has_value())
            PrevMinimumHeight = MinimumSize.y;

        if(!PrevMaximumHeight.has_value())
            PrevMaximumHeight = MaximumSize.y;

        MinimumSize.y = ContentBox.height();
        MaximumSize.y = ContentBox.height();
    }
    else
    {
        if(PrevMinimumHeight.has_value())
            MinimumSize.y = PrevMinimumHeight.value();
        PrevMinimumHeight.reset();

        if(PrevMaximumHeight.has_value())
            MaximumSize.y = PrevMaximumHeight.value();
        PrevMaximumHeight.reset();
    }
}

void UIScrollArea::layout()
{
    // clamp self
    State.BoundingBox = gs_2d_boxf(
        State.BoundingBox.Min,
        State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

    // layout scrollbars
    UIStyle style       = render_request_node_style(this);
    float   scrollWidth =
        State.BoundingBox.height() < compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()) * 2.f
            ? style.Border.radius() * 0.5f :
                style.Border.radius() * 2.f;

    // calculate vertical scroll
    VerticalScroll.setup(State.BoundingBox.height(), ContentBox.height());

    VerticalScrollBar = gs_2d_boxf(
            gs_vec2f(State.BoundingBox.Max.x - scrollWidth, State.BoundingBox.Min.y),
            gs_vec2f(State.BoundingBox.Max.x, State.BoundingBox.Max.y));

    float verticalScrollBarSliderHeight = gs_max(VerticalScroll.get_slider_size(), scrollWidth);

    gs_vec2f verticalScrollBarSliderPosition = gs_clamp(
        VerticalScrollBar.Min + gs_vec2f(0.f, VerticalScroll.get_slider_offset()),
        VerticalScrollBar.Min,
        VerticalScrollBar.Max - gs_vec2f(0.f, verticalScrollBarSliderHeight));

    VerticalScrollBarSlider = gs_2d_boxf(
        verticalScrollBarSliderPosition,
        verticalScrollBarSliderPosition + gs_vec2f(VerticalScrollBar.width(), verticalScrollBarSliderHeight)).clip_with(State.BoundingBox);

    if(!VerticalScroll.is_scrollable())
        VerticalScroll.set_slider_offset(0.f);

    // calculate horizontal scroll
    HorizontalScroll.setup(State.BoundingBox.width(), ContentBox.width());

    HorizontalScrollBar = gs_2d_boxf(
            gs_vec2f(State.BoundingBox.Min.x, State.BoundingBox.Max.y - scrollWidth),
            gs_vec2f(State.BoundingBox.Max.x, State.BoundingBox.Max.y));

    float horizontalScrollBarSliderWidth = gs_max(HorizontalScroll.get_slider_size(), scrollWidth);

    gs_vec2f horizontalScrollBarSliderPosition = gs_clamp(
        HorizontalScrollBar.Min + gs_vec2f(HorizontalScroll.get_slider_offset(), 0.f),
        HorizontalScrollBar.Min,
        HorizontalScrollBar.Max - gs_vec2f(horizontalScrollBarSliderWidth, 0.f));

    HorizontalScrollBarSlider = gs_2d_boxf(
        horizontalScrollBarSliderPosition,
        horizontalScrollBarSliderPosition + gs_vec2f(horizontalScrollBarSliderWidth, HorizontalScrollBar.height()))
        .clip_with(State.BoundingBox);

    if(!HorizontalScroll.is_scrollable())
        HorizontalScroll.set_slider_offset(0.f);

    // layout children
    layout_nodes_as_scroll_area(
        this,
        State.BoundingBox,
        gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position()),
        Padding,
        Margin);
}

void UIScrollArea::gizmos()
{
    if(((Hover == UINodeHover_None) && !Selected))
        return;

    // render default gizmos
    UIPanel::gizmos();

    if(node_events_if_wants_move_event(this, Events) || node_events_if_wants_resize_event(this, Events))
        return;

    // render scrollbars        
    UIStyle style = render_request_node_style(this);

    // render vertical scrollbar
    if(
        VerticalScroll.is_scrollable() &&
        (VerticalScrollBar.contains(controller()->renderer()->get_cursor_postion()) || VerticalScrollBarSliderMoves) &&
        !HorizontalScrollBarSliderMoves)
    {
        // scrool bar
        controller()->renderer()->push_rectangle_filled(
            VerticalScrollBar.Min,
            VerticalScrollBar.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());  

        controller()->renderer()->push_rectangle_filled(
            VerticalScrollBar.Min + style.Border.width(),
            VerticalScrollBar.Max - style.Border.width(),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());

        // scroll bar slider
        controller()->renderer()->push_rectangle_filled(
            VerticalScrollBarSlider.Min,
            VerticalScrollBarSlider.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());

        return;
    }

    // render horizontal scrollbar
    if(
        HorizontalScroll.is_scrollable() &&
        (HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()) || HorizontalScrollBarSliderMoves) &&
        !VerticalScrollBarSliderMoves)
    {
        // scrool bar
        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBar.Min,
            HorizontalScrollBar.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());  

        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBar.Min + style.Border.width(),
            HorizontalScrollBar.Max - style.Border.width(),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());

        // scroll bar slider
        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBarSlider.Min,
            HorizontalScrollBarSlider.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());
        
        return;
    }
}

void UIScrollArea::events()
{
    float    deltaTime        = 1.f / (float)controller()->renderer()->get_rendering_queue_metrics().FrameRate;
    gs_vec2f deltaScroll      = gs_vec2f(HorizontalScroll.get_slider_offset_scale(), VerticalScroll.get_slider_offset_scale()) * ContentBox.size();
    gs_vec2f mouseWheelOffset = Frenchie::Application::ApplicationPlatformBackend::get_mouse_wheel_scroll_offset();

    // catch resize event
    if(!VerticalScrollBarSliderMoves && !HorizontalScrollBarSliderMoves)
    {
        if(auto resize = node_events_catch_resize_event(this); node_events_if_wants_resize_event(resize.Node, resize.Events))
        {
            node_events_process_resize_event(resize.Node, resize.Events);
            return;
        }
    }

    // catch vertical scroll bar events
    if(VerticalScroll.is_scrollable())
    {
        // scroll by slider
        if(VerticalScrollBar.contains(controller()->renderer()->get_cursor_postion()) && 
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            VerticalScrollBarSliderMoves          = true;

            VerticalScroll.set_slider_offset(
                controller()->renderer()->get_cursor_postion().y -
                VerticalScrollBar.Min.y -
                VerticalScrollBarSlider.height() * 0.5f);

            VerticalScrollBarSliderPreviousOffset = VerticalScroll.get_slider_offset();
        }

        if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            VerticalScrollBarSliderMoves = false;

        if(VerticalScrollBarSliderMoves)
        {
            VerticalScroll.set_slider_offset(
                VerticalScrollBarSliderPreviousOffset +
                Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().y);
            return;
        }

        // scroll by mouse wheel
        if((Settings & UINodeSettings_ScrollableByWheel) && gs_vector_length(mouseWheelOffset) > 0.f)
        {
            // adjust vertical scroll bar by mouse wheel
            if(gs_vector_length(mouseWheelOffset) > 0.f)
                VerticalScroll.set_slider_offset(VerticalScroll.get_slider_offset() - mouseWheelOffset.y * deltaScroll.y * deltaTime);
        }

        // scroll by arrows
        if((Settings & UINodeSettings_ScrollableByArrows))
        {
            if(Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow))
                VerticalScroll.set_slider_offset(VerticalScroll.get_slider_offset() - deltaScroll.y * deltaTime * 0.5f);
            
            if(Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow))
                VerticalScroll.set_slider_offset(VerticalScroll.get_slider_offset() + deltaScroll.y * deltaTime * 0.5f);
        }
    }

    // catch horizontal scroll bar events
    if(HorizontalScroll.is_scrollable())
    {
        // scroll by slider
        if(HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()) && 
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            HorizontalScrollBarSliderMoves          = true;

            HorizontalScroll.set_slider_offset(
                controller()->renderer()->get_cursor_postion().x -
                HorizontalScrollBar.Min.x -
                HorizontalScrollBarSlider.width() * 0.5f);

            HorizontalScrollBarSliderPreviousOffset = HorizontalScroll.get_slider_offset();
        }

        if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            HorizontalScrollBarSliderMoves = false;

        if(HorizontalScrollBarSliderMoves)
        {
            HorizontalScroll.set_slider_offset(
                HorizontalScrollBarSliderPreviousOffset +
                Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().x);
            return;
        }

        // scroll by arrows
        if((Settings & UINodeSettings_ScrollableByArrows))
        {
            if(Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow))
                HorizontalScroll.set_slider_offset(HorizontalScroll.get_slider_offset() - deltaScroll.x * deltaTime * 0.5f);
            
            if(Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow))
                HorizontalScroll.set_slider_offset(HorizontalScroll.get_slider_offset() + deltaScroll.x * deltaTime * 0.5f);
        }
    }

    UIPanel::events();
}

bool UIScrollArea::intercept()
{
    if((Settings & UINodeSettings_ScrollableByArrows) && 
        (Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_UpArrow  ) ||
        Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_DownArrow) ||
        Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_LeftArrow) ||
        Frenchie::Application::ApplicationPlatformBackend::is_key_down(ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_RightArrow)))
    {
        return true;
    }

    if((Settings & UINodeSettings_ScrollableByWheel) &&
        gs_vector_length(Frenchie::Application::ApplicationPlatformBackend::get_mouse_wheel_scroll_offset()) > 0.f)
    {
        return true;
    }

    if(VerticalScroll.is_scrollable() && VerticalScrollBar.contains(controller()->renderer()->get_cursor_postion()))
        return true;

    if(HorizontalScroll.is_scrollable() && HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()))
        return true;

    return VerticalScrollBarSliderMoves || HorizontalScrollBarSliderMoves;
}

// UIVerticalStack
UIVerticalStack::UIVerticalStack(std::string_view _ID) : UIPanel(_ID){}
UIVerticalStack::~UIVerticalStack(){}

void UIVerticalStack::measure()
{
    UIPanel::measure();

    // cache previous layout data
    if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentHorizontally)
    {
        if(!PrevMinimumWidth.has_value())
            PrevMinimumWidth = MinimumSize.x;

        if(!PrevMaximumWidth.has_value())
            PrevMaximumWidth = MaximumSize.x;

        MinimumSize.x = ContentBox.width();
        MaximumSize.x = ContentBox.width();
    }
    else
    {
        if(PrevMinimumWidth.has_value())
            MinimumSize.x = PrevMinimumWidth.value();
        PrevMinimumWidth.reset();

        if(PrevMaximumWidth.has_value())
            MaximumSize.x = PrevMaximumWidth.value();
        PrevMaximumWidth.reset();
    }
}

void UIVerticalStack::layout()
{
    // layout self
    State.BoundingBox = gs_2d_boxf(
        State.BoundingBox.Min,
        State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

    // layout children
    layout_nodes_as_vertical_stack(
        this,
        State.BoundingBox,
        Padding,
        Margin,
        Settings);
}

// UIHorizontalStack
UIHorizontalStack::UIHorizontalStack(std::string_view _ID) : UIPanel(_ID){}
UIHorizontalStack::~UIHorizontalStack(){}

void UIHorizontalStack::measure()
{
    UIPanel::measure();

    // cache previous layout data
    if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentVertically)
    {
        if(!PrevMinimumHeight.has_value())
            PrevMinimumHeight = MinimumSize.y;

        if(!PrevMaximumHeight.has_value())
            PrevMaximumHeight = MaximumSize.y;

        MinimumSize.y = ContentBox.height();
        MaximumSize.y = ContentBox.height();
    }
    else
    {
        if(PrevMinimumHeight.has_value())
            MinimumSize.y = PrevMinimumHeight.value();
        PrevMinimumHeight.reset();

        if(PrevMaximumHeight.has_value())
            MaximumSize.y = PrevMaximumHeight.value();
        PrevMaximumHeight.reset();
    }
}

void UIHorizontalStack::layout()
{
    // layout self
    State.BoundingBox = gs_2d_boxf(
        State.BoundingBox.Min,
        State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

    // layout children
    layout_nodes_as_horizontal_stack(
        this,
        State.BoundingBox,
        Padding,
        Margin,
        Settings);
}

// UIGridPlace
UIGridPlace::UIGridPlace(std::string_view _ID) : UIPanel(_ID){}
UIGridPlace::~UIGridPlace(){}

// UIGrid
UIGrid::UIGrid(std::string_view _ID) : UIPanel(_ID){}
UIGrid::~UIGrid(){}

void UIGrid::layout ()
{
    // extract padding
    float topPadding    = Padding.x;
    float leftPadding   = Padding.y;
    float rightPadding  = Padding.z;
    float bottomPadding = Padding.w;
    
    // extract margin
    float topMargin     = Margin.x;
    float leftMargin    = Margin.y;
    float rightMargin   = Margin.z;
    float bottomMargin  = Margin.w;

    // calculate number of rows and columns
    ColsCount = 0;
    RowsCount = 0;

    controller()->foreach_node_of(
        this,
        [this](const UINode* _Node)
        {                
            if(const UIGridPlace* place = dynamic_cast<const UIGridPlace*>(_Node); place != nullptr)
            {
                RowsCount = gs_max(place->Row, RowsCount);
                ColsCount = gs_max(place->Column, ColsCount);
            }
        });

    ++ColsCount;
    ++RowsCount;

    // calculate margin and padding boxes
    gs_2d_boxf marginBox = gs_2d_boxf(
        State.BoundingBox.Min + gs_vec2f(leftMargin, topMargin),
        State.BoundingBox.Max - gs_vec2f(rightMargin, bottomMargin));

    gs_2d_boxf paddingBox = gs_2d_boxf(
        marginBox.Min + gs_vec2f(leftPadding, topPadding) * gs_vec2f(RowsCount, ColsCount),
        marginBox.Max - gs_vec2f(rightPadding, bottomPadding) * gs_vec2f(RowsCount, ColsCount));

    // setup cells
    Cells.resize(RowsCount * ColsCount);

    for (int row = 0; row < RowsCount; row++)
    {
        for (int col = 0; col < ColsCount; col++)
        {
            int index = row * ColsCount + col;

            Cells[index] = 
                index >= CellsCache.size() ?
                    gs_2d_boxf(paddingBox.Min, paddingBox.Min + gs_vec2f(paddingBox.width() / ColsCount, paddingBox.height() / RowsCount)) :
                        CellsCache[index];
        }
    }

    const UIGridPlace* leadingCell = nullptr;

    controller()->foreach_node_of(
        this,
        [this, &leadingCell](const UINode* _Node)
        {
            const UIGridPlace* place = dynamic_cast<const UIGridPlace*>(_Node);

            if(place == nullptr)
                return;

            Cells[place->Row * ColsCount + place->Column] = place->State.BoundingBox;

            if(leadingCell == nullptr && place->Events != UINodeEvents_None)
                leadingCell = place;
        });

    // layout colums horizontally
    {
        int      leadingRow          = leadingCell != nullptr ? leadingCell->Row : 0;
        gs_vec2f leadingRowTotalSize = gs_vec2f(0.f);

        for (int col = 0; col < ColsCount; ++col)
            leadingRowTotalSize += Cells[leadingRow * ColsCount + col].size();

        for (int row = 0; row < RowsCount; ++row)
        {
            for (int col = 0; col < ColsCount; ++col)
            {
                int defaultIndex = row * ColsCount + col;
                int leadingIndex = leadingRow * ColsCount + col;

                Cells[defaultIndex] = gs_2d_boxf(
                    Cells[defaultIndex].Min,
                    Cells[defaultIndex].Min + gs_vec2f(
                        Cells[leadingIndex].width() / leadingRowTotalSize.x * paddingBox.width(),
                        Cells[defaultIndex].height()));
            }
        }
    }

    // layout rows vertically
    {
        int      leadingCol          = leadingCell != nullptr ? leadingCell->Column : 0;
        gs_vec2f leadingColTotalSize = gs_vec2f(0.f);

        for (int row = 0; row < RowsCount; ++row)
            leadingColTotalSize += Cells[row * ColsCount + leadingCol].size();

        for (int col = 0; col < ColsCount; ++col)
        {
            for (int row = 0; row < RowsCount; ++row)
            {
                int defaultIndex = row * ColsCount + col;
                int leadingIndex = row * ColsCount + leadingCol;

                Cells[defaultIndex] = gs_2d_boxf(
                    Cells[defaultIndex].Min,
                    Cells[defaultIndex].Min + gs_vec2f(
                        Cells[defaultIndex].width(),
                        Cells[leadingIndex].height() / leadingColTotalSize.y * paddingBox.height()));
            }
        }
    }

    // calculate content box
    gs_2d_boxf contentBox = Cells.front();
    for (int i = 0; i < (int)Cells.size(); ++i)
        contentBox = gs_2d_boxf(contentBox.Min, contentBox.Max, Cells[i].Min, Cells[i].Max);
    
    // layout children
    gs_vec2f origin   = compute_aligned_position(paddingBox, contentBox, Settings);
    gs_vec2f position = origin;

    for (int row = 0; row < RowsCount; row++)
    {
        for (int col = 0; col < ColsCount; col++)
        {
            int index = row * ColsCount + col;
            Cells[index] = gs_2d_boxf(position, position + Cells[index].size());
            position += gs_vec2f(Cells[index].width() + (leftPadding + rightPadding) * 0.5f, 0.f);
        }

        position = gs_vec2f(
            origin.x,
            position.y + Cells[row * ColsCount].height() + (topPadding + bottomPadding) * 0.5f);
    }

    controller()->foreach_node_of(
        this,
        [this](const UINode* _Node)
        {
            const UIGridPlace* place =
                dynamic_cast<const UIGridPlace*>(_Node);

            if(place == nullptr)
                return;

            int index = place->Row * ColsCount + place->Column;

            place->State.BoundingBox = gs_2d_boxf(
                Cells[index].Min,
                Cells[index].Min + gs_clamp(Cells[index].size(), place->MinimumSize, place->MaximumSize));
        }
    );

    CellsCache = Cells;
}

// UITabHeader
UITabHeader::UITabHeader(std::string_view _ID) : UINode(_ID){}
UITabHeader::~UITabHeader(){}

void UITabHeader::layout()
{
    std::string_view text            = controller()->request_text(Label);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
    float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

    MinimumSize       = gs_vec2f(gs_min(gs_max(textBoundingBox.width() + textLineHeight, MinimumSize.x), 128.f), gs_max(textLineHeight, textBoundingBox.height()));
    MaximumSize       = gs_vec2f(gs_min(gs_max(textBoundingBox.width() + textLineHeight, MaximumSize.x), 128.f), gs_max(textLineHeight, textBoundingBox.height()));
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));

    float buttonSize = textLineHeight * 0.5f;

    ButtonBox = gs_2d_boxf(
        gs_vec2f(State.BoundingBox.Max.x - (buttonSize  + gs_max(textStyle.Border.width() * 2.f, 4.f)), State.BoundingBox.center().y - buttonSize * 0.5f),
        gs_vec2f(State.BoundingBox.Max.x - gs_max(textStyle.Border.width() * 2.f, 4.f), State.BoundingBox.center().y + buttonSize * 0.5f));
}

void UITabHeader::render()
{
    const UIStyle style = Active ? PressedStyle : render_request_node_style(this);

    // border
    {
        gs_vec2f points[] = {State.BoundingBox.top_left(), State.BoundingBox.top_right(), State.BoundingBox.bottom_right(), State.BoundingBox.bottom_left()};
        gs_color colors[] = {style.Border.color(), style.Border.color(), style.Border.color(), style.Border.color()};
        float    radius[] = {style.Border.radius(), style.Border.radius(), 0.f, 0.f};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // background
    {
        gs_2d_boxf box = gs_2d_boxf(State.BoundingBox.Min + style.Border.width(), State.BoundingBox.Max - gs_vec2f(style.Border.width(), 0.f));

        gs_vec2f points[] = {box.top_left(), box.top_right(), box.bottom_right(), box.bottom_left()};
        gs_color colors[] = {style.Background.color(), style.Background.color(), style.Background.color(), style.Background.color()};
        float    radius[] = {style.Border.radius(), style.Border.radius(), 0.f, 0.f};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // label
    const std::string_view label        = controller()->request_text(Label);
    const gs_2d_boxf       labelBounds  = controller()->renderer()->calculate_bounding_box(label.begin(), label.end(), style.Font.size(), style.Font.font());
    const float            labelPadding = style.Font.size() * 0.5f;
    const float            labelRight   = Opened != nullptr ? ButtonBox.Min.x : State.BoundingBox.Max.x;

    controller()->renderer()->push_text_wrapped(
        gs_vec2f(
            State.BoundingBox.Min.x + labelPadding,
            State.BoundingBox.center().y - labelBounds.height() * 0.5f),
        label.begin(),
        label.end(),
        gs_2d_boxf(
            State.BoundingBox.Min + style.Border.width(),
            gs_vec2f(labelRight - labelPadding, State.BoundingBox.Max.y - style.Border.width())),
        style.Font.size(),
        style.Font.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Font.font());

    // close button
    if(Opened != nullptr)
        render_close_button(this, ButtonBox);
}

// UITabPage
UITabPage::UITabPage(std::string_view _ID) : UIPanel(_ID){}
UITabPage::~UITabPage(){}

void UITabPage::render()
{
    const UIStyle style = render_request_node_style(this);

    // border
    {
        gs_vec2f points[] = {State.BoundingBox.top_left(), State.BoundingBox.top_right(), State.BoundingBox.bottom_right(), State.BoundingBox.bottom_left()};
        gs_color colors[] = {style.Border.color(), style.Border.color(), style.Border.color(), style.Border.color()};
        float    radius[] = {0.f, 0.f, style.Border.radius(), style.Border.radius()};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // background
    {
        gs_2d_boxf box = gs_2d_boxf(State.BoundingBox.Min + style.Border.width(), State.BoundingBox.Max - style.Border.width());

        gs_vec2f points[] = {box.top_left(), box.top_right(), box.bottom_right(), box.bottom_left()};
        gs_color colors[] = {style.Background.color(), style.Background.color(), style.Background.color(), style.Background.color()};
        float    radius[] = {0.f, 0.f, style.Border.radius(), style.Border.radius()};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }
}

// UITabs
UITabs::UITabs(std::string_view _ID) : UINode(_ID){}
UITabs::~UITabs(){}

void UITabs::layout()
{
    HeadersBox = gs_2d_boxf(
        State.BoundingBox.Min,
        gs_vec2f(
            State.BoundingBox.Max.x,
            State.BoundingBox.Min.y + compute_text_line_height(
                get_maximum_border_width(),
                get_maximum_border_radius(),
                get_maximum_font_size())));

    PagesBox  = gs_2d_boxf(
        gs_vec2f(State.BoundingBox.Min.x, HeadersBox.Max.y),
        State.BoundingBox.Max);

    // align headers widths
    float maximummWidth = 0.f;

    controller()->foreach_node_of(this, [&](UINode* _Node)
    {
        if(auto header = dynamic_cast<UITabHeader*>(_Node); header != nullptr)
        {
            header->layout();
            maximummWidth = gs_max(maximummWidth, header->State.BoundingBox.width());
        }
    });

    std::optional<gs_2d_boxf> headersBox;

    controller()->foreach_node_of(this, [&](UINode* _Node)
    {
        if(auto header = dynamic_cast<UITabHeader*>(_Node); header != nullptr)
        {
            if(ActiveTab == nullptr)
                ActiveTab = _Node;

            header->MinimumSize = gs_vec2f(maximummWidth, header->MinimumSize.y);
            header->MaximumSize = header->MinimumSize;

            header->State.BoundingBox = gs_2d_boxf(
                header->State.BoundingBox.Min,
                header->State.BoundingBox.Min + gs_clamp(header->State.BoundingBox.size(), header->MinimumSize, header->MaximumSize));

            if(!headersBox.has_value())
            {
                headersBox = header->State.BoundingBox;
            }
            else
            {
                headersBox = gs_2d_boxf(
                    headersBox.value().Min,
                    headersBox.value().Max,
                    header->State.BoundingBox.Min, header->State.BoundingBox.Max);
            }
        }
    });

    // layout scrollbars
    UIStyle style       = render_request_node_style(this);
    float   scrollWidth = style.Border.radius() * 0.5f;

    // calculate horizontal scroll
    HorizontalScroll.setup(HeadersBox.width(), headersBox.has_value() ? headersBox.value().width() : 0.f);

    HorizontalScrollBar = gs_2d_boxf(
            gs_vec2f(HeadersBox.Min.x, HeadersBox.Max.y - scrollWidth),
            gs_vec2f(HeadersBox.Max.x, HeadersBox.Max.y));

    float horizontalScrollBarSliderWidth = gs_max(HorizontalScroll.get_slider_size(), scrollWidth);

    gs_vec2f horizontalScrollBarSliderPosition = gs_clamp(
        HorizontalScrollBar.Min + gs_vec2f(HorizontalScroll.get_slider_offset(), 0.f),
        HorizontalScrollBar.Min,
        HorizontalScrollBar.Max - gs_vec2f(horizontalScrollBarSliderWidth, 0.f));

    HorizontalScrollBarSlider = gs_2d_boxf(
        horizontalScrollBarSliderPosition,
        horizontalScrollBarSliderPosition + gs_vec2f(horizontalScrollBarSliderWidth, HorizontalScrollBar.height()))
        .clip_with(HeadersBox);

    if(!HorizontalScroll.is_scrollable())
        HorizontalScroll.set_slider_offset(0.f);

    // layout headers and pages
    gs_vec2f headerPosition = HeadersBox.Min + gs_vec2f(-HorizontalScroll.get_slider_position(), 0.f);

    controller()->foreach_node_of(this, [&](UINode* _Node)
    {
        // TODO: layout headers as scroll area
        if(auto header = dynamic_cast<UITabHeader*>(_Node); header != nullptr)
        {
            if(ActiveTab == nullptr)
                ActiveTab = _Node;

            header->State.BoundingBox = gs_2d_boxf(
                headerPosition,
                headerPosition + header->State.BoundingBox.size());

            header->State.BoundingBox = gs_2d_boxf(
                header->State.BoundingBox.Min,
                header->State.BoundingBox.Min + gs_clamp(header->State.BoundingBox.size(), header->MinimumSize, header->MaximumSize));

            headerPosition = gs_vec2f(headerPosition.x + header->State.BoundingBox.width(), headerPosition.y);
        }

        if(auto page = dynamic_cast<UITabPage*>(_Node); page != nullptr)
        {
            page->State.BoundingBox = PagesBox;
            page->State.BoundingBox = gs_2d_boxf(
                page->State.BoundingBox.Min,
                page->State.BoundingBox.Min + gs_clamp(page->State.BoundingBox.size(), page->MinimumSize, page->MaximumSize));
        }
    });
}

void UITabs::render()
{
    auto style = render_request_node_style(this);

    // fill
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min,
        State.BoundingBox.Max,
        style.Background.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius(),
        style.Background.texture());
}

void UITabs::gizmos()
{
    // render default gizmos
    UINode::gizmos();

    if(Hover == UINodeHover_None)
        return;

    if(node_events_if_wants_move_event(this, Events) || node_events_if_wants_resize_event(this, Events))
        return;

    // render scrollbars        
    UIStyle style = render_request_node_style(this);

    // render horizontal scrollbar
    if(
        HorizontalScroll.is_scrollable() &&
        (HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()) || HorizontalScrollBarSliderMoves))
    {
        // scrool bar
        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBar.Min,
            HorizontalScrollBar.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());  

        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBar.Min + style.Border.width(),
            HorizontalScrollBar.Max - style.Border.width(),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());

        // scroll bar slider
        controller()->renderer()->push_rectangle_filled(
            HorizontalScrollBarSlider.Min,
            HorizontalScrollBarSlider.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
            style.Border.radius());
        
        return;
    }
}

void UITabs::events()
{
    // catch resize event
    if(!HorizontalScrollBarSliderMoves)
    {
        if(auto resize = node_events_catch_resize_event(this); node_events_if_wants_resize_event(resize.Node, resize.Events))
        {
            node_events_process_resize_event(resize.Node, resize.Events);
            return;
        }
    }

    // catch horizontal scroll bar events
    if(HorizontalScroll.is_scrollable())
    {
        // scroll by slider
        if(HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()) && 
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            HorizontalScrollBarSliderMoves  = true;

            HorizontalScroll.set_slider_offset(
                controller()->renderer()->get_cursor_postion().x -
                HorizontalScrollBar.Min.x -
                HorizontalScrollBarSlider.width() * 0.5f);

            HorizontalScrollBarSliderPreviousOffset = HorizontalScroll.get_slider_offset();
        }

        if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            HorizontalScrollBarSliderMoves = false;

        if(HorizontalScrollBarSliderMoves)
        {
            HorizontalScroll.set_slider_offset(
                HorizontalScrollBarSliderPreviousOffset +
                Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().x);
            return;
        }
    }

    UINode::events();
}

bool UITabs::intercept()
{
    if(HorizontalScroll.is_scrollable() && HorizontalScrollBar.contains(controller()->renderer()->get_cursor_postion()))
        return true;

    return HorizontalScrollBarSliderMoves;
}

void UITabs::save()
{
    if(auto config = configuration(); config != nullptr && ActiveTab != nullptr)
        config->set<std::string>(std::string(get_id()), "ActiveTab", std::string(ActiveTab->get_id()));
}

void UITabs::load()
{
    if(auto config = configuration(); config != nullptr)
    {
        auto activeTab = config->get<std::string>(std::string(get_id()), "ActiveTab");

        controller()->foreach_node_of(this, [&](UINode* _Node)
        {
            if(auto header = dynamic_cast<UITabHeader*>(_Node); header != nullptr && std::string(header->get_id()) == activeTab)
                select_tab(header);
        });
    }
}

gs_2d_boxf UITabs::get_clipping_box() const
{
    auto clippingBox = UINode::get_clipping_box();

    return gs_2d_boxf(
        clippingBox.Min - get_maximum_border_width(),
        clippingBox.Max + get_maximum_border_width());
}

void UITabs::select_tab(UINode* _Header)
{
    ActiveTab = _Header;
}

bool UITabs::is_tab_active(const UINode* _Header) const
{
    return ActiveTab == _Header;
}

// UIWindowPage
UIWindowPage::UIWindowPage(std::string_view _ID) : UIVerticalStack(_ID){}
UIWindowPage::~UIWindowPage(){}

void UIWindowPage::render()
{
    const UIStyle style = render_request_node_style(this);

    // border
    {
        gs_vec2f points[] = {State.BoundingBox.top_left(), State.BoundingBox.top_right(), State.BoundingBox.bottom_right(), State.BoundingBox.bottom_left()};
        gs_color colors[] = {style.Border.color(), style.Border.color(), style.Border.color(), style.Border.color()};
        float    radius[] = {0.f, 0.f, style.Border.radius(), style.Border.radius()};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // background
    {
        gs_2d_boxf box = gs_2d_boxf(State.BoundingBox.Min + style.Border.width(), State.BoundingBox.Max - style.Border.width());

        gs_vec2f points[] = {box.top_left(), box.top_right(), box.bottom_right(), box.bottom_left()};
        gs_color colors[] = {style.Background.color(), style.Background.color(), style.Background.color(), style.Background.color()};
        float    radius[] = {0.f, 0.f, style.Border.radius(), style.Border.radius()};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }
}

// UIWindowHeader
UIWindowHeader::UIWindowHeader(std::string_view _ID) : UINode(_ID){}
UIWindowHeader::~UIWindowHeader(){}

void UIWindowHeader::layout()
{
    std::string_view text            = controller()->request_text(Label);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
    float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

    MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
    MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));

    float buttonSize = textLineHeight * 0.5f;

    ButtonBox = gs_2d_boxf(
        gs_vec2f(State.BoundingBox.Max.x - (buttonSize  + gs_max(textStyle.Border.width() * 2.f, 4.f)), State.BoundingBox.center().y - buttonSize * 0.5f),
        gs_vec2f(State.BoundingBox.Max.x - gs_max(textStyle.Border.width() * 2.f, 4.f), State.BoundingBox.center().y + buttonSize * 0.5f));
}

void UIWindowHeader::render()
{
    const UIStyle style = render_request_node_style(this);

    // border
    {
        gs_vec2f points[] = {State.BoundingBox.top_left(), State.BoundingBox.top_right(), State.BoundingBox.bottom_right(), State.BoundingBox.bottom_left()};
        gs_color colors[] = {style.Border.color(), style.Border.color(), style.Border.color(), style.Border.color()};
        float    radius[] = {style.Border.radius(), style.Border.radius(), 0.f, 0.f};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // background
    {
        gs_2d_boxf box = gs_2d_boxf(State.BoundingBox.Min + style.Border.width(), State.BoundingBox.Max - gs_vec2f(style.Border.width(), 0.f));

        gs_vec2f points[] = {box.top_left(), box.top_right(), box.bottom_right(), box.bottom_left()};
        gs_color colors[] = {style.Background.color(), style.Background.color(), style.Background.color(), style.Background.color()};
        float    radius[] = {style.Border.radius(), style.Border.radius(), 0.f, 0.f};
        controller()->renderer()->build_poly_mesh_filled_semi_rounded(points, colors, radius, 4);
        controller()->renderer()->push_rendering_command(controller()->renderer()->calculate_transform_matrix((float)depth()));
    }

    // label
    const std::string_view label        = controller()->request_text(Label);
    const gs_2d_boxf       labelBounds  = controller()->renderer()->calculate_bounding_box(label.begin(), label.end(), style.Font.size(), style.Font.font());
    const float            labelPadding = style.Font.size() * 0.5f;
    const float            labelRight   = Opened != nullptr ? ButtonBox.Min.x : State.BoundingBox.Max.x;

    controller()->renderer()->push_text_wrapped(
        gs_vec2f(
            State.BoundingBox.Min.x + labelPadding,
            State.BoundingBox.center().y - labelBounds.height() * 0.5f),
        label.begin(),
        label.end(),
        gs_2d_boxf(
            State.BoundingBox.Min + style.Border.width(),
            gs_vec2f(labelRight - labelPadding, State.BoundingBox.Max.y - style.Border.width())),
        style.Font.size(),
        style.Font.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Font.font());

    // close button
    if(Opened != nullptr)
        render_close_button(this, ButtonBox);
}

void UIWindowHeader::events()
{
    UINode::events();

    if(is_current_node_mouse_clicked(this) && ButtonBox.contains( controller()->renderer()->get_cursor_postion()))
    {
        if(Opened != nullptr)
            *Opened = !(*Opened);
    }
}

// UIWindow
UIWindow::UIWindow(std::string_view _ID) : UINode(_ID){}
UIWindow::~UIWindow(){}

void UIWindow::layout()
{
    HeadersBox = gs_2d_boxf(
        State.BoundingBox.Min,
        gs_vec2f(
            State.BoundingBox.Max.x,
            State.BoundingBox.Min.y + compute_text_line_height(
                get_maximum_border_width(),
                get_maximum_border_radius(),
                get_maximum_font_size())));

    PagesBox  = gs_2d_boxf(
        gs_vec2f(State.BoundingBox.Min.x, HeadersBox.Max.y),
        State.BoundingBox.Max);

    // layout headers and pages
    controller()->foreach_node_of(this, [&](UINode* _Node)
    {
        if(auto header = dynamic_cast<UIWindowHeader*>(_Node); header != nullptr)
        {
            header->State.BoundingBox = gs_2d_boxf(
                HeadersBox.Min,
                HeadersBox.Min + header->State.BoundingBox.size());

            header->MinimumSize = gs_vec2f(HeadersBox.width(), HeadersBox.height());
            header->MaximumSize = gs_vec2f(HeadersBox.width(), HeadersBox.height());

            header->State.BoundingBox = gs_2d_boxf(
                header->State.BoundingBox.Min,
                header->State.BoundingBox.Min + gs_clamp(header->State.BoundingBox.size(), header->MinimumSize, header->MaximumSize));
        }

        if(auto page = dynamic_cast<UIWindowPage*>(_Node); page != nullptr)
        {
            page->State.BoundingBox = PagesBox;
            page->State.BoundingBox = gs_2d_boxf(
                page->State.BoundingBox.Min,
                page->State.BoundingBox.Min + gs_clamp(page->State.BoundingBox.size(), page->MinimumSize, page->MaximumSize));
        }
    });
}

void UIWindow::save()
{
    auto config = configuration();
    if(config == nullptr)
        return;

    config->set<gs_vec2f>(std::string(get_id()), "Position", State.BoundingBox.top_left());
    config->set<gs_vec2f>(
        std::string(get_id()),
        "Size",
        gs_vec2f(gs_max(State.BoundingBox.width(), 256.f), gs_max(State.BoundingBox.height(), 256.f)));
}

void UIWindow::load()
{
    auto config = configuration();
    if(config == nullptr)
        return;

    gs_vec2f position = config->get<gs_vec2f>(std::string(get_id()), "Position");
    gs_vec2f size     = config->get<gs_vec2f>(std::string(get_id()), "Size");

    State.BoundingBox = gs_2d_boxf(
        position,
        position + gs_vec2f(gs_max(size.x, 256.f), gs_max(size.y, 256.f)));
}

// UIPopup
UIPopup::UIPopup(std::string_view _ID) : UIScrollArea(_ID){}
UIPopup::~UIPopup(){}

void UIPopup::render()
{
    // border
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min,
        State.BoundingBox.Max,
        NormalStyle.Border.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        NormalStyle.Border.radius());

    // fill
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min + NormalStyle.Border.width(),
        State.BoundingBox.Max - NormalStyle.Border.width(),
        NormalStyle.Background.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        NormalStyle.Border.radius(),
        NormalStyle.Background.texture());
}

void UIPopup::layout()
{
    float width = 0.f;

    controller()->foreach_node_of(
        this,
        [&](const UINode* _Node)
        {
            if(auto button = dynamic_cast<const UIPopupButton*>(_Node); button != nullptr)
                width = gs_max(button->State.BoundingBox.width(), width);
        });

    controller()->foreach_node_of(
        this,
        [&](const UINode* _Node)
        {
            if(auto button = dynamic_cast<const UIPopupButton*>(_Node); button != nullptr)
            {
                button->MinimumSize       = gs_vec2f(width, button->MinimumSize.y);
                button->MaximumSize       = gs_vec2f(width, button->MaximumSize.y);
                button->State.BoundingBox = gs_2d_boxf(button->State.BoundingBox.Min, button->State.BoundingBox.Min + gs_vec2f(width, button->State.BoundingBox.height()));
            }
        });

    UIScrollArea::layout();
}

UIPopupBar::UIPopupBar(std::string_view _ID) : UIScrollArea(_ID){}
UIPopupBar::~UIPopupBar(){}

void UIPopupBar::layout()
{
    controller()->foreach_node_of(this, [this](UINode* _Node){_Node->Line = 0;});
    UIScrollArea::layout();
}

// UIPopupButton
UIPopupButton::UIPopupButton(const std::string_view _ID) : UINode(_ID)
{
    State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(128.f, 64.f));
}
UIPopupButton::~UIPopupButton(){}

void UIPopupButton::layout()
{
    std::string_view text            = controller()->request_text(Label);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
    float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

    MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight, MinimumSize.x, 256.f), gs_max(textLineHeight, textBoundingBox.height()));
    MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight, MaximumSize.x, 256.f), gs_max(textLineHeight, textBoundingBox.height()));
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));
}

void UIPopupButton::render()
{
    auto label = controller()->request_text(Label);
    auto style = render_request_node_style(this);

    // fill
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min + style.Border.width(),
        State.BoundingBox.Max - style.Border.width(),
        style.Background.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius(),
        style.Background.texture());

    // text
    gs_2d_boxf textBoundingBox = controller()->renderer()->calculate_bounding_box(
        label.begin(),
        label.end(),
        style.Font.size(),
        style.Font.font());

    controller()->renderer()->push_text_wrapped(
        gs_clamp(
            gs_vec2f(State.BoundingBox.Min.x, (State.BoundingBox.center() - textBoundingBox.size() * 0.5f).y),
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width()),
        label.begin(),
        label.end(),
        State.BoundingBox,
        style.Font.size(),
        style.Font.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Font.font());

    // triangle
    if(dynamic_cast<UIPopupBar*>(get_parent())) return;

    float triangleWidth = style.Font.size();

    controller()->renderer()->push_triangle_filled(
        gs_vec2f(0.f, 0.0),
        gs_vec2f(0.f, triangleWidth),
        gs_vec2f(triangleWidth * 0.5f, triangleWidth * 0.5f),
        style.Font.color(),
        controller()->renderer()->calculate_transform_matrix(
            gs_vec3f(
                State.BoundingBox.Max.x - triangleWidth,
                State.BoundingBox.center().y - triangleWidth * 0.5f,
                (float)depth())));
}

void UIPopupButton::gizmos(){}

void UIPopupButton::events(){}

//

// UIPopupAction
UIPopupAction::UIPopupAction(const std::string_view _ID) : UIPopupButton(_ID)
{
    State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(128.f, 64.f));
}

UIPopupAction::~UIPopupAction(){}

void UIPopupAction::render()
{
    auto label = controller()->request_text(Label);
    auto style = render_request_node_style(this);

    // fill
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min + style.Border.width(),
        State.BoundingBox.Max - style.Border.width(),
        style.Background.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius(),
        style.Background.texture());

    // text
    gs_2d_boxf textBoundingBox = controller()->renderer()->calculate_bounding_box(
        label.begin(),
        label.end(),
        style.Font.size(),
        style.Font.font());

    controller()->renderer()->push_text_wrapped(
        gs_clamp(
            gs_vec2f(State.BoundingBox.Min.x, (State.BoundingBox.center() - textBoundingBox.size() * 0.5f).y),
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width()),
        label.begin(),
        label.end(),
        State.BoundingBox,
        style.Font.size(),
        style.Font.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Font.font());
}

void UIPopupAction::events(){}

// API
bool Frenchie::Application::GUI::begin_panel(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIPanel>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_panel()
{
    controller()->end_node<UIPanel>();
}

bool Frenchie::Application::GUI::begin_window(const std::string_view _ID, const std::string& _Title, bool* _Opened, const int _Settings)
{
    if(_Opened != nullptr && !(*_Opened))
        return false;

    render_setup_layout_style();

    if(controller()->begin_node<UIWindow>(_ID, _Settings | UINodeSettings_Singletone))
    {
        render_setup_layout_style();

        if(controller()->begin_node<UIWindowHeader>(next_id("Header"), _Settings))
        {
            UIWindowHeader* header = controller()->rendering_stack_top<UIWindowHeader>();
            header->Label  = controller()->absorb_text(_Title);
            header->Opened = _Opened;
            controller()->end_node<UIWindowHeader>();
        }

        render_setup_layout_style();

        if(controller()->begin_node<UIWindowPage>(next_id("Page"), UINodeSettings_None))
            return true;

        controller()->end_node<UIWindow>();
    }

    return false;
}

void Frenchie::Application::GUI::end_window()
{
    if(controller()->rendering_stack_top<UIWindowPage>())controller()->end_node<UIWindowPage>();
    if(controller()->rendering_stack_top<UIWindow>())controller()->end_node<UIWindow>();
}

bool Frenchie::Application::GUI::begin_tabs(const std::string_view _ID, const int _Settings)
{
    // direver code
    render_setup_layout_style();
    return controller()->begin_node<UITabs>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_tabs()
{
    controller()->end_node<UITabs>();
}

bool Frenchie::Application::GUI::begin_tab(const std::string_view _ID, const std::string& _Label, bool* _Opened, const int _Settings)
{
    UITabs* tabs = controller()->rendering_stack_top<UITabs>();
    if(tabs == nullptr)
        return false;

    const std::string tabID(_ID);
    if(_Opened != nullptr && !*_Opened)
    {        
        if(tabs->is_tab_active(controller()->request_node<UITabHeader>(tabID + "/Header")))
            tabs->select_tab(nullptr);
        
        return false;
    }

    render_setup_button_style();

    if(!controller()->begin_node<UITabHeader>(tabID + "/Header", UINodeSettings_None))
        return false;

    UITabHeader* header = controller()->rendering_stack_top<UITabHeader>();
    header->enable();
    header->Label = controller()->absorb_text(_Label);
    header->Opened = _Opened;
    header->Active = tabs->is_tab_active(header);
    controller()->end_node<UITabHeader>();

    // close tab
    if(is_current_node_mouse_clicked(header))
    {
        if(_Opened != nullptr && header->ButtonBox.contains(controller()->renderer()->get_cursor_postion()))
        {
            *_Opened = false;
            header->disable();
            if(tabs->is_tab_active(header))
                tabs->select_tab(nullptr);
            return false;
        }

        tabs->select_tab(header);
    }

    header->Active = tabs->is_tab_active(header);
    if(!header->Active)
        return false;

    render_setup_layout_style();
    return controller()->begin_node<UITabPage>(
        tabID + "/Page",
        _Settings & ~(UINodeSettings_Movable | UINodeSettings_Resizable | UINodeSettings_Singletone));
}

void Frenchie::Application::GUI::end_tab()
{
    controller()->end_node<UITabPage>();
}

bool Frenchie::Application::GUI::begin_scroll_area(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIScrollArea>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_scroll_area()
{
    controller()->end_node<UIScrollArea>();
}

bool Frenchie::Application::GUI::begin_vertical_stack(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIVerticalStack>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_vertical_stack()
{
    controller()->end_node<UIVerticalStack>();
}

bool Frenchie::Application::GUI::begin_horizontal_stack(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIHorizontalStack>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_horizontal_stack()
{
    controller()->end_node<UIHorizontalStack>();
}

bool Frenchie::Application::GUI::begin_grid(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIGrid>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_grid()
{
    controller()->end_node<UIGrid>();
}

bool Frenchie::Application::GUI::begin_grid_place(const int _Row, const int _Column, const int _Settings)
{
    render_setup_layout_style();

    if(controller()->begin_node<UIGridPlace>(next_id(Frenchie::Core::String::format("Place-%d-%d", _Row, _Column)), _Settings))
    {
        UIGridPlace* place = controller()->rendering_stack_top<UIGridPlace>();
        place->Row    = gs_max(_Row, 0);
        place->Column = gs_max(_Column, 0);
        return true;
    }

    return false;
}

void Frenchie::Application::GUI::end_grid_place()
{
    controller()->end_node<UIGridPlace>();
}

bool Frenchie::Application::GUI::begin_popup(const std::string_view _ID, bool _Show, bool _Hide, const int _Settings)
{
    next_rendering_order(UINodeRenderingOrder_Popup);
    render_setup_controlls_style();

    if(auto node = controller()->request_node<UIPopup>(_ID); node != nullptr)
    {
        if(_Show) node->Shown = true;
        if(_Hide) node->Shown = false;

        if(!node->Shown)
            node->disable();
        else
            node->enable();

        if(controller()->begin_node<UIPopup>(_ID, _Settings | UINodeSettings_Singletone))
            return true;
    }

    return false;
}

void Frenchie::Application::GUI::end_popup()
{
    controller()->end_node<UIPopup>();
}

bool Frenchie::Application::GUI::begin_menu(const std::string_view _ID, const std::string& _Text)
{
    if(controller()->rendering_stack_top())
    {
        UIPopup* popup = controller()->rendering_stack_top<UIPopup>();

        render_setup_button_style();

        if(controller()->begin_node<UIPopupButton>(std::string(_ID).append("/Button")))
        {
            UIPopupButton* widget = controller()->rendering_stack_top<UIPopupButton>();
            widget->Label    = controller()->absorb_text(_Text);
            widget->Settings = UINodeSettings_None;
            controller()->end_node<UIPopupButton>();
        }

        gs_2d_boxf box = current_bounding_box(controller()->rendered_stack_top());

        next_position(
            popup ?
                gs_vec2f(box.Min.x + box.width(), box.Min.y) :
                    gs_vec2f(box.Min.x, box.Max.y));        

        bool gone = false;

        for(UINode* scope = controller()->rendering_stack_top(); scope != nullptr; scope = scope->get_scope())
        {
            if(auto menu = dynamic_cast<UIPopup*>(scope); menu != nullptr && !menu->Shown)
                gone = true;
        }

        bool hovered = is_current_node_mouse_clicked(controller()->rendered_stack_top());

        if(popup && hovered)
        {
            if(UIPopup* child = controller()->request_node<UIPopup>(_ID); popup->Child != child)
            {
                if(popup->Child)
                    popup->Child->Shown = false;
                popup->Child = child;
            }
        }

        if(begin_popup(
            _ID,
              hovered,
              (Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed() &&
                !is_current_node_mouse_hovered(controller()->rendered_stack_top()) &&
                gs_vector_length(Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta()) < 8.f) || 
               gone,
              UINodeSettings_ResizeToContentHorizontally
            | UINodeSettings_ScrollableByWheel
            | UINodeSettings_ScrollableByArrows))
        {
            return true;
        }
        
        return false;
    }
    else
    {
        if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed(
            Frenchie::Application::ApplicationPlatformBackendMouseButton::ApplicationPlatformBackendMouseButtonRight))
        {
            next_position(controller()->renderer()->get_cursor_postion());  
        }    

        if(begin_popup(
            _ID,
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed(Frenchie::Application::ApplicationPlatformBackendMouseButton::ApplicationPlatformBackendMouseButtonRight),
            (Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked(Frenchie::Application::ApplicationPlatformBackendMouseButton::ApplicationPlatformBackendMouseButtonLeft) ||
             Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked(Frenchie::Application::ApplicationPlatformBackendMouseButton::ApplicationPlatformBackendMouseButtonMiddle)) &&
            gs_vector_length(Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta()) < 8.f,
              UINodeSettings_ResizeToContentHorizontally
            | UINodeSettings_ScrollableByWheel
            | UINodeSettings_ScrollableByArrows))
        {
            return true;
        }
    }

    return false;
}

void Frenchie::Application::GUI::end_menu()
{
    end_popup();
}

bool Frenchie::Application::GUI::begin_menubar(const std::string_view _ID)
{
    render_setup_layout_style();
    return controller()->begin_node<UIPopupBar>(_ID, UINodeSettings_ResizeToContentVertically);
}

void Frenchie::Application::GUI::end_menubar()
{
    controller()->end_node<UIPopupBar>();
}

bool Frenchie::Application::GUI::begin_combobox(const std::string_view _ID, const std::string& _Text)
{
    class UICombobox : public UINode
    {
    public:
        UICombobox(const std::string_view _ID) : UINode(_ID){}

        virtual ~UICombobox(){}

        virtual void layout() override
        {
            std::string_view text             = controller()->request_text(Label);
            UIStyle          textStyle        = render_request_node_style(this);
            gs_2d_boxf       textBoundingBox  = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
            float            textLineHeight   = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

            MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 2.f, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
            MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 2.f, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
            State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));
        }

        virtual void render() override
        {
            auto label = controller()->request_text(Label);
            auto style = render_request_node_style(this);

            // triangle
            float    triangleWidth    = style.Font.size();
            gs_vec2f trianglePosition = gs_vec2f(State.BoundingBox.Min.x + triangleWidth, State.BoundingBox.center().y - triangleWidth * 0.5f);

            // border
            controller()->renderer()->push_rectangle_filled(
                State.BoundingBox.Min,
                State.BoundingBox.Max,
                style.Border.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius(),
                style.Background.texture());

            // fill
            controller()->renderer()->push_rectangle_filled(
                State.BoundingBox.Min + style.Border.width(),
                State.BoundingBox.Max - style.Border.width(),
                style.Background.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius(),
                style.Background.texture());

            if(Clicked)
            {
                gs_vec2f p1 = gs_vec2f(trianglePosition.x - triangleWidth * 0.5, trianglePosition.y + triangleWidth * 0.35f);
                gs_vec2f p2 = gs_vec2f(p1.x + triangleWidth, p1.y);
                gs_vec2f p3 = gs_vec2f(p1.x + triangleWidth * 0.5, p1.y + triangleWidth * 0.5f);

                controller()->renderer()->push_triangle_filled(
                    p1,
                    p2,
                    p3,
                    style.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)depth()));
            }
            else
            {
                controller()->renderer()->push_triangle_filled(
                    gs_vec2f(trianglePosition.x, trianglePosition.y),
                    gs_vec2f(trianglePosition.x, trianglePosition.y + triangleWidth),
                    gs_vec2f(trianglePosition.x + triangleWidth * 0.5f, trianglePosition.y + triangleWidth * 0.5f),
                    style.Font.color(),
                    controller()->renderer()->calculate_transform_matrix((float)depth()));
            }

            // text
            gs_2d_boxf textBoundingBox = controller()->renderer()->calculate_bounding_box(
                label.begin(),
                label.end(),
                style.Font.size(),
                style.Font.font());

            controller()->renderer()->push_text_wrapped(
                gs_clamp(
                    gs_vec2f(trianglePosition.x + triangleWidth, (State.BoundingBox.center() - textBoundingBox.size() * 0.5f).y),
                    State.BoundingBox.Min + style.Border.width(),
                    State.BoundingBox.Max - style.Border.width()),
                label.begin(),
                label.end(),
                State.BoundingBox,
                style.Font.size(),
                style.Font.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Font.font());
        }

        virtual void events() override{}

        std::pair<int, int> Label;
        bool                Clicked{false};
    };

    render_setup_controlls_style();

    if(controller()->begin_node<UICombobox>(_ID, UINodeSettings_None))
    {
        UICombobox* widget = controller()->rendering_stack_top<UICombobox>();
        widget->Label      = controller()->absorb_text(_Text);
        controller()->end_node<UICombobox>();

        next_position(gs_vec2f(widget->State.BoundingBox.Min.x, widget->State.BoundingBox.Max.y));
        next_rendering_order(widget->get_order());

        if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked() &&
            gs_vector_length(Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta()) < 8.f)
        {
            if(is_current_node_mouse_hovered(widget))
                widget->Clicked = !widget->Clicked;
            else
                widget->Clicked = false;
        }

        next_width(current_bounding_box(widget).width());
        next_height(256.f);

        render_setup_controlls_style();

        if(begin_popup(std::string(_ID).append("/Popup"), widget->Clicked, !widget->Clicked, UINodeSettings_ScrollableByWheel))
            return true;

        return false;
    }

    return false;
}

void Frenchie::Application::GUI::end_combobox()
{
    end_popup();
}

bool Frenchie::Application::GUI::begin_tree(const std::string_view _ID, const std::string& _Text, const int _Settings)
{
    render_setup_controlls_style();

    if(controller()->begin_node<UITree>(_ID, UINodeSettings_None))
    {
        UITree* widget = controller()->rendering_stack_top<UITree>();
        widget->Label  = controller()->absorb_text(_Text);
        widget->Config = ([&]()->int
        {
            for (auto parent = widget->get_parent(); parent != nullptr; parent = parent->get_parent())
            {
                if(auto tree = dynamic_cast<UITree*>(parent); tree != nullptr)
                    return tree->Config;
            }

            return _Settings;
        })();

        if(widget->Opened)
            return true;

        controller()->end_node<UITree>();
        return false;
    }

    return true;
}

void Frenchie::Application::GUI::end_tree()
{
    controller()->end_node<UITree>();
}

bool Frenchie::Application::GUI::menu_action(const std::string_view _ID, const std::string& _Label)
{
    render_setup_button_style();

    if(controller()->begin_node<UIPopupAction>(_ID, UINodeSettings_None))
    {
        UIPopupAction* widget = controller()->rendering_stack_top<UIPopupAction>();
        widget->Label = controller()->absorb_text(_Label);
        controller()->end_node<UIPopupAction>();
        
        if(bool clicked = is_current_node_mouse_hovered(widget) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked(); clicked)
        {
            widget->Events = UINodeEvents_None;
            widget->Hover  = UINodeHover_None;
            return true;
        }
        
        return false;
    }

    return false;
}

bool Frenchie::Application::GUI::combobox_action(const std::string_view _ID, const std::string& _Label)
{
    return menu_action(_ID, _Label);
}

bool Frenchie::Application::GUI::input_string_multiline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<true>::create(_ID, _Input, _Settings, _Filter);
}

bool Frenchie::Application::GUI::input_string_singleline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<false>::create(_ID, _Input, _Settings, _Filter);
}

#define Type float
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%f", "%f", _Settings);
}
#undef Type

#define Type double
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%.4f", "%.4f", _Settings);
}
#undef Type

#define Type long double
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%.4f", "%.4f", _Settings);
}
#undef Type

#define Type int
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d", "%d", _Settings);
}
#undef Type

#define Type short
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d", "%d", _Settings);
}
#undef Type

#define Type unsigned short
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%u", "%u", _Settings);
}
#undef Type

#define Type unsigned int
template<> bool Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const int _Settings)
{
    return UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d", "%d", _Settings);
}
#undef Type

void Frenchie::Application::GUI::input_color(std::string_view _ID, gs_color* _Input)
{
    class UIInputColor : public UIHorizontalStack
    {
    public:
        UIInputColor(std::string_view _ID) : UIHorizontalStack(_ID){}
        virtual ~UIInputColor(){}

        virtual gs_2d_boxf get_clipping_box() const override
        {
            auto box = UIHorizontalStack::get_clipping_box();

            return gs_2d_boxf(box.Min - get_maximum_border_width(), box.Max + get_maximum_border_width());
        }

        void render() override{}

        gs_vec4ui Color{0};
    };

    if(controller()->begin_node<UIInputColor>(
        _ID,
        UINodeSettings_ResizeToContentVertically
        | UINodeSettings_VerticalAlignment_Center
        | UINodeSettings_HorizontalAlignment_Center
        | UINodeSettings_EnableNullMarginsAndPaddings))
    {
        UIInputColor* widget   = controller()->rendering_stack_top<UIInputColor>(); 
        bool          changed  = false;
        int           settings = UIInputScalarSettings_ReturnTrueOnEdit | UIInputScalarSettings_ReturnTrueOnEnter;

        if(UIInputScalar<gs_color>::create(next_id("R"), &widget->Color.x, 0, 255, 1, "R:%d", "%d", settings))
            changed = true;

        if(UIInputScalar<gs_color>::create(next_id("G"), &widget->Color.y, 0, 255, 1, "G:%d", "%d", settings))
            changed = true;

        if(UIInputScalar<gs_color>::create(next_id("B"), &widget->Color.z, 0, 255, 1, "B:%d", "%d", settings))
            changed = true;

        if(UIInputScalar<gs_color>::create(next_id("A"), &widget->Color.w, 0, 255, 1, "A:%d", "%d", settings))
            changed = true;

        next_width(controller()->rendered_stack_top()->get_maximum_font_size() * 2.f);
        next_height(current_bounding_box(controller()->rendered_stack_top()).height());
        image(next_id("Color"), _Input != nullptr ? *_Input : gs_color_rgba(0, 0, 0, 0));

        if(changed && _Input != nullptr)
        {
            *_Input = gs_color_rgba(widget->Color.x, widget->Color.y, widget->Color.z, widget->Color.w);
        }
        else
        {
            widget->Color.x = gs_color_rgba_get_r(_Input != nullptr ? *_Input : 0);
            widget->Color.y = gs_color_rgba_get_g(_Input != nullptr ? *_Input : 0);
            widget->Color.z = gs_color_rgba_get_b(_Input != nullptr ? *_Input : 0);
            widget->Color.w = gs_color_rgba_get_a(_Input != nullptr ? *_Input : 0);
        }

        controller()->end_node<UIInputColor>();
    }
}

void Frenchie::Application::GUI::color_picker_rgba(std::string_view _ID, gs_color* _Input)
{
    // nested types
    class UIColorInputRGBA : public UIVerticalStack
    {
    public:
        UIColorInputRGBA(std::string_view _ID) : UIVerticalStack(_ID){}
        virtual ~UIColorInputRGBA(){}
        gs_vec4ui Color{0};
    };

    class UIColorPaletteRGBA : public UINode
    {
    public:
        UIColorPaletteRGBA(std::string_view _ID) : UINode(_ID){}
        virtual ~UIColorPaletteRGBA(){}

        virtual void measure() override
        {
            Edited = (Events != UINodeEvents_None) && Edited;

            if(Color != nullptr)
            {
                if(!Edited)
                {
                    gs_color HSV = gs_color_rgb_to_hsv(*Color);
                    float    h   = (float)(gs_color_hsv_get_h(HSV) / 255.f);
                    float    s   = (float)(gs_color_hsv_get_s(HSV) / 255.f);
                    float    v   = (float)(gs_color_hsv_get_v(HSV) / 255.f);

                    // Hue is undefined for grayscale colors, so retain the current hue in that case.
                    if(s > gs_tiny<float>())
                    {
                        PaletteBoxSliderPosition         = gs_clamp(h / PaletteMaximumHue, 0.f, 1.f);
                        PaletteBoxSliderPreviousPosition = PaletteBoxSliderPosition;
                    }

                    // setup grdient slider position
                    GradientBoxSliderPosition         = gs_clamp(gs_vec2f(s, 1.f - v), gs_vec2f(0.f, 0.f), gs_vec2f(1.f, 1.f));
                    GradientBoxSliderPreviousPosition = GradientBoxSliderPosition;
                }
                else
                {
                    float h = PaletteMaximumHue * PaletteBoxSliderPosition;
                    float s = GradientBoxSliderPosition.x;
                    float v = 1.f - GradientBoxSliderPosition.y;
                    *Color = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(h * 255.f), (gs_color)(s * 255.f), (gs_color)(v * 255.f)));
                    *Color = gs_color_rgba(gs_color_rgba_get_r(*Color), gs_color_rgba_get_g(*Color), gs_color_rgba_get_b(*Color), gs_color_rgba_get_a(*Color));
                }
            }
        }

        virtual void layout() override
        {
            gs_vec2f gradientBoxSize = gs_vec2f(256.f, 256.f);
            gs_vec2f paletteBoxSize  = gs_vec2f(32.f, 256.f);

            gs_vec2f padding   = gs_vec2f(8.f);
            gs_vec2f position  = State.BoundingBox.Min;
            gs_vec2f totalSize = gradientBoxSize + paletteBoxSize + padding;

            // calculate gradient box
            {
                gs_vec2f size = gs_vec2f((gradientBoxSize / totalSize * State.BoundingBox.size()).x, State.BoundingBox.height());
                GradientBox   = gs_2d_boxf(position, position + size);
                position     += gs_vec2f(size.x + padding.x, 0.f);
            }

            // calculate palette box
            {
                gs_vec2f size = gs_vec2f((paletteBoxSize / totalSize * State.BoundingBox.size()).x, State.BoundingBox.height());
                PaletteBox    = gs_2d_boxf(position, position + size);
                position     += gs_vec2f(size.x + padding.x, 0.f);
            }
        }

        virtual void render() override
        {
            auto style = render_request_node_style(this);

            // render color palette box
            {
                int      sectors  = (int)(PaletteMaximumHue / PaletteHueStep);
                gs_vec2f position = PaletteBox.Min;
                gs_vec2f size     = gs_vec2f(PaletteBox.width(), PaletteBox.height() / (sectors - 1));
                
                for (int i = 1; i < sectors; i++)
                {
                    gs_color sourceColor = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)((float)(i - 1) * PaletteHueStep * 255.f), 255, 255));
                    gs_color targetColor = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)((float)(i - 0) * PaletteHueStep * 255.f), 255, 255));
                    gs_color colors[4] = {sourceColor, sourceColor, targetColor, targetColor};
                    gs_vec2f points[4] = {position, position + gs_vec2f(size.x, 0.f), position + gs_vec2f(size.x, size.y), position + gs_vec2f(0.f, size.y)};
                    
                    controller()->renderer()->push_poly_filled(
                        points,
                        colors,
                        4,
                        controller()->renderer()->calculate_transform_matrix((float)depth()));
                    
                    position += gs_vec2f(0.f, size.y);
                }
                
                // palette slider
                gs_2d_boxf paletteSlider = gs_2d_boxf(
                    PaletteBox.Min + gs_vec2f(0.f, PaletteBoxSliderPosition) * PaletteBox.size() * 0.9f,
                    PaletteBox.Min + gs_vec2f(0.f, PaletteBoxSliderPosition) * PaletteBox.size() * 0.9f + gs_vec2f(PaletteBox.width(), PaletteBox.height() * 0.1f));

                controller()->renderer()->push_rectangle_filled(
                    paletteSlider.Min,
                    paletteSlider.Max,
                    gs_color_rgba(0, 0, 0, 255),
                    controller()->renderer()->calculate_transform_matrix((float)depth()),
                    style.Border.radius());

                controller()->renderer()->push_rectangle_filled(
                    paletteSlider.Min + gs_vec2f(4.f),
                    paletteSlider.Max - gs_vec2f(4.f),
                    paletteSlider.contains(controller()->renderer()->get_cursor_postion()) || PaletteBoxSliderIsMoving ?
                        gs_color_rgba(128, 128, 128, 255) :
                            gs_color_rgba(255, 255, 255, 255),
                    controller()->renderer()->calculate_transform_matrix((float)depth()),
                    style.Border.radius());
            }

            // render color gradient box
            {
                float h = PaletteMaximumHue * PaletteBoxSliderPosition;

                gs_color c1 = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(h * 255.f), 0, 255));
                gs_color c2 = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(h * 255.f), 255, 255));
                gs_color c3 = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(h * 255.f), 255, 0));

                // gradient box
                gs_color colors[4] = {c1, c2, c3, c3};
                gs_vec2f points[4] = {gs_vec2f(GradientBox.Min.x, GradientBox.Min.y), gs_vec2f(GradientBox.Max.x, GradientBox.Min.y), gs_vec2f(GradientBox.Max.x, GradientBox.Max.y), gs_vec2f(GradientBox.Min.x, GradientBox.Max.y),};
                
                controller()->renderer()->push_poly_filled(
                    points,
                    colors,
                    4,
                    controller()->renderer()->calculate_transform_matrix((float)depth()),
                    style.Border.radius());

                // gradient box slider
                gs_2d_boxf gradientBoxSlider = gs_2d_boxf(
                    GradientBox.Min + GradientBoxSliderPosition * GradientBox.size() * 0.9f,
                    GradientBox.Min + GradientBoxSliderPosition * GradientBox.size() * 0.9f + GradientBox.size() * 0.1f);

                controller()->renderer()->push_rectangle_filled(
                    gradientBoxSlider.Min,
                    gradientBoxSlider.Max,
                    gs_color_rgba(0, 0, 0, 255),
                    controller()->renderer()->calculate_transform_matrix((float)depth()),
                    style.Border.radius());

                gs_color color = Color != nullptr ? *Color : gs_color_rgb(255, 255, 255);
                    
                controller()->renderer()->push_rectangle_filled(
                    gradientBoxSlider.Min + gs_vec2f(4.f),
                    gradientBoxSlider.Max - gs_vec2f(4.f),
                    gs_color_rgb(gs_color_rgba_get_r(color), gs_color_rgba_get_g(color), gs_color_rgba_get_b(color)),
                    controller()->renderer()->calculate_transform_matrix((float)depth()),
                    style.Border.radius());
            }
        }

        virtual void events() override
        {
            const bool     mouseDown       = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down();
            const bool     mousePressed    = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed();
            const gs_vec2f cursorPosition  = controller()->renderer()->get_cursor_postion();
            const gs_vec2f cursorDragDelta = Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta();

            // stop catching
            if(!mouseDown)
            {
                PaletteBoxSliderIsMoving  = false;
                GradientBoxSliderIsMoving = false;
                Edited                    = false;
            }

            // catch vertical color palette event
            if(((PaletteBox.contains(cursorPosition) && mousePressed) || PaletteBoxSliderIsMoving) && !GradientBoxSliderIsMoving)
            {
                if(mousePressed)
                {
                    PaletteBoxSliderPosition         = ((cursorPosition - PaletteBox.Min - PaletteBox.size() * 0.1f * 0.5f) / PaletteBox.size() / 0.9f).y;
                    PaletteBoxSliderPreviousPosition = PaletteBoxSliderPosition;
                }

                PaletteBoxSliderPosition = gs_clamp(PaletteBoxSliderPreviousPosition + (cursorDragDelta / PaletteBox.size() / 0.9f).y, 0.f, 1.f);
                PaletteBoxSliderIsMoving = true;
                Edited                   = true;
                Events                  |= UINodeEvents_Other;
                return;
            }

            // catch gradient color modifier event
            if(((GradientBox.contains(cursorPosition) && mousePressed) || GradientBoxSliderIsMoving) && !PaletteBoxSliderIsMoving)
            {
                if(mousePressed)
                {
                    GradientBoxSliderPosition         = (cursorPosition - GradientBox.Min - GradientBox.size() * 0.1f * 0.5f) / GradientBox.size() / 0.9f;
                    GradientBoxSliderPreviousPosition = GradientBoxSliderPosition;
                }

                GradientBoxSliderPosition = gs_clamp(GradientBoxSliderPreviousPosition + cursorDragDelta / GradientBox.size() / 0.9f, gs_vec2f(0.f, 0.f), gs_vec2f(1.f, 1.f));
                GradientBoxSliderIsMoving = true;
                Edited                    = true;
                Events                   |= UINodeEvents_Other;
                return;
            }
        }

        bool take_edited()
        {
            const bool edited = Edited;
            if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            {
                Edited                    = false;
                PaletteBoxSliderIsMoving  = false;
                GradientBoxSliderIsMoving = false;
            }
            return edited;
        }

        gs_color* Color{nullptr};
        bool      Edited   = false;

    private:
        // slider attributes

        // gradient box
        gs_2d_boxf GradientBox                       = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(0.f, 0.f));
        gs_vec2f   GradientBoxSliderPosition         = gs_vec2f(0.f, 0.f);
        gs_vec2f   GradientBoxSliderPreviousPosition = gs_vec2f(0.f, 0.f);
        bool       GradientBoxSliderIsMoving         = false;

        // palette box
        float      PaletteMaximumHue                 = 1.00f;
        float      PaletteHueStep                    = 0.01f;
        
        gs_2d_boxf PaletteBox                        = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(0.f, 0.f));
        float      PaletteBoxSliderPosition          = 0.f;
        float      PaletteBoxSliderPreviousPosition  = 0.f;
        bool       PaletteBoxSliderIsMoving          = false;
    };

    // driver code
    render_setup_layout_style();

    if(controller()->begin_node<UIColorInputRGBA>(_ID, UINodeSettings_VerticalAlignment_Center | UINodeSettings_HorizontalAlignment_Center))
    {
        UIColorInputRGBA* widget   = controller()->rendering_stack_top<UIColorInputRGBA>(); 
        bool              changed  = false;
        int               settings = UIInputScalarSettings_ReturnTrueOnEdit | UIInputScalarSettings_ReturnTrueOnEnter;
        float             weight   = 0.7f;

        // palette
        render_setup_layout_style();

        if(controller()->begin_node<UIColorPaletteRGBA>(next_id("Palette")))
        {
            UIColorPaletteRGBA* palette = controller()->rendering_stack_top<UIColorPaletteRGBA>();
            palette->Color = _Input;

            if(palette->Edited)
            {
                widget->Color.x = gs_color_rgba_get_r(_Input != nullptr ? *_Input : 0);
                widget->Color.y = gs_color_rgba_get_g(_Input != nullptr ? *_Input : 0);
                widget->Color.z = gs_color_rgba_get_b(_Input != nullptr ? *_Input : 0);
                widget->Color.w = gs_color_rgba_get_a(_Input != nullptr ? *_Input : 0);
            }

            controller()->end_node<UIColorPaletteRGBA>();
        }

        // editors
        auto add_color_channel_editor = [&](const std::string_view _ID, gs_color* _Input, const int _Component)
        {
            render_setup_layout_style();

            if(begin_horizontal_stack(next_id(_ID), UINodeSettings_ResizeToContentVertically))
            {
                gs_color    source;
                gs_color    target;
                const char* format = nullptr;

                const char  redFormat  [] = "R:%d";
                const char  greenFormat[] = "G:%d";
                const char  blueFormat [] = "B:%d";
                const char  alphaFormat[] = "A:%d";

                switch (_Component)
                {
                case 0:
                    source = gs_color_rgb(0, widget->Color.y, widget->Color.z);
                    target = gs_color_rgb(255, widget->Color.y, widget->Color.z);
                    format = redFormat;
                    break;
                
                case 1:
                    source = gs_color_rgb(widget->Color.x, 0, widget->Color.z);
                    target = gs_color_rgb(widget->Color.x, 255, widget->Color.z);
                    format = greenFormat;
                    break;

                case 2:
                    source = gs_color_rgb(widget->Color.x, widget->Color.y, 0);
                    target = gs_color_rgb(widget->Color.x, widget->Color.y, 255);
                    format = blueFormat;
                    break;

                case 3:
                    source = gs_color_rgba(widget->Color.x, widget->Color.y, widget->Color.z, 0);
                    target = gs_color_rgba(widget->Color.x, widget->Color.y, widget->Color.z, 255);
                    format = alphaFormat;
                    break;
                }

                next_width(current_bounding_box(controller()->rendering_stack_top()).width() * weight);
                if(input_scalar_slider<gs_color>(next_id("Slider"), _Input, 0, 255, 1, std::pair{source, target}))
                    changed = true;

                next_width(current_bounding_box(controller()->rendering_stack_top()).width() * (1.f - weight));
                if(UIInputScalar<gs_color>::create(next_id("EditorR"), _Input, 0, 255, 1, format, "%d", settings))
                    changed = true;

                end_horizontal_stack();
            }
        };

        add_color_channel_editor("R", &widget->Color.x, 0);
        add_color_channel_editor("G", &widget->Color.y, 1);
        add_color_channel_editor("B", &widget->Color.z, 2);
        add_color_channel_editor("A", &widget->Color.w, 3);

        // image
        next_height(current_bounding_box(controller()->rendered_stack_top()).height());
        image(next_id("Color"), gs_color_rgba(widget->Color.x, widget->Color.y, widget->Color.z, widget->Color.w));

        // sync
        if(changed && _Input != nullptr)
        {
            *_Input = gs_color_rgba(widget->Color.x, widget->Color.y, widget->Color.z, widget->Color.w);
        }
        else
        {
            widget->Color.x = gs_color_rgba_get_r(_Input != nullptr ? *_Input : 0);
            widget->Color.y = gs_color_rgba_get_g(_Input != nullptr ? *_Input : 0);
            widget->Color.z = gs_color_rgba_get_b(_Input != nullptr ? *_Input : 0);
            widget->Color.w = gs_color_rgba_get_a(_Input != nullptr ? *_Input : 0);
        }

        controller()->end_node<UIColorInputRGBA>();
    }
}

void Frenchie::Application::GUI::color_picker_hsva(std::string_view _ID, gs_color* _Input)
{
    // nested types
    class UIColorInputHSVA : public UIVerticalStack
    {
    public:
        UIColorInputHSVA(std::string_view _ID) : UIVerticalStack(_ID){}
        virtual ~UIColorInputHSVA(){}
        gs_vec4ui Color{0};
    };

    class UIColorPaletteHSVA : public UINode
    {
    public:
        UIColorPaletteHSVA(std::string_view _ID) : UINode(_ID){}
        virtual ~UIColorPaletteHSVA(){}

        virtual void measure() override
        {
            Edited = (Events != UINodeEvents_None) && Edited;

            if(Color != nullptr)
            {
                if(!Edited)
                {
                    gs_color HSV            = gs_color_rgb_to_hsv(*Color);
                    float    vectorLength   = (float)gs_color_hsv_get_s(HSV) / 255.f;
                    float    vectorArgument = (float)gs_color_hsv_get_h(HSV) / 255.f * (float)PI2;

                    EllipseSliderPosition   = gs_vec2f(cos(vectorArgument), sin(vectorArgument)) * vectorLength;
                }
                else
                {
                    float s = (float)gs_vector_length(EllipseSliderPosition);
                    float h = (float)gs_vector_argument(EllipseSliderPosition);
                    if(h < 0.f) h += (float)PI2;

                    gs_color transparency = gs_color_rgba_get_a(*Color);
                    gs_color brightness   = 255;
                    gs_color saturation   = (gs_color)(s * 255.f);
                    gs_color hue          = (gs_color)(h / PI2 * 255.f);

                    // calculate color
                    gs_color RGB = gs_color_hsv_to_rgb(gs_color_hsv(hue, saturation, brightness));
                    *Color = gs_color_rgba(gs_color_rgba_get_r(RGB), gs_color_rgba_get_g(RGB), gs_color_rgba_get_b(RGB), transparency);
                }
            }
        }

        virtual void layout() override
        {
            Ellipse = gs_2d_ellipsef(
                State.BoundingBox.center(),
                gs_min(State.BoundingBox.width(), State.BoundingBox.height()) * 0.4f);

            EllipseSlider = gs_2d_ellipsef(
                Ellipse.Center + EllipseSliderPosition * gs_vec2f(Ellipse.MinorRadius, Ellipse.MajorRadius),
                Ellipse.MinorRadius * 0.1f,
                Ellipse.MajorRadius * 0.1f);
        }

        virtual void render() override
        {
            auto style = render_request_node_style(this);

            float s = (float)gs_vector_length(EllipseSliderPosition);
            float h = (float)gs_vector_argument(EllipseSliderPosition);
            if(h < 0.f) h += (float)PI2;

            gs_color brightness   = 255;
            gs_color saturation   = (gs_color)(s * 255.f);
            gs_color hue          = (gs_color)(h / PI2 * 255.f);

            // render ellipse

            // ellipse
            const float sourceAngle = 0.f;
            const float targetAngle = 360.f;
            const float delta       = 360.f / 64.f;

            for (float angle = sourceAngle; angle < targetAngle; angle += delta)
            {
                gs_vec2f points[3] =
                {
                    Ellipse.Center,
                    gs_vec2f(Ellipse.Center.x + Ellipse.MinorRadius * cos(gs_to_radians(angle)), Ellipse.Center.y + Ellipse.MajorRadius * sin(gs_to_radians(angle))),
                    gs_vec2f(Ellipse.Center.x + Ellipse.MinorRadius * cos(gs_to_radians(angle + delta)), Ellipse.Center.y + Ellipse.MajorRadius * sin(gs_to_radians(angle + delta)))
                };

                gs_color colors[3] =
                {
                    gs_color_rgba(255, 255, 255, 255),
                    gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(angle / 360.f * 255.f), 255, brightness)),
                    gs_color_hsv_to_rgb(gs_color_hsv((gs_color)((angle + delta) / 360.f * 255.f), 255, brightness))
                };

                controller()->renderer()->build_poly_mesh_filled(points, colors, nullptr, 3);
            }

            controller()->renderer()->push_rendering_command(
                controller()->renderer()->calculate_transform_matrix((float)depth()));

            // slider
            controller()->renderer()->push_arc_filled(
                EllipseSlider.Center,
                EllipseSlider.MinorRadius,
                EllipseSlider.MajorRadius,
                0.f,
                360.f,
                gs_color_rgba(0, 0, 0, 255),
                controller()->renderer()->calculate_transform_matrix((float)depth()));

            controller()->renderer()->push_arc_filled(
                EllipseSlider.Center,
                EllipseSlider.MinorRadius * 0.8f,
                EllipseSlider.MajorRadius * 0.8f,
                0.f,
                360.f,
                gs_color_hsv_to_rgb(gs_color_hsv(hue, saturation, brightness)),
                controller()->renderer()->calculate_transform_matrix((float)depth()));
        }

        virtual void events() override
        {
            const bool     mouseDown       = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down();
            const bool     mousePressed    = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed();
            const gs_vec2f cursorPosition  = controller()->renderer()->get_cursor_postion();
            const gs_vec2f cursorDragDelta = Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta();

            if(!mouseDown)
            {
                EllipseSliderIsMoving = false;
                Edited                = false;
                return;
            }

            // catch ellipse slider event
            if(((Ellipse.contains(cursorPosition) && mousePressed) || EllipseSliderIsMoving))
            {
                if(mousePressed)
                {
                    EllipseSliderPosition         = (cursorPosition - Ellipse.Center) / gs_vec2f(Ellipse.MinorRadius, Ellipse.MajorRadius);
                    EllipseSliderPreviousPosition = EllipseSliderPosition;
                }

                gs_vec2f radiusVector = (EllipseSliderPreviousPosition + cursorDragDelta / gs_vec2f(Ellipse.MinorRadius, Ellipse.MajorRadius));
                EllipseSliderPosition = gs_vector_normalize(radiusVector) * gs_clamp((float)gs_vector_length(radiusVector), 0.f, 1.f);
                EllipseSliderIsMoving = true;
                Edited                = true;
                Events               |= UINodeEvents_Other;
                return;
            }
        }

        gs_color* Color {nullptr};
        bool      Edited{false};

    private:

        // ellipse
        gs_2d_ellipsef Ellipse                            = gs_2d_ellipsef(0.f, 0.f);
        gs_2d_ellipsef EllipseSlider                      = gs_2d_ellipsef(0.f, 0.f);
        gs_vec2f       EllipseSliderPosition              = gs_vec2f(0.f, 0.f);
        gs_vec2f       EllipseSliderPreviousPosition      = gs_vec2f(0.f, 0.f);
        bool           EllipseSliderIsMoving              = false;
    };

    class UIColorHueSlider : public UINode
    {
    public:
        UIColorHueSlider(const std::string_view _ID) : UINode(_ID)
        {
            State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 256.f));
        }

        virtual ~UIColorHueSlider(){}

        virtual void layout () override
        {
            UIStyle style      = render_request_node_style(this);
            float   lineHeight = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

            State.BoundingBox = gs_2d_boxf(
                State.BoundingBox.Min,
                State.BoundingBox.Min + gs_clamp(
                    State.BoundingBox.size(),
                    (MinimumSize = gs_vec2f(MinimumSize.x, lineHeight)),
                    (MaximumSize = gs_vec2f(MaximumSize.x, lineHeight))));

            // calculate geometry
            SliderPosition =
                Value != nullptr ?
                    gs_clamp<float>((float)(*Value - Minimum) / (float)(Maximum - Minimum), 0.f, 1.f) :
                        0.f;
            
            SliderBox = gs_2d_boxf(
                State.BoundingBox.Min + gs_vec2f(SliderPosition * (State.BoundingBox.width() - SliderBox.width()), 0.f),
                State.BoundingBox.Min + gs_vec2f(SliderPosition * (State.BoundingBox.width() - SliderBox.width()), 0.f) + State.BoundingBox.height());
        }

        virtual void render () override
        {
            UIStyle  style      = render_request_node_style(this);
            gs_color brightness = 255;

            // border
            const float sourceAngle = 0.f;
            const float targetAngle = 360.f;
            const float ratio       = 1.f / 64.f;
            const float delta       = 360.f * ratio;
            const float move        = State.BoundingBox.width() * ratio;

            gs_2d_boxf box = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_vec2f(move, State.BoundingBox.height()));

            for (float angle = sourceAngle; angle < targetAngle; angle += delta)
            {
                auto s = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)(angle / 360.f * 255.f), 255, brightness));
                auto t = gs_color_hsv_to_rgb(gs_color_hsv((gs_color)((angle + delta) / 360.f * 255.f), 255, brightness));

                gs_color colors[4] = {s, t, t, s};
                gs_vec2f points[4] = {box.top_left(), box.top_right(), box.bottom_right(), box.bottom_left()};

                controller()->renderer()->build_poly_mesh_filled(points, colors, nullptr, 4);

                box = gs_2d_boxf(box.Min + gs_vec2f(move, 0.f), box.Max + gs_vec2f(move, 0.f));
            }

            controller()->renderer()->push_rendering_command(
                controller()->renderer()->calculate_transform_matrix((float)depth()));

            // slider
            controller()->renderer()->push_rectangle_filled(
                SliderBox.Min + style.Border.width(),
                SliderBox.Max - style.Border.width(),
                style.Background.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius());
        }

        virtual void gizmos () override{}

        virtual void events () override
        {
            if(!get_visible_box().contains(controller()->renderer()->get_cursor_postion()))
                return;

            if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                SliderMoved            = true;
                SliderPosition         = (controller()->renderer()->get_cursor_postion().x - State.BoundingBox.Min.x - SliderBox.width() * 0.5f) / (State.BoundingBox.width() - SliderBox.width());
                SliderPreviousPosition = SliderPosition;
            }

            if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down() || Value == nullptr)
                SliderMoved = false;

            if(SliderMoved)
            {
                SliderPosition = gs_clamp(
                    SliderPreviousPosition + Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().x / (State.BoundingBox.width() - SliderBox.width()),
                    0.f,
                    1.f);

                Events |= UINodeEvents_Moved;

                if(Value != nullptr)
                    *Value = (gs_color)((float)Minimum + (float)(Maximum - Minimum) * SliderPosition);

                return;
            }

            UINode::events();
        }

        static bool create(std::string_view _ID, gs_color* _Input, const gs_color _Min, const gs_color _Max, const int _Delta)
        {
            render_setup_button_style();

            if(controller()->begin_node<UIColorHueSlider>(_ID))
            {
                UIColorHueSlider* widget = controller()->rendering_stack_top<UIColorHueSlider>();
                widget->Value    = _Input;
                widget->Minimum  = _Min;
                widget->Maximum  = _Max;
                widget->Delta    = _Delta;
                widget->Settings = UINodeSettings_None;
                const bool moved = widget->SliderMoved;
                if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
                    widget->SliderMoved = false;
                controller()->end_node<UIColorHueSlider>();
                return moved;
            }

            return false;
        }

        gs_color* Value  {nullptr};
        gs_color  Minimum{(gs_color)0};
        gs_color  Maximum{(gs_color)1};
        int       Delta  {1};

    private:
        gs_2d_boxf SliderBox;
        bool       SliderMoved            {false};
        float      SliderPosition         {0.f};
        float      SliderPreviousPosition {0.f};
    };

    // driver code
    render_setup_layout_style();

    if(controller()->begin_node<UIColorInputHSVA>(_ID, UINodeSettings_VerticalAlignment_Center | UINodeSettings_HorizontalAlignment_Center))
    {
        UIColorInputHSVA* widget   = controller()->rendering_stack_top<UIColorInputHSVA>(); 
        bool              changed  = false;
        int               settings = UIInputScalarSettings_ReturnTrueOnEdit | UIInputScalarSettings_ReturnTrueOnEnter;
        float             weight   = 0.7f;
        const auto to_display_value = [](const gs_color _Value, const gs_color _Maximum)
        {
            return (gs_color)roundf((float)_Value * (float)_Maximum / 255.f);
        };
        const auto to_hsv_value = [](const gs_color _Value, const gs_color _Maximum)
        {
            return (gs_color)roundf((float)_Value * 255.f / (float)_Maximum);
        };

        // palette
        render_setup_layout_style();

        if(controller()->begin_node<UIColorPaletteHSVA>(next_id("Palette")))
        {
            UIColorPaletteHSVA* palette = controller()->rendering_stack_top<UIColorPaletteHSVA>();
            palette->Color = _Input;

            if(palette->Edited)
            {
                gs_color color  = gs_color_rgb_to_hsv(_Input != nullptr ? *_Input : 0);

                widget->Color.x = to_display_value(gs_color_hsv_get_h(color), 360);
                widget->Color.y = to_display_value(gs_color_hsv_get_s(color), 100);
                widget->Color.z = to_display_value(gs_color_hsv_get_v(color), 100);
                widget->Color.w = gs_color_rgba_get_a(_Input != nullptr ? *_Input : 0);
            }

            controller()->end_node<UIColorPaletteHSVA>();
        }

        // hue
        render_setup_layout_style();
        if(begin_horizontal_stack(next_id("H"), UINodeSettings_ResizeToContentVertically))
        {
            next_width(current_bounding_box(controller()->rendering_stack_top()).width() * weight);
            if(UIColorHueSlider::create(next_id("Slider"), &widget->Color.x, 0, 360, 1))
                changed = true;

            next_width(current_bounding_box(controller()->rendering_stack_top()).width() * (1.f - weight));
            if(UIInputScalar<gs_color>::create(next_id("Editor"), &widget->Color.x, 0, 360, 1, "H:%d", "%d", settings))
                changed = true;

            end_horizontal_stack();
        }

        // saturation, lightness and transparency
        auto add_color_channel_editor = [&](const std::string_view _ID, gs_color* _Input, const int _Component)
        {
            render_setup_layout_style();

            if(begin_horizontal_stack(next_id(_ID), UINodeSettings_ResizeToContentVertically))
            {
                gs_color    source;
                gs_color    target;
                const char* format = nullptr;

                const char  greenFormat[] = "S:%d";
                const char  blueFormat [] = "V:%d";
                const char  alphaFormat[] = "A:%d";

                switch (_Component)
                {
                case 1: // S
                    source = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), 0, to_hsv_value(widget->Color.z, 100)));
                    target = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), 255, to_hsv_value(widget->Color.z, 100)));
                    format = greenFormat;
                    break;

                case 2: // V
                    source = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), to_hsv_value(widget->Color.y, 100), 0));
                    target = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), to_hsv_value(widget->Color.y, 100), 255));
                    format = blueFormat;
                    break;

                case 3: // A
                    auto s = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), to_hsv_value(widget->Color.y, 100), to_hsv_value(widget->Color.z, 100)));
                    source = gs_color_rgba(gs_color_rgba_get_r(s), gs_color_rgba_get_g(s), gs_color_rgba_get_b(s), 0);
                    target = gs_color_rgba(gs_color_rgba_get_r(s), gs_color_rgba_get_g(s), gs_color_rgba_get_b(s), 255);
                    format = alphaFormat;
                    break;
                }

                if(_Component < 3)
                {
                    next_width(current_bounding_box(controller()->rendering_stack_top()).width() * weight);
                    if(input_scalar_slider<gs_color>(next_id("Slider"), _Input, 0, 100, 1, std::pair{source, target}))
                        changed = true;

                    next_width(current_bounding_box(controller()->rendering_stack_top()).width() * (1.f - weight));
                    if(UIInputScalar<gs_color>::create(next_id("EditorR"), _Input, 0, 100, 1, format, "%d", settings))
                        changed = true;
                }
                else
                {
                    next_width(current_bounding_box(controller()->rendering_stack_top()).width() * weight);
                    if(input_scalar_slider<gs_color>(next_id("Slider"), _Input, 0, 255, 1, std::pair{source, target}))
                        changed = true;

                    next_width(current_bounding_box(controller()->rendering_stack_top()).width() * (1.f - weight));
                    if(UIInputScalar<gs_color>::create(next_id("EditorR"), _Input, 0, 255, 1, format, "%d", settings))
                        changed = true;   
                }

                end_horizontal_stack();
            }
        };

        add_color_channel_editor("S", &widget->Color.y, 1);
        add_color_channel_editor("V", &widget->Color.z, 2);
        add_color_channel_editor("A", &widget->Color.w, 3);

        gs_color color = gs_color_hsv_to_rgb(gs_color_hsv(to_hsv_value(widget->Color.x, 360), to_hsv_value(widget->Color.y, 100), to_hsv_value(widget->Color.z, 100)));

        // image
        next_height(current_bounding_box(controller()->rendered_stack_top()).height());
        image(next_id("Color"), gs_color_rgba(gs_color_rgba_get_r(color), gs_color_rgba_get_g(color), gs_color_rgba_get_b(color), widget->Color.w));

        // sync
        if(changed && _Input != nullptr)
        {
            *_Input = gs_color_rgba(
                gs_color_rgba_get_r(color),
                gs_color_rgba_get_g(color),
                gs_color_rgba_get_b(color),
                widget->Color.w);
        }
        else
        {
            gs_color color  = gs_color_rgb_to_hsv(_Input != nullptr ? *_Input : 0);
            widget->Color.x = to_display_value(gs_color_hsv_get_h(color), 360);
            widget->Color.y = to_display_value(gs_color_hsv_get_s(color), 100);
            widget->Color.z = to_display_value(gs_color_hsv_get_v(color), 100);
            widget->Color.w = gs_color_rgba_get_a(_Input != nullptr ? *_Input : 0);
        }

        controller()->end_node<UIColorInputHSVA>();
    }
}