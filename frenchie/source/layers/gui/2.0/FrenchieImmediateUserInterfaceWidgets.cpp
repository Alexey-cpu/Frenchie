#include <FrenchieImmediateUserInterfaceWidgets.hpp>
#include <FrenchieImmediateUserInterfaceLayouts.hpp>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

// UILabel
UILabel::UILabel(const std::string_view _ID) : UINode(_ID){}
UILabel::~UILabel(){}

void UILabel::layout()
{
    std::string_view text            = controller()->request_text(Text);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
    float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

    MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
    MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));
}

void UILabel::render()
{
    std::string_view text            = controller()->request_text(Text);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());

    controller()->renderer()->push_text_wrapped(
        gs_vec2f(State.BoundingBox.Min.x, State.BoundingBox.center().y - textBoundingBox.height() * 0.5f),
        text.begin(),
        text.end(),
        MaximumSymbolsCount,
        textStyle.Font.size(),
        textStyle.Font.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        textStyle.Font.font());
}

void UILabel::gizmos(){}
void UILabel::events(){}

void UILabel::create(std::string_view _ID, std::pair<int, int> _Text, const int _MaximumSymbolsCount)
{
    render_setup_labels_style();

    if(controller()->begin_node<UILabel>(_ID))
    {
        UILabel* widget = controller()->rendering_stack_top<UILabel>();
        widget->Text                = _Text;
        widget->MaximumSymbolsCount = _MaximumSymbolsCount;
        widget->Settings            = UINodeSettings_None;
        controller()->end_node<UILabel>();
    }
}

// UIPushButton
UIPushButton::UIPushButton(const std::string_view _ID) : UINode(_ID)
{
    State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 128.f));
}

UIPushButton::~UIPushButton(){}

void UIPushButton::layout(){}

