#include <FrenchieImmediateUserInterfaceLayouts.hpp>
#include <FrenchieImmediateUserInterfaceWidgets.hpp>
#include <FrenchieImmediateUserInterfaceHelpers.hpp>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

// UILabel
class UILabel : public UINode
{
public:
    UILabel(const std::string_view _ID);
    virtual ~UILabel();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    static  void create(std::string_view _ID, std::pair<int, int> _Text, const int _MaximumSymbolsCount);
    std::pair<int, int> Text               {std::pair<int, int>()};
    int                 MaximumSymbolsCount{gs_huge<int>()};
};

class UIImage : public UINode
{
public:
    UIImage(const std::string_view _ID);
    virtual ~UIImage();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    static  void create(const std::string_view _ID, const gs_color _Color, const ApplicationRenderingBackendTexture& _Texture);
    
    gs_color                           Color;
    ApplicationRenderingBackendTexture Texture;
};

// UIPushButton
class UIPushButton : public UINode
{
public:
    UIPushButton(const std::string_view _ID);
    virtual ~UIPushButton();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    static  bool create(std::string_view _ID, std::pair<int, int> _Label);
    std::pair<int, int> Label;
};

// UICheckButton
class UICheckBox : public UINode
{
public:
    UICheckBox(const std::string_view _ID);
    virtual ~UICheckBox();
    virtual void layout() override;
    virtual void render() override;
    virtual void gizmos() override;
    virtual void events() override;
    static  bool create(std::string_view _ID, bool* _Checked);
    bool* Checked{nullptr};
};

// UIRadioButton
class UIRadioButton : public UICheckBox
{
public:
    UIRadioButton(const std::string_view _ID);
    virtual ~UIRadioButton();
    virtual void render() override;
    static  bool create(std::string_view _ID, bool* _Checked);
};

// UISliderButton
class UISliderButton : public UICheckBox
{
public:
    UISliderButton(const std::string_view _ID);
    virtual ~UISliderButton();
    virtual void layout() override;
    virtual void render() override;
    static  bool create(std::string_view _ID, bool* _Checked);
};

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

// UIImage
UIImage::UIImage(const std::string_view _ID) : UINode(_ID){}
UIImage::~UIImage(){}

void UIImage::layout()
{
    UINode::layout();
}

void UIImage::render()
{
    auto style = render_request_node_style(this);

    gs_vec4f borderColor = gs_vec4f(
        (float)gs_color_rgba_get_r(Color) / 255.f,
        (float)gs_color_rgba_get_g(Color) / 255.f,
        (float)gs_color_rgba_get_b(Color) / 255.f,
        (float)gs_color_rgba_get_a(Color) / 255.f) *
        
        gs_vec4f(
        (float)gs_color_rgba_get_r(style.Border.color()) / 255.f,
        (float)gs_color_rgba_get_g(style.Border.color()) / 255.f,
        (float)gs_color_rgba_get_b(style.Border.color()) / 255.f,
        (float)gs_color_rgba_get_a(style.Border.color()) / 255.f);

    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min,
        State.BoundingBox.Max,
        gs_color_rgba(
        (gs_color)(borderColor.x * 255.f),
        (gs_color)(borderColor.y * 255.f),
        (gs_color)(borderColor.z * 255.f),
        (gs_color)(borderColor.w * 255.f)),
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius());

    controller()->renderer()->push_rectangle_filled(
        State.BoundingBox.Min + style.Border.width(),
        State.BoundingBox.Max - style.Border.width(),
        Color,
        controller()->renderer()->calculate_transform_matrix((float)depth()),
        style.Border.radius(),
        Texture);
}
void UIImage::gizmos(){}
void UIImage::events(){}

void UIImage::create(const std::string_view _ID, const gs_color _Color, const ApplicationRenderingBackendTexture& _Texture)
{
    render_setup_button_style();

    if(controller()->begin_node<UIImage>(_ID, UINodeSettings_None))
    {
        UIImage* widget = controller()->rendering_stack_top<UIImage>();
        widget->Color   = _Color;
        widget->Texture = _Texture;
        controller()->end_node<UIImage>();
    }
}

// UIPushButton
UIPushButton::UIPushButton(const std::string_view _ID) : UINode(_ID)
{
    State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(128.f, 64.f));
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

void UIPushButton::events(){}

bool UIPushButton::create(std::string_view _ID, std::pair<int, int> _Label)
{
    render_setup_button_style();

    if(controller()->begin_node<UIPushButton>(_ID))
    {
        UIPushButton* widget = controller()->rendering_stack_top<UIPushButton>();
        widget->Label    = _Label;
        widget->Settings = UINodeSettings_None;
        controller()->end_node<UIPushButton>();
        return is_current_node_mouse_hovered(widget) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked();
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
        if(Gradient.has_value())
        {
            gs_color colors[4] = {Gradient.value().first, Gradient.value().second, Gradient.value().second, Gradient.value().first};
            gs_vec2f points[4] = {State.BoundingBox.top_left(), State.BoundingBox.top_right(), State.BoundingBox.bottom_right(), State.BoundingBox.bottom_left()};
            
            controller()->renderer()->push_poly_filled(
                points,
                colors,
                4,
                controller()->renderer()->calculate_transform_matrix((float)depth()));
        }
        else
        {
            controller()->renderer()->push_rectangle_filled(
                State.BoundingBox.Min,
                State.BoundingBox.Max,
                style.Border.color(),
                controller()->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius());
        }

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

    static bool create(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, std::optional<std::pair<gs_color, gs_color>> _Gradient)
    {
        render_setup_button_style();

        if(controller()->begin_node<UIInputScalarSlider<Type>>(_ID))
        {
            UIInputScalarSlider<Type>* widget = controller()->rendering_stack_top<UIInputScalarSlider<Type>>();
            widget->Value    = _Input;
            widget->Minimum  = _Min;
            widget->Maximum  = _Max;
            widget->Delta    = _Delta;
            widget->Gradient = _Gradient;
            widget->Settings = UINodeSettings_None;
            const bool moved = widget->SliderMoved;
            if(!Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
                widget->SliderMoved = false;
            controller()->end_node<UIInputScalarSlider<Type>>();
            return moved;
        }

        return false;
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

    std::optional<
        std::pair<gs_color, gs_color>> Gradient;
};

//
void Frenchie::Application::GUI::label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount)
{
    UILabel::create(_ID, controller()->absorb_text(_Text), _MaximumSymbolsCount);
}

void Frenchie::Application::GUI::image(const std::string_view _ID, const gs_color _Color, const ApplicationRenderingBackendTexture& _Texture)
{
    UIImage::create(_ID, _Color, _Texture);
}

bool Frenchie::Application::GUI::push_button(const std::string_view _ID, const std::string& _Label)
{
    return UIPushButton::create(_ID, controller()->absorb_text(_Label));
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
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type double
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type long double
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type int
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type short
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type unsigned short
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type

#define Type unsigned int
template<> bool Frenchie::Application::GUI::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::optional<std::pair<gs_color, gs_color>>& _Gradient)
{
    return UIInputScalarSlider<Type>::create(_ID, _Input, _Min, _Max, _Delta, _Gradient);
}
#undef Type