void UIPushButton::render()
{
    auto style = render_request_node_style(this);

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
    auto label = controller()->request_text(Label);

    gs_2d_boxf textBoundingBox = controller()->renderer()->calculate_bounding_box(
        label.begin(),
        label.end(),
        style.Font.size(),
        style.Font.font());

    controller()->renderer()->push_text_wrapped(
        gs_clamp(
            State.BoundingBox.center() - textBoundingBox.size() * 0.5f,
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

void UIPushButton::gizmos(){}

void UIPushButton::events()
{
    if(!get_visible_box().contains(controller()->renderer()->get_cursor_postion()))
        return;

    Clicked = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked();
    UINode::events();
}

bool UIPushButton::create(std::string_view _ID, std::pair<int, int> _Label)
{
    render_setup_button_style();

    if(controller()->begin_node<UIPushButton>(_ID))
    {
        UIPushButton* widget = controller()->rendering_stack_top<UIPushButton>();
        widget->Label    = _Label;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UIPushButton>();
        return widget->Clicked;
    }

    return false;
}

// UIPopupButton
UIPopupButton::UIPopupButton(const std::string_view _ID) : UINode(_ID){}
UIPopupButton::~UIPopupButton(){}

void UIPopupButton::layout()
{
    std::string_view text            = controller()->request_text(Label);
    UIStyle          textStyle       = render_request_node_style(this);
    gs_2d_boxf       textBoundingBox = controller()->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
    float            textLineHeight  = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

    MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
    MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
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
}

void UIPopupButton::gizmos(){}

void UIPopupButton::events(){}

bool UIPopupButton::create (std::string_view _ID, std::pair<int, int> _Label)
{
    render_setup_button_style();

    if(controller()->begin_node<UIPopupButton>(_ID))
    {
        UIPopupButton* widget = controller()->rendering_stack_top<UIPopupButton>();
        widget->Label    = _Label;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UIPopupButton>();
        return widget->Clicked;
    }

    return false;
}

// UICheckBox
UICheckBox::UICheckBox(const std::string_view _ID) : UINode(_ID){}
UICheckBox::~UICheckBox(){}

void UICheckBox::layout ()
{
    MinimumSize       = compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());
    MaximumSize       = MinimumSize;
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
}

void UICheckBox::render()
{
    auto style = render_request_node_style(this);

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

    // tick
    if(Checked != nullptr && *Checked)
    {
        gs_2d_linef line = gs_2d_linef(
            gs_vec2f(
                State.BoundingBox.center().x,
                State.BoundingBox.center().y + State.BoundingBox.height() * 0.5f * 0.5f),
            gs_vec2f(
                State.BoundingBox.center().x - State.BoundingBox.width() * 0.5f * 0.7f,
                State.BoundingBox.center().y - State.BoundingBox.height() * 0.5f * 0.25f));

        controller()->renderer()->push_line(
            line.P1,
            line.P2,
            style.Border.width(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()));

        controller()->renderer()->push_line(
            line.P1,
            gs_vec2f(
                State.BoundingBox.center().x + State.BoundingBox.width() * 0.5f * 0.7f,
                State.BoundingBox.center().y - State.BoundingBox.height() * 0.5f * 0.9f),
            style.Border.width(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            line);
    }
}

void UICheckBox::gizmos(){}

void UICheckBox::events()
{
    if(!get_visible_box().contains(controller()->renderer()->get_cursor_postion()))
        return;
        
    if(Checked != nullptr && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        *Checked = !(*Checked);
    UINode::events();
}

bool UICheckBox::create(std::string_view _ID, bool* _Checked)
{
    render_setup_button_style();

    if(controller()->begin_node<UICheckBox>(_ID))
    {
        UICheckBox* widget = controller()->rendering_stack_top<UICheckBox>();
        widget->Checked  = _Checked;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UICheckBox>();
        return widget->Checked != nullptr && *widget->Checked;
    }

    return false;
}

// UIRadioButton
UIRadioButton::UIRadioButton(const std::string_view _ID) : UICheckBox(_ID){}
UIRadioButton::~UIRadioButton(){}

void UIRadioButton::render()
{
    auto style = render_request_node_style(this);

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

    // radio ellipse
    if(Checked != nullptr && *Checked)
    {
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());
    }
}

bool UIRadioButton::create(std::string_view _ID, bool* _Checked)
{
    render_setup_button_style();

    if(controller()->begin_node<UIRadioButton>(_ID))
    {
        UIRadioButton* widget = controller()->rendering_stack_top<UIRadioButton>();
        widget->Checked  = _Checked;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UIRadioButton>();
        return widget->Checked != nullptr && *widget->Checked;
    }

    return false;
}

// UISliderButton
UISliderButton::UISliderButton(const std::string_view _ID) : UICheckBox(_ID){}
UISliderButton::~UISliderButton(){}

void UISliderButton::layout()
{
    MinimumSize       = gs_vec2f(
        compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()) * 2.f,
        compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
    
    MaximumSize       = MinimumSize;
    State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
}

void UISliderButton::render()
{
    auto style = render_request_node_style(this);

    // border
    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min,
        State.BoundingBox.Max,
        style.Border.color(),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius());

    if(Checked != nullptr && *Checked)
    {
        // fill
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + HoveredStyle.Border.width(),
            State.BoundingBox.Max - HoveredStyle.Border.width(),
            HoveredStyle.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            HoveredStyle.Border.radius(),
            HoveredStyle.Background.texture());

        // radio ellipse
        controller()->renderer()->push_rectangle_filled(
            gs_vec2f(State.BoundingBox.center().x, State.BoundingBox.Min.y) + gs_vec2f(0.f, style.Border.width()),
            State.BoundingBox.Max - style.Border.width(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());
    }
    else
    {
        // fill
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + NormalStyle.Border.width(),
            State.BoundingBox.Max - NormalStyle.Border.width(),
            NormalStyle.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            NormalStyle.Border.radius(),
            NormalStyle.Background.texture());

        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            gs_vec2f(State.BoundingBox.center().x, State.BoundingBox.Max.y) - gs_vec2f(0.f, style.Border.width()),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());
    }
}

bool UISliderButton::create(std::string_view _ID, bool* _Checked)
{
    render_setup_button_style();

    if(controller()->begin_node<UISliderButton>(_ID))
    {
        UISliderButton* widget = controller()->rendering_stack_top<UISliderButton>();
        widget->Checked  = _Checked;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UISliderButton>();
        return widget->Checked != nullptr && *widget->Checked;
    }

    return false;
}

// UIProgressBarDefault
template<typename Type>
class UIProgressBarDefault : public UINode
{
public:
    UIProgressBarDefault(const std::string_view _ID) : UINode(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 64.f));
    }

    virtual ~UIProgressBarDefault(){}

    virtual void layout () override{}

    virtual void render () override
    {
        UIStyle    style       = render_request_node_style(this);
        float      input       = gs_clamp<float>((float)Value, (float)Minimum, (float)Maximum) - (float)Minimum;
        float      range       = (float)(Maximum - Minimum);
        float      progress    = gs_clamp(input / range, 0.f, 1.f);
        gs_2d_boxf boundingBox = State.BoundingBox;

        // border
        controller()->renderer()->push_rectangle_filled(
            boundingBox.Min,
            boundingBox.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        gs_vec2f offset = gs_vec2f(
            gs_min(boundingBox.width() * 0.1f, style.Border.radius()),
            gs_min(boundingBox.height() * 0.1f, style.Border.radius()));

        controller()->renderer()->push_rectangle_filled(
            boundingBox.Min + offset,
            boundingBox.Min + offset + gs_vec2f((boundingBox.width() - offset.x * 2.f) * progress, boundingBox.height() - offset.y * 2.f),
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // text
        std::string text = Frenchie::Core::String::format("%.2f %%", (progress * 100.f));

        auto textBox = controller()->renderer()->calculate_bounding_box(
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.font());

        controller()->renderer()->push_text_wrapped(
            gs_clamp(boundingBox.center() - textBox.size() * 0.5f, boundingBox.Min, boundingBox.Max),
            text.begin(),
            text.end(),
            State.BoundingBox,
            style.Font.size(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos () override{}
    virtual void events () override{}

    static  void create(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
    {
        render_setup_button_style();

        if(controller()->begin_node<UIProgressBarDefault<Type>>(_ID))
        {
            UIProgressBarDefault<Type>* widget = controller()->rendering_stack_top<UIProgressBarDefault<Type>>();
            widget->Value    = _Input;
            widget->Minimum  = _Min;
            widget->Maximum  = _Max;
            widget->Settings = UINodeSettings_None;
            controller()->end_node<UIProgressBarDefault<Type>>();
        }
    }

    Type  Value  {(Type)0};
    Type  Minimum{(Type)0};
    Type  Maximum{(Type)1};

private:
    float Progress{0.f};
};

// UIProgressBarCircular
template<typename Type>
class UIProgressBarCircular : public UINode
{
public:
    UIProgressBarCircular(const std::string_view _ID) : UINode(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 256.f));
    }

    virtual ~UIProgressBarCircular(){}

    virtual void layout () override{}

    virtual void render () override
    {
        UIStyle    style       = render_request_node_style(this);
        float      input       = gs_clamp<float>((float)Value, (float)Minimum, (float)Maximum) - (float)Minimum;
        float      range       = (float)(Maximum - Minimum);
        float      progress    = gs_clamp(input / range, 0.f, 1.f);
        gs_2d_boxf boundingBox = State.BoundingBox;

        // border
        controller()->renderer()->push_arc_filled(
            boundingBox.center(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f,
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f,
            0.f,
            360.f,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()));

        // fill
        controller()->renderer()->push_arc_filled(
            boundingBox.center(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f - style.Border.width(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f - style.Border.width(),
            0.f,
            360.f * progress,
            style.Background.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()));

        // text
        std::string text = Frenchie::Core::String::format("%.2f %%", (progress * 100.f));

        controller()->renderer()->push_text_wrapped(
            gs_clamp(
                boundingBox.center() - controller()->renderer()->calculate_bounding_box(
                    text.begin(),
                    text.end(),
                    style.Font.size(),
                    style.Font.font()).size() * 0.5f,
                boundingBox.Min,
                boundingBox.Max),
            text.begin(),
            text.end(),
            State.BoundingBox,
            style.Font.size(),
            style.Font.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos () override{}

    static void create(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
    {
        render_setup_button_style();

        if(controller()->begin_node<UIProgressBarCircular<Type>>(_ID))
        {
            UIProgressBarCircular<Type>* widget = controller()->rendering_stack_top<UIProgressBarCircular<Type>>();
            widget->Value     = _Input;
            widget->Minimum   = _Min;
            widget->Maximum   = _Max;
            widget->Settings = UINodeSettings_None;
            controller()->end_node<UIProgressBarCircular<Type>>();
        }
    }

    Type  Value  {(Type)0};
    Type  Minimum{(Type)0};
    Type  Maximum{(Type)1};

private:
    float Progress{0.f};
};

// UIInputScalarSlider
template<typename Type>
class UIInputScalarSlider : public UINode
{
public:
    UIInputScalarSlider(const std::string_view _ID) : UINode(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 256.f));
    }

    virtual ~UIInputScalarSlider(){}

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
        UIStyle style = render_request_node_style(this);

        // border
        controller()->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            controller()->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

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
                *Value = (Type)((float)Minimum + (float)(Maximum - Minimum) * SliderPosition);

            return;
        }

        UINode::events();
    }

    static void create(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
    {
        render_setup_button_style();

        if(controller()->begin_node<UIInputScalarSlider<Type>>(_ID))
        {
            UIInputScalarSlider<Type>* widget = controller()->rendering_stack_top<UIInputScalarSlider<Type>>();
            widget->Value    = _Input;
            widget->Minimum  = _Min;
            widget->Maximum  = _Max;
            widget->Delta    = _Delta;
            widget->Settings = UINodeSettings_None;
            controller()->end_node<UIInputScalarSlider<Type>>();
        }
    }

    Type* Value  {nullptr};
    Type  Minimum{(Type)0};
    Type  Maximum{(Type)1};
    int   Delta  {1};

private:
    gs_2d_boxf SliderBox;
    bool       SliderMoved            {false};
    float      SliderPosition         {0.f};
    float      SliderPreviousPosition {0.f};
};

// UIInputString
template<bool Multiline = true>
class UIInputString : public UIScrollArea
{
public:

    UIInputString(const std::string_view _ID) : UIScrollArea(_ID){}
    virtual ~UIInputString(){}

    virtual void measure () override
    {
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

        TextPosition = paddingBox.Min + gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position());

        ContentBox   = gs_2d_boxf(
            TextPosition,
            TextPosition + controller()->renderer()->calculate_bounding_box(
                (*TextRef).begin(),
                (*TextRef).end(),
                style.Font.size(),
                style.Font.font(),
                SymbolChanger).size());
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
        if(catch_textual_events())
            adjust_scroll_bar();

        if((Config & UIInputStringSettings_ReturnTrueOnEnter))
        {
            if(!Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(
                Frenchie::Application::ApplicationPlatformBackendKey::ApplicationPlatformBackendKey_Enter))
            {
                Edited   = false;
            }
            else
            {
                Selected = false;
            }
        }
        else if(!(Config & UIInputStringSettings_ReturnTrueOnEdit))
        {
            Edited = false;
        }

        if(Multiline)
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

                if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
                    Cursor.set_right(CursorRenderingData.HoveredSymbolUtf8CursorPosition.value(), *TextRef);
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
        gs_2d_boxf marginBox  = compute_margin_box(State.BoundingBox, Margin);
        gs_2d_boxf paddingBox = compute_margin_box(marginBox, Padding);

        if(  Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_hold() &&
            !Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            if( CursorRenderingData.CursorPosition.x > paddingBox.Max.x ||
                CursorRenderingData.CursorPosition.x < paddingBox.Min.x)
            {
                HorizontalScroll.set_slider_offset(
                    HorizontalScrollBarSliderPreviousOffset +
                    Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().x);
            }

            if( CursorRenderingData.CursorPosition.y > paddingBox.Max.y ||
                CursorRenderingData.CursorPosition.y < paddingBox.Min.y)
            {
                VerticalScroll.set_slider_offset(
                    VerticalScrollBarSliderPreviousOffset +
                    Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta().y);
            }

            return;
        }

        if(!paddingBox.contains(CursorRenderingData.CursorPosition))
        {
            // adjust horizontal scrollbar
            if(CursorRenderingData.CursorPosition.x > paddingBox.Max.x)
                HorizontalScroll.set_slider_offset(CursorRenderingData.CursorPosition.x - paddingBox.Max.x + get_maximum_font_size());
            if(CursorRenderingData.CursorPosition.x < paddingBox.Min.x)
                HorizontalScroll.set_slider_offset(CursorRenderingData.CursorPosition.x - paddingBox.Min.x + get_maximum_font_size());

            // adjust vertical scrollbar position
            if(CursorRenderingData.CursorPosition.y > paddingBox.Max.y)
                VerticalScroll.set_slider_offset(CursorRenderingData.CursorPosition.y - paddingBox.Max.y + get_maximum_font_size());
            if(CursorRenderingData.CursorPosition.y < paddingBox.Min.y)
                VerticalScroll.set_slider_offset(CursorRenderingData.CursorPosition.y - paddingBox.Min.y + get_maximum_font_size());
        }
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
    int                                         Config                      {UIInputStringSettings_Defaults};
    bool                                       (*Filter)(const unsigned int){nullptr};
    std::function<unsigned char(unsigned char)> SymbolChanger               {[this](unsigned char _Symbol){return (Config & UIInputStringSettings_Password) ? '*' : _Symbol;}};

    static bool create(std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
    {
        render_setup_inputs_style();

        if(controller()->begin_node<UIInputString<Multiline>>(_ID))
        {
            UIInputString<Multiline>* widget = controller()->rendering_stack_top<UIInputString<Multiline>>();
            widget->TextRef  = _Input;
            widget->Config   = _Settings;
            widget->Filter   = _Filter;
            widget->Settings = UINodeSettings_Selectable;
            controller()->end_node<UIInputString<Multiline>>();
            return widget->Edited;
        }

        return false;
    }
};
void label(
    const std::string_view _ID,
    const std::string&     _Text           = "Default text",
    const int              _MaximumSymbols = gs_huge<int>());

// UIInputScalar
template<typename Type>
class UIInputScalar : public UIInputString<false>
{
public:
    UIInputScalar(const std::string_view _ID) : UIInputString<false>(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 256.f));
        TextRef           = &Text;        
    }

    virtual ~UIInputScalar(){}

    virtual void measure() override
    {
        if(!Selected && Value != nullptr)
            Text = Frenchie::Core::String::format(Format, *Value);

        UIInputString<false>::measure();
    }

    virtual void events() override
    {
        if(Value == nullptr)
            return;

        UIInputString<false>::events();

        if(!Selected)
        {
            Text = Frenchie::Core::String::format(Format, *Value);

            if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                Pressed  = true;
                Previous = *Value;
            }

            gs_vec2f delta = Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta();

            if(Pressed)
                *Value = gs_clamp<Type>(Previous + delta.x / State.BoundingBox.width() * (Maximum - Minimum), Minimum, Maximum);

            if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
            {
                Pressed = false;
                *Value  = gs_clamp(Frenchie::Core::String::from_string<Type>(Text), Minimum, Maximum);
            }
        }
        else
        {
            *Value = gs_clamp(Frenchie::Core::String::from_string<Type>(Text), Minimum, Maximum);
        }
    }

    static void create(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::string& _Format)
    {
        render_setup_inputs_style();

        if(controller()->begin_node<UIInputScalar<Type>>(_ID))
        {
            UIInputScalar<Type>* widget = controller()->rendering_stack_top<UIInputScalar<Type>>();
            widget->Value     = _Input;
            widget->Minimum   = _Min;
            widget->Maximum   = _Max;
            widget->Delta     = _Delta;
            widget->Format    = _Format;
            widget->Settings  = UINodeSettings_Selectable;
            widget->Config   |= UIInputStringSettings_ReturnTrueOnEnter | UIInputStringSettings_StopEditOnEscape;
            controller()->end_node<UIInputScalar<Type>>();
        }
    }

private:
    Type*       Value   {nullptr};
    Type        Minimum {(Type)0};
    Type        Maximum {(Type)1};
    Type        Previous{(Type)0};
    int         Delta   {1};
    std::string Text;
    std::string Format;
    bool        Pressed{false};
};

//
void Frenchie::Application::GUI::label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount)
{
    UILabel::create(_ID, controller()->absorb_text(_Text), _MaximumSymbolsCount);
}

bool Frenchie::Application::GUI::push_button(const std::string_view _ID, const std::string& _Label)
{
    return UIPushButton::create(_ID, controller()->absorb_text(_Label));
}

bool Frenchie::Application::GUI::menu_button(const std::string_view _ID, const std::string& _Label)
{
    return UIPopupButton::create(_ID, controller()->absorb_text(_Label));
}

bool Frenchie::Application::GUI::check_box(const std::string_view _ID, bool* _Checked)
{
    return UICheckBox::create(_ID, _Checked);
}

bool Frenchie::Application::GUI::radio_button(const std::string_view _ID, bool* _Checked)
{
    return UIRadioButton::create(_ID, _Checked);
}

bool Frenchie::Application::GUI::slider_button(const std::string_view _ID, bool* _Checked)
{
    return UISliderButton::create(_ID, _Checked);
}


#define Type float
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type double
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type long double
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type int
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type short
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned short
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned int
template<> void Frenchie::Application::GUI::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type float
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type double
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type long double
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type int
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type short
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned short
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned int
template<> void Frenchie::Application::GUI::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(_ID, _Input, _Min, _Max);
}
#undef Type

#define Type float
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type double
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type long double
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type int
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type short
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type unsigned short
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type unsigned int
template<> void Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta);
}
#undef Type


bool Frenchie::Application::GUI::input_string_mutiline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<true>::create(_ID, _Input, _Settings, _Filter);
}

bool Frenchie::Application::GUI::input_string_singleline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<false>::create(_ID, _Input, _Settings, _Filter);
}

#define Type float
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%f");
}
#undef Type

#define Type double
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%.4f");
}
#undef Type

#define Type long double
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%.4f");
}
#undef Type

#define Type int
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type

#define Type short
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type

#define Type unsigned short
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%u");
}
#undef Type

#define Type unsigned int
template<> void Frenchie::Application::GUI::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(_ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type
