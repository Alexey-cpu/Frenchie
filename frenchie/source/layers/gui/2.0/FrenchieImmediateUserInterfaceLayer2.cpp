#include <FrenchieImmediateUserInterfaceLayer2.hpp>

// STL
#include <optional>
#include <functional>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

float Frenchie::Application::GUI::gizmo_radius()
{
    return 32.f;
}

gs_color Frenchie::Application::GUI::gizmo_color()
{
    return gs_color_rgba(128, 128, 255, 64);
}

gs_vec4f Frenchie::Application::GUI::compute_default_margin(float _BorderWidth, float _BorderRadius)
{
    return _BorderWidth * 2.f + _BorderRadius * 0.5f;
}

gs_vec4f Frenchie::Application::GUI::compute_default_padding(float _BorderWidth)
{
    return _BorderWidth * 2.f;
}

float Frenchie::Application::GUI::compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize)
{
    return _FontSize + _BorderRadius * 2.f + _BorderWidth * 0.5f;
}

gs_vec2f Frenchie::Application::GUI::compute_aligned_position(const gs_2d_boxf& _MarginBox, const gs_2d_boxf& _PaddingBox, const int _Settings)
{
    float x = _MarginBox.Min.x;
    float y = _MarginBox.Min.y;

    if(_Settings & UINodeSettings_HorizontalAlignment_Left)
        x = _MarginBox.Min.x;
    else if(_Settings & UINodeSettings_HorizontalAlignment_Center)
        x = _MarginBox.center().x - _PaddingBox.size().x * 0.5f;
    else if(_Settings & UINodeSettings_HorizontalAlignment_Right)
        x = _MarginBox.Max.x - _PaddingBox.size().x;
    
    if(_Settings & UINodeSettings_VerticalAlignment_Top)
        y = _MarginBox.Min.y;
    else if(_Settings & UINodeSettings_VerticalAlignment_Center)
        y = _MarginBox.center().y - _PaddingBox.size().y * 0.5f;
    else if(_Settings & UINodeSettings_VerticalAlignment_Bottom)
        y = _MarginBox.Max.y - _PaddingBox.size().y;

    return gs_vec2f(x, y);
};

gs_2d_boxf Frenchie::Application::GUI::compute_margin_box(const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Margin)
{
    // extract margin
    float topMargin     = _Margin.x;
    float leftMargin    = _Margin.y;
    float rightMargin   = _Margin.z;
    float bottomMargin  = _Margin.w;

    return gs_2d_boxf(_BoundingBox.Min + gs_vec2f(leftMargin, topMargin), _BoundingBox.Max - gs_vec2f(rightMargin, bottomMargin));
}

void Frenchie::Application::GUI::render_setup_button_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().Buttons.NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().Buttons.HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().Buttons.PressedStyle);
}

void Frenchie::Application::GUI::render_setup_layout_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().Layouts.NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().Layouts.HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().Layouts.PressedStyle);
}

void Frenchie::Application::GUI::render_setup_progress_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().ProgressBars.NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().ProgressBars.HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().ProgressBars.PressedStyle);
}

void Frenchie::Application::GUI::render_setup_labels_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().Labels.NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().Labels.HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().Labels.PressedStyle);
}

void Frenchie::Application::GUI::render_setup_inputs_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().Inputs.NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().Inputs.HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().Inputs.PressedStyle);
}

void Frenchie::Application::GUI::layout_nodes_as_panel(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Target == nullptr)
        return;

    // layout children
    gs_2d_boxf marginBox  = compute_margin_box(_BoundingBox, _Margin);
    gs_2d_boxf paddingBox = compute_margin_box(marginBox, _Padding);
    gs_vec2f   position   = paddingBox.Min;
    gs_2d_boxf contentBox = gs_2d_boxf(position, position);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;
            
            _Node->State.BoundingBox = gs_2d_boxf(
                position,
                position + gs_clamp(paddingBox.size(), _Node->MinimumSize, _Node->MaximumSize));

            contentBox = gs_2d_boxf(
                contentBox.Min,
                contentBox.Max,
                _Node->State.BoundingBox.Min,
                _Node->State.BoundingBox.Max);
        }
    );

    // align children within padding box
    position = compute_aligned_position(paddingBox, contentBox, _Settings);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;
            
            _Node->State.BoundingBox = gs_2d_boxf(
                position,
                position + gs_clamp(paddingBox.size(), _Node->MinimumSize, _Node->MaximumSize));
        }
    );
}

void Frenchie::Application::GUI::layout_nodes_as_scroll_area(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec2f& _Offset, const gs_vec4f& _Padding, const gs_vec4f& _Margin)
{
    if(_Target == nullptr)
        return;
    
    // extract padding
    float topPadding    = _Padding.x;
    float leftPadding   = _Padding.y;
    float rightPadding  = _Padding.z;
    float bottomPadding = _Padding.w;

    gs_2d_boxf marginBox  = compute_margin_box(_BoundingBox, _Margin);
    gs_2d_boxf paddingBox = compute_margin_box(marginBox, _Padding);
    gs_vec2f   origin     = paddingBox.Min + _Offset;
    gs_vec2f   position  = origin;
    float      maxHeight = 0.f;

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            maxHeight = gs_max(maxHeight, _Node->State.BoundingBox.height());

            _Node->State.BoundingBox = gs_2d_boxf(
                position,
                position + gs_clamp(_Node->State.BoundingBox.size(), _Node->MinimumSize, _Node->MaximumSize));

            if(_Node->Line > 0)
            {
                position = gs_vec2f(origin.x + _Node->Indent, position.y + maxHeight * _Node->Line + (topPadding - bottomPadding));
                maxHeight = 0.f;
            }
            else
            {
                position += gs_vec2f(_Node->State.BoundingBox.size().x + (leftPadding - rightPadding) + _Node->Indent, 0.f);
            }
        });
}

void Frenchie::Application::GUI::layout_nodes_as_vertical_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Target == nullptr)
        return;

    // extract padding
    float topPadding    = _Padding.x;
    float bottomPadding = _Padding.w;

    // compute total size
    gs_vec2f totalsize  = gs_vec2f(0.f, 0.f);
    int      childCount = 0;

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

            totalsize += _Node->State.BoundingBox.size();
            childCount++;
        });

    totalsize += gs_vec2f(0.f, (float)(childCount - 1) * (topPadding + bottomPadding) * 0.5f);

    // layout children
    gs_2d_boxf marginBox  = compute_margin_box(_BoundingBox, _Margin);
    gs_2d_boxf paddingBox = compute_margin_box(marginBox, _Padding);
    gs_vec2f   scale      = paddingBox.size() / gs_vec2f(gs_max(totalsize.x, 1.f), gs_max(totalsize.y, 1.f));
    gs_vec2f   position   = paddingBox.Min;
    gs_2d_boxf contentBox = gs_2d_boxf(position, position);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

        gs_vec2f size = gs_vec2f(
            gs_clamp(paddingBox.width(), _Node->MinimumSize.x, _Node->MaximumSize.x),
            gs_clamp((_Node->State.BoundingBox.size() * scale).y, _Node->MinimumSize.y, _Node->MaximumSize.y));

        _Node->State.BoundingBox = gs_2d_boxf(position, position + size);

        position += gs_vec2f(0.f, size.y + (topPadding + bottomPadding) * 0.5f);

        contentBox = gs_2d_boxf(
            contentBox.Min,
            contentBox.Max,
            _Node->State.BoundingBox.Min,
            _Node->State.BoundingBox.Max);
        });

    // align children within padding box
    position = compute_aligned_position(paddingBox, contentBox, _Settings);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

            _Node->State.BoundingBox = gs_2d_boxf(
                position,
                position + gs_clamp(_Node->State.BoundingBox.size(), _Node->MinimumSize, _Node->MaximumSize));

            position += gs_vec2f(0.f, _Node->State.BoundingBox.size().y + (topPadding + bottomPadding) * 0.5f);
        });
}

void Frenchie::Application::GUI::layout_nodes_as_horizontal_stack(const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Target == nullptr)
        return;

    // extract padding
    float leftPadding   = _Padding.y;
    float rightPadding  = _Padding.z;

    // compute total size
    gs_vec2f totalsize  = gs_vec2f(0.f, 0.f);
    int      childCount = 0;

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

            totalsize += _Node->State.BoundingBox.size();
            childCount++;
        });

    totalsize += gs_vec2f((float)(childCount - 1) * (leftPadding + rightPadding) * 0.5f, 0.f);

    // layout children
    gs_2d_boxf marginBox  = compute_margin_box(_BoundingBox, _Margin);
    gs_2d_boxf paddingBox = compute_margin_box(marginBox, _Padding);
    gs_vec2f   scale      = paddingBox.size() / gs_vec2f(gs_max(totalsize.x, 1.f), gs_max(totalsize.y, 1.f));
    gs_vec2f   position   = paddingBox.Min;
    gs_2d_boxf contentBox = gs_2d_boxf(position, position);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

            gs_vec2f size = gs_vec2f(
                gs_clamp((_Node->State.BoundingBox.size() * scale).x, _Node->MinimumSize.x, _Node->MaximumSize.x),
                gs_clamp(paddingBox.height(), _Node->MinimumSize.y, _Node->MaximumSize.y));

            _Node->State.BoundingBox = gs_2d_boxf(position, position + size);

            position += gs_vec2f(size.x + (leftPadding + rightPadding) * 0.5f, 0.f);

            contentBox = gs_2d_boxf(
                contentBox.Min,
                contentBox.Max,
                _Node->State.BoundingBox.Min,
                _Node->State.BoundingBox.Max);
        });

    // align children within padding box
    position = compute_aligned_position(paddingBox, contentBox, _Settings);

    controller()->foreach_node_of(
        _Target,
        [&](const UINode* _Node)
        {
            if(_Node == nullptr)
                return;

            _Node->State.BoundingBox = gs_2d_boxf(
                position,
                position + gs_clamp(_Node->State.BoundingBox.size(), _Node->MinimumSize, _Node->MaximumSize));

            position += gs_vec2f(_Node->State.BoundingBox.size().x + (leftPadding + rightPadding) * 0.5f, 0.f);
        });
}

UIEvent Frenchie::Application::GUI::node_events_catch_resize_event(UINode* _Target)
{
    // auxiliary lambdas
    auto wants_resize_top = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.top_left()  - gizmo_radius() * 0.5f,
            selfVisibleBox.top_right() + gizmo_radius() * 0.5f)
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTop);
    };

    auto wants_resize_left = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.top_left()    - gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_left() + gizmo_radius() * 0.5f)
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedLeft);
    };

    auto wants_resize_right = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.top_right()    - gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_right() + gizmo_radius() * 0.5f)
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedRight);
    };

    auto wants_resize_bottom = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.bottom_left()  - gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_right() + gizmo_radius() * 0.5f)
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottom);
    };

    auto wants_resize_top_left = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.top_left() - gizmo_radius(),
            selfVisibleBox.top_left() + gizmo_radius())
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTopLeft);
    };

    auto wants_resize_top_right = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.top_right() - gizmo_radius(),
            selfVisibleBox.top_right() + gizmo_radius())
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTopRight);
    };

    auto wants_resize_bottom_left = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.bottom_left() - gizmo_radius(),
            selfVisibleBox.bottom_left() + gizmo_radius())
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottomLeft);
    };

    auto wants_resize_bottom_right = [](UINode* _Target)->bool
    {
        if(_Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box();

        return gs_2d_boxf(
            selfVisibleBox.bottom_right() - gizmo_radius(),
            selfVisibleBox.bottom_right() + gizmo_radius())
            .contains(controller()->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottomRight);
    };

    if(_Target == nullptr || node_events_if_wants_move_event(_Target, _Target->Events))
        return UIEvent({nullptr, 0});

    // catch resize event
    UINode* resized = _Target;

    if(wants_resize_top_left(_Target))
    {
        for(auto parent = resized; parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top_left(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedTopLeft});
    }
    if(wants_resize_top_right(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top_right(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedTopRight});
    }
    if(wants_resize_bottom_left(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom_left(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedBottomLeft});
    }
    if(wants_resize_bottom_right(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom_right(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedBottomRight});
    }
    if(wants_resize_top(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedTop});
    }
    if(wants_resize_left(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_left(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedLeft});
    }
    if(wants_resize_right(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_right(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedRight});
    }
    if(wants_resize_bottom(_Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom(parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return UIEvent({nullptr, 0});

        return UIEvent({resized, UINodeEvents_ResizedBottom});
    }

    return UIEvent({nullptr, UINodeEvents_None});
}

void Frenchie::Application::GUI::node_events_process_resize_event(UINode* _Target, const int _Events)
{
    if(_Target == nullptr || !Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
        return;

    switch (_Events)
    {
    case UINodeEvents_ResizedTop:
        _Target->Events |= UINodeEvents_ResizedTop;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x,
                _Target->Cache.BoundingBox.Min.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x,
                _Target->Cache.BoundingBox.Max.y));
        break;
    case UINodeEvents_ResizedLeft:
        _Target->Events |= UINodeEvents_ResizedLeft;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Min.y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x,
                _Target->Cache.BoundingBox.Max.y));

        break;
    case UINodeEvents_ResizedRight:
        _Target->Events |= UINodeEvents_ResizedRight;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x,
                _Target->Cache.BoundingBox.Min.y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Max.y));
        break;
    case UINodeEvents_ResizedBottom:
        _Target->Events |= UINodeEvents_ResizedBottom;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x,
                _Target->Cache.BoundingBox.Min.y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x,
                _Target->Cache.BoundingBox.Max.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y));
        break;
    case UINodeEvents_ResizedTopLeft:
        _Target->Events |= UINodeEvents_ResizedTopLeft;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Min.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x,
                _Target->Cache.BoundingBox.Max.y));
        break;
    
    case UINodeEvents_ResizedTopRight:
        _Target->Events |= UINodeEvents_ResizedTopRight;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x,
                _Target->Cache.BoundingBox.Min.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Max.y));
        break;

    case UINodeEvents_ResizedBottomLeft:
        _Target->Events |= UINodeEvents_ResizedBottomLeft;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Min.y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x,
                _Target->Cache.BoundingBox.Max.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y));
        break;

    case UINodeEvents_ResizedBottomRight:
        _Target->Events |= UINodeEvents_ResizedBottomRight;

        _Target->State.BoundingBox = gs_2d_boxf(
            gs_vec2f(
                _Target->Cache.BoundingBox.Min.x,
                _Target->Cache.BoundingBox.Min.y),
            gs_vec2f(
                _Target->Cache.BoundingBox.Max.x + ApplicationPlatformBackend::get_window_cursor_dragdelta().x,
                _Target->Cache.BoundingBox.Max.y + ApplicationPlatformBackend::get_window_cursor_dragdelta().y));
        break;
    }

    _Target->State.BoundingBox = gs_2d_boxf(
        _Target->State.BoundingBox.Min,
        _Target->State.BoundingBox.Min + gs_clamp(_Target->State.BoundingBox.size(), _Target->MinimumSize, _Target->MaximumSize));
}

bool Frenchie::Application::GUI::node_events_if_wants_resize_event(UINode* _Target, const int _Events)
{
    return
             _Target != nullptr                                   &&
           ((_Events & UINodeEvents_ResizedTop)        ||
            (_Events & UINodeEvents_ResizedLeft)       ||
            (_Events & UINodeEvents_ResizedRight)      ||
            (_Events & UINodeEvents_ResizedBottom)     ||
            (_Events & UINodeEvents_ResizedTopLeft)    ||
            (_Events & UINodeEvents_ResizedTopRight)   ||
            (_Events & UINodeEvents_ResizedBottomLeft) ||
            (_Events & UINodeEvents_ResizedBottomRight));
}

auto Frenchie::Application::GUI::node_events_catch_move_event(UINode* _Target)
{
    struct UIEvent
    {
        UINode* Node  {nullptr};
        int     Events{UINodeEvents_None};   
    };

    if(_Target == nullptr || !(_Target->Settings & UINodeSettings_Movable) || node_events_if_wants_resize_event(_Target, _Target->Events))
        return UIEvent({nullptr, 0});

    UINode* moved = _Target;

    for(auto parent = moved->get_parent(); parent != nullptr; parent = parent->get_parent())
    {
        if(moved->Settings & UINodeSettings_Movable)
            moved = parent;
    }

    return UIEvent({moved, UINodeEvents_Moved});
}

void Frenchie::Application::GUI::node_events_process_move_event(UINode* _Target, const int _Events)
{
    if(
        _Target == nullptr                  ||
        !(_Events & UINodeEvents_Moved) ||
        !Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down())
    {
        return;
    }

    _Target->Events |= UINodeEvents_Moved;

    _Target->State.BoundingBox = gs_2d_boxf(
        _Target->Cache.BoundingBox.Min + ApplicationPlatformBackend::get_window_cursor_dragdelta(),
        _Target->Cache.BoundingBox.Max + ApplicationPlatformBackend::get_window_cursor_dragdelta());
}

bool Frenchie::Application::GUI::node_events_if_wants_move_event(UINode* _Target, const int _Events)
{
    return _Target != nullptr && (_Events & UINodeEvents_Moved);
}

// UINode
UINode::UINode(std::string_view _ID) : ID(_ID){}
UINode::~UINode(){}

void UINode::measure()
{
    std::optional<gs_2d_boxf> box;

    controller()->foreach_node_of(
        this,
        [this, &box](UINode* _Node)
        {
            if(!box.has_value())
            {
                box = _Node->State.BoundingBox;
            }
            else
            {
                box = gs_2d_boxf(
                    box.value().Min,
                    box.value().Max,
                    _Node->State.BoundingBox.Min,
                    _Node->State.BoundingBox.Max);
            }
        });

    ContentBox =
        !box.has_value() ?
            gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min) :
                box.value();
}

void UINode::layout ()
{
    layout_nodes_as_panel(
        this,
        State.BoundingBox,
        gs_clamp(gs_vec4f(0.f), compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>())),
        gs_clamp(gs_vec4f(0.f), compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>())),
        Settings);
}

void UINode::render ()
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

void UINode::gizmos ()
{
    if(auto resize = node_events_catch_resize_event(this); node_events_if_wants_resize_event(resize.Node, resize.Events) && resize.Node == this)
    {
        auto selfVisibleBox = get_visible_box();

        switch (resize.Events)
        {
        case UINodeEvents_ResizedTop:
            controller()->renderer()->push_rectangle_filled(
                selfVisibleBox.top_left() - gs_vec2f(0.f, gizmo_radius()) * 0.5f,
                selfVisibleBox.top_right() + gs_vec2f(0.f, gizmo_radius()) * 0.5f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                gizmo_radius());
            break;

        case UINodeEvents_ResizedLeft:
            controller()->renderer()->push_rectangle_filled(
                selfVisibleBox.top_left() - gs_vec2f(gizmo_radius(), 0.f) * 0.5f,
                selfVisibleBox.bottom_left() + gs_vec2f(gizmo_radius(), 0.f) * 0.5f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                gizmo_radius());
            break;

        case UINodeEvents_ResizedRight:
            controller()->renderer()->push_rectangle_filled(
                selfVisibleBox.top_right() - gs_vec2f(gizmo_radius(), 0.f) * 0.5f,
                selfVisibleBox.bottom_right() + gs_vec2f(gizmo_radius(), 0.f) * 0.5f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                gizmo_radius());
            break;

        case UINodeEvents_ResizedBottom:
            controller()->renderer()->push_rectangle_filled(
                selfVisibleBox.bottom_left() - gs_vec2f(0.f, gizmo_radius()) * 0.5f,
                selfVisibleBox.bottom_right() + gs_vec2f(0.f, gizmo_radius()) * 0.5f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                gizmo_radius());
            break;

        case UINodeEvents_ResizedTopLeft:
            controller()->renderer()->push_arc_filled(
                selfVisibleBox.top_left(),
                gizmo_radius(),
                gizmo_radius(),
                0.f,
                360.f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;
        
        case UINodeEvents_ResizedTopRight:
            controller()->renderer()->push_arc_filled(
                selfVisibleBox.top_right(),
                gizmo_radius(),
                gizmo_radius(),
                0.f,
                360.f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;

        case UINodeEvents_ResizedBottomLeft:
            controller()->renderer()->push_arc_filled(
                selfVisibleBox.bottom_left(),
                gizmo_radius(),
                gizmo_radius(),
                0.f,
                360.f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;

        case UINodeEvents_ResizedBottomRight:
            controller()->renderer()->push_arc_filled(
                selfVisibleBox.bottom_right(),
                gizmo_radius(),
                gizmo_radius(),
                0.f,
                360.f,
                gizmo_color(),
                controller()->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;
        }
    }
}

void UINode::events ()
{
    // catch resize event
    if(auto resize = node_events_catch_resize_event(this); node_events_if_wants_resize_event(resize.Node, resize.Events))
    {
        node_events_process_resize_event(resize.Node, resize.Events);
        return;
    }

    // catch move event
    if(auto resize = node_events_catch_move_event(this); node_events_if_wants_move_event(resize.Node, resize.Events))
    {
        node_events_process_move_event(resize.Node, resize.Events);
        return;
    }
}

bool UINode::intercept ()
{
    return false;
}

void UINode::restore()
{
    State.Depth      = 0;
    State.Thickness  = 0;
    State.GizmoDepth = 0;
    Parent           = nullptr;
    Indent           = 0;
    Line             = 1;
}

int UINode::depth() const
{
    return State.Depth + (++State.Thickness);
}

void UINode::enable()
{
    Enabled = true;
}

void UINode::disable()
{
    Enabled = false;
}

bool UINode::enabled() const
{
    if(!Enabled)
        return false;

    auto parent = Parent;

    while (parent)
    {
        if(!parent->Enabled)
            return false;
        parent = parent->get_parent();
    }
    
    return true;
}

float UINode::get_maximum_border_width() const
{
    return gs_max(NormalStyle.Border.width(), HoveredStyle.Border.width(), PressedStyle.Border.width());
}

float UINode::get_maximum_border_radius() const
{
    return gs_max(NormalStyle.Border.radius(), HoveredStyle.Border.radius(), PressedStyle.Border.radius());
}

float UINode::get_maximum_font_size() const
{
    return gs_max(NormalStyle.Font.size(), HoveredStyle.Font.size(), PressedStyle.Font.size());
}

gs_2d_boxf UINode::get_clipping_box() const
{
    auto calculate_clipping_box = [](const UINode* _Node)->gs_2d_boxf
    {
        if(_Node == nullptr)
            return controller()->renderer()->current_viewport();

        const UINode* next        = _Node;
        UINode*       parent      = _Node->get_parent();
        gs_2d_boxf    clippingBox = next->State.BoundingBox;

        while (parent)
        {
            next        = parent;
            parent      = parent->get_parent();
            clippingBox = clippingBox.clip_with(next->get_visible_box());
        }

        return clippingBox;
    };

    return calculate_clipping_box(this);
}

gs_2d_boxf UINode::get_visible_box() const
{
    return State.BoundingBox.clip_with(get_clipping_box());
}

UINode* UINode::get_parent() const
{
    return Parent;
}

UINode* UINode::get_scope() const
{
    return Scope;
}

int UINode::get_order() const
{
    return Order.has_value() ? Order.value() : UINodeRenderingOrder_Main;
}

std::string_view UINode::get_id() const
{
    return ID;
}

void UINode::set_parent(UINode* _Parent)
{
    Parent = _Parent;
}

void UINode::set_scope(UINode* _Parent)
{
    Scope = _Parent;
}

void UINode::set_order(const int _Order)
{
    if(!Order.has_value())
        Order = _Order;
}

// systems

// UIEventsSystem
class UIEventsSystem : public UISystem
{
public:
    UIEventsSystem(){}
    virtual ~UIEventsSystem(){}

    virtual void execute() override
    {
        // find hovered node
        controller()->foreach_node([&](UINode* _Node){_Node->Hover = UINodeHover_None;});
        UINode* hoveredNode = find_hovered_node();
        if(hoveredNode != nullptr)
            hoveredNode->Hover = UINodeHover_Hovered;

        // select hovered node on click
        if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            controller()->foreach_node([&](UINode* _Node){_Node->Selected = false;});

        if( Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked() ||
            Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked())
        {            
            if(hoveredNode != nullptr && (hoveredNode->Settings & UINodeSettings_Selectable))
            {
                hoveredNode->Selected =
                    (hoveredNode->Settings & UINodeSettings_SelectOnDoubleClick) ?
                        Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked() :
                            true;
            }
        }

        // reset events on idle
        if( !Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down() &&
            !Frenchie::Application::ApplicationPlatformBackend::is_key_down())
        {
            controller()->foreach_node([&](UINode* _Node)
            {
                if(!_Node->Selected)
                    _Node->Events = UINodeEvents_None;
            });
        }

        // check if anything already catches events
        if(([]()->bool
        {
            UINode* eventsCatcher = nullptr;

            controller()->foreach_node(
                [&](UINode* _Node)
                {
                    if(_Node->Events != UINodeEvents_None || _Node->Selected)
                        eventsCatcher = _Node;
                });

            if(eventsCatcher == nullptr)
                return false;

            eventsCatcher->events();

            return true;
        })())
        {
            return;
        }

        // catch events of a hovered node
        if(UINode* eventsCatcher = hoveredNode != nullptr ? hoveredNode : find_selected_node(); eventsCatcher != nullptr)
        {
            // reset all
            controller()->foreach_node([&](UINode* _Node)
            {
                _Node->Hover  = UINodeHover_None;
                _Node->Events = UINodeEvents_None;
            });

            // setup new hover
            eventsCatcher->Hover = UINodeHover_Hovered;
            eventsCatcher->events();

            // pass focus
            if((eventsCatcher->Events != UINodeEvents_None)
                || eventsCatcher->Selected
                || Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                controller()->foreach_node([&](UINode* _Node)
                {
                    _Node->set_order(UINodeRenderingOrder_::UINodeRenderingOrder_Main);
                });

                for(auto parent = eventsCatcher; parent != nullptr; parent = parent->get_parent())
                {
                    if(parent->get_parent() == nullptr)
                        parent->set_order(UINodeRenderingOrder_::UINodeRenderingOrder_Focus);
                }
            }
        }
    }

private:

    UINode* find_hovered_node()
    {
        UINode* node  = nullptr;
        float   depth = 0.f;

        controller()->foreach_node(
            [&](UINode* _Node)
            {
                if(gs_2d_boxf visibleBox = _Node->get_visible_box();
                    visibleBox.area() > 4.f &&
                    visibleBox.contains(controller()->renderer()->get_cursor_postion()) &&
                    (node == nullptr || _Node->State.Depth > depth))
                {
                    depth = _Node->State.Depth;
                    node  = _Node;
                }
            }
        );

        for(UINode* ancestor = node; ancestor != nullptr; ancestor = ancestor->get_parent())
        {
            if(ancestor->intercept())
                return ancestor;
        }
            
        return node;
    }

    UINode* find_selected_node()
    {
        UINode* selected = nullptr;

        controller()->foreach_node([&](UINode* _Node)
        {
            if(selected == nullptr && _Node->Selected)
                selected = _Node;
        });

        return selected;
    }
};

// UILayoutSystem
class UILayoutSystem : public UISystem
{
public:
    UILayoutSystem(){}
    virtual ~UILayoutSystem(){}

    virtual void execute() override
    {
        controller()->foreach_node_of(
            nullptr,
            [this](UINode* _Node){layout (_Node);});

        controller()->foreach_node_of(
            nullptr,
            [this](UINode* _Node){measure(_Node);});
    }

private:
    void measure(UINode* _Node)
    {
        if(_Node == nullptr) return;

        _Node->measure();
        controller()->foreach_node_of( _Node, [this](UINode* _Node){measure(_Node);});
    }

    void layout(UINode* _Node)
    {
        if(_Node == nullptr) return;

        _Node->layout();
        controller()->foreach_node_of(_Node, [this](UINode* _Node){layout(_Node);});
    }
};

// UIRenderingSystem
class UIRenderingSystem : public UISystem
{
public:
    UIRenderingSystem(){}
    virtual ~UIRenderingSystem(){}

    virtual void execute() override
    {
        std::stable_sort(
            controller()->begin_nodes_of(nullptr),
            controller()->end_nodes_of(nullptr),
            [](const UINode* _A, const UINode* _B){return _A->get_order() < _B->get_order();});

        int depth = 0;

        controller()->foreach_node_of(nullptr, [this, &depth](UINode* _Node){render(_Node, depth);});
    }

private:
    void render(UINode* _Node, int& _Depth)
    {
        // render self
        _Node->State.Depth = _Depth;
        _Node->render();
        _Depth += _Node->State.Thickness + 1;

        gs_2d_boxf clippingBox = _Node->get_clipping_box();

        controller()->renderer()->push_clip_box(
            gs_2d_boxf(
                clippingBox.Min + _Node->get_maximum_border_width(),
                clippingBox.Max - _Node->get_maximum_border_width()));

        controller()->foreach_node_of(_Node, [this, &_Depth](UINode* _Node){render(_Node, _Depth);});

        controller()->renderer()->pop_clip_box();
        _Node->State.GizmoDepth = _Depth + 1;
        _Node->gizmos();
        _Depth = _Node->State.GizmoDepth + 1;
    }
};

// UIMaintananceSystem
class UIMaintananceSystem : public UISystem
{
public:
    UIMaintananceSystem(){}
    virtual ~UIMaintananceSystem(){}

    virtual void execute() override
    {
        controller()->foreach_node([this](UINode* _Node)
        {
            if(_Node->Events == UINodeEvents_None)
                _Node->Cache = _Node->State;
            _Node->restore();
        });

        reset();
    }

    void reset()
    {
        m_NormalStyle.reset();
        m_HoveredStyle.reset();
        m_PressedStyle.reset();
        m_Order.reset();
        m_Line.reset();
        m_Indent.reset();
        m_Position.reset();
        m_Width.reset();
        m_Height.reset();
        m_MinimumWidth.reset();
        m_MinimumHeight.reset();
        m_MaximumWidth.reset();
        m_MaximumHeight.reset();
        m_ContentMargin.reset();
        m_ContentPadding.reset();
    }

    bool has_normal_style() const
    {
        return m_NormalStyle.has_value();
    }

    bool has_hovered_style() const
    {
        return m_HoveredStyle.has_value();
    }

    bool has_pressed_style() const
    {
        return m_PressedStyle.has_value();
    }

    void set_normal_style(const UIStyle& _Style)
    {
        m_NormalStyle = _Style;
    }

    void set_hovered_style(const UIStyle& _Style)
    {
        m_HoveredStyle = _Style;
    }

    void set_pressed_style(const UIStyle& _Style)
    {
        m_PressedStyle = _Style;
    }

    void set_indent(const int _Indent)
    {
        m_Indent = _Indent;
    }

    void set_order(const int _Order)
    {
        m_Order = _Order;
    }

    void set_line(const int _Line)
    {
        m_Line = _Line;
    }

    void set_position(const gs_vec2f& _Position)
    {
        m_Position = _Position;
    }

    void set_width(const float _Width)
    {
        m_Width = _Width;
    }

    void set_height(const float _Height)
    {
        m_Height = _Height;
    }

    void set_minimum_width(const float _Width)
    {
        m_MinimumWidth = _Width;
    }

    void set_minimum_height(const float _Height)
    {
        m_MinimumHeight = _Height;
    }

    void set_minimum_size(const gs_vec2f& _Size)
    {
        m_MinimumWidth  = _Size.x;
        m_MinimumHeight = _Size.y;
    }

    void set_maximum_width(const float _Width)
    {
        m_MaximumWidth = _Width;
    }

    void set_maximum_height(const float _Height)
    {
        m_MaximumHeight = _Height;
    }

    void set_maximum_size(const gs_vec2f& _Size)
    {
        m_MaximumWidth  = _Size.x;
        m_MaximumHeight = _Size.y;
    }

    void set_content_margin(const gs_vec4f& _Margin)
    {
        m_ContentMargin = _Margin;
    }

    void set_content_padding(const gs_vec4f& _Padding)
    {
        m_ContentPadding = _Padding;
    }

    void submit_to_rendering_node()
    {
        if(auto node = controller()->rendering_stack_top(); node != nullptr)
        {
            if(m_NormalStyle.has_value())
                controller()->rendering_stack_top()->NormalStyle = m_NormalStyle.value();
            m_NormalStyle.reset();

            if(m_HoveredStyle.has_value())
                controller()->rendering_stack_top()->HoveredStyle = m_HoveredStyle.value();
            m_HoveredStyle.reset();

            if(m_PressedStyle.has_value())
                controller()->rendering_stack_top()->PressedStyle = m_PressedStyle.value();
            m_PressedStyle.reset();

            if(m_Order.has_value())

            if(m_MinimumWidth.has_value())
                node->MinimumSize.x = m_MinimumWidth.value();
            m_MinimumWidth.reset();

            if(m_MinimumHeight.has_value())
                node->MinimumSize.y = m_MinimumHeight.value();
            m_MinimumHeight.reset();

            if(m_MaximumWidth.has_value())
                node->MaximumSize.x = m_MaximumWidth.value();
            m_MaximumWidth.reset();

            if(m_MaximumHeight.has_value())
                node->MaximumSize.y = m_MaximumHeight.value();
            m_MaximumHeight.reset();

            if(m_Position.has_value())
            {
                node->State.BoundingBox = gs_2d_boxf(
                    m_Position.value(),
                    m_Position.value() + gs_clamp(node->State.BoundingBox.size(), node->MinimumSize, node->MaximumSize));
            }
            m_Position.reset();

            if(m_Width.has_value())
            {
                node->State.BoundingBox = gs_2d_boxf(
                    node->State.BoundingBox.Min,
                    node->State.BoundingBox.Min + gs_clamp(
                        gs_vec2f(m_Width.value(), node->State.BoundingBox.size().y),
                        node->MinimumSize,
                        node->MaximumSize));
            }
            m_Width.reset();

            if(m_Height.has_value())
            {
                node->State.BoundingBox = gs_2d_boxf(
                    node->State.BoundingBox.Min,
                    node->State.BoundingBox.Min + gs_clamp(
                        gs_vec2f(node->State.BoundingBox.size().x, m_Height.value()),
                        node->MinimumSize,
                        node->MaximumSize));
            }
            m_Height.reset();

            if(m_ContentMargin.has_value())
                node->Margin = m_ContentMargin.value();
            m_ContentMargin.reset();

            if(m_ContentPadding.has_value())
                node->Padding = m_ContentPadding.value();
            m_ContentPadding.reset();

            if(m_Order.has_value())
                node->set_order(m_Order.value());
            m_Order.reset();
        }
    }

    void submit_to_rendered_node()
    {
        if(auto node = controller()->rendered_stack_top(); node != nullptr)
        {
            if(m_Line.has_value())
                controller()->rendered_stack_top()->Line = m_Line.value();
            m_Line.reset();

            if(m_Indent.has_value())
                controller()->rendered_stack_top()->Line = m_Indent.value();
            m_Indent.reset();
        }
    }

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
};

// UIController
UIController::UIController() : Frenchie::Application::Layer("Frenchie::Application::UserInterface::UIController"){}
UIController::~UIController(){}

bool UIController::awake()
{
    push_system<UILayoutSystem>();
    push_system<UIRenderingSystem>();
    push_system<UIEventsSystem>();
    push_system<UIMaintananceSystem>();
    return (m_Renderer = Frenchie::Application::App::push_layer<RenderingQueue2D>()) != nullptr;
}

bool UIController::allows_multiple_instances() const
{
    return false;
}

void UIController::frame_start()
{
    // clean-up
    m_Stack.clear();
    m_Queue.clear();
    m_Tree.clear();
    m_Text.clear();
}

void UIController::frame_input()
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
            system->execute();
    }
}

void UIController::setup_node(UINode* _Node, const int _Settings)
{
    // setup settings
    if(_Node != nullptr)
        _Node->Settings = _Settings;

    // setup submited paramters
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
    {
        found->submit_to_rendering_node();
        found->submit_to_rendered_node();
        found->reset();
    }
}

void UIController::reset_node()
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->reset();
}

std::pair<int, int> UIController::absorb_text(const std::string_view _Text)
{
    size_t start = m_Text.size();
    m_Text.append(_Text);
    return {(int)start, (int)(m_Text.size() - start)};
}

std::string_view UIController::request_text(const std::pair<int, int>& _Range)
{
    return std::string_view(&m_Text[_Range.first], _Range.second);
}

//------------------------------------------------------------------------------------------------------------------------------------
// Core
//------------------------------------------------------------------------------------------------------------------------------------
std::shared_ptr<Frenchie::Application::GUI::UIController> Frenchie::Application::GUI::controller()
{
    return Frenchie::Application::App::push_layer<Frenchie::Application::GUI::UIController>();
}

UIStyle Frenchie::Application::GUI::render_request_node_style(const UINode* _Target)
{
    if(_Target == nullptr)
        return UIStyle();

    if(_Target->Hover == UINodeHover_None && !_Target->Selected)
        return _Target->NormalStyle;

    if(_Target->get_visible_box().contains(controller()->renderer()->get_cursor_postion()) || _Target->Selected)
        return Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down() ? _Target->PressedStyle : _Target->HoveredStyle;

    return _Target->NormalStyle;
}

std::string Frenchie::Application::GUI::next_id(const std::string_view _ID)
{
    if(auto top = controller()->rendering_stack_top(); top != nullptr)
        return std::string(top->get_id()).append("/").append(std::string(_ID));
    return std::string(_ID);
}

void Frenchie::Application::GUI::next_normal_style(const UIStyle& _Style)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_normal_style(_Style);
}

void Frenchie::Application::GUI::next_hovered_style(const UIStyle& _Style)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_hovered_style(_Style);
}

void Frenchie::Application::GUI::next_pressed_style(const UIStyle& _Style)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_pressed_style(_Style);
}

void Frenchie::Application::GUI::next_rendering_order(const int _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_order(_Value);
}

void Frenchie::Application::GUI::next_indent(const int _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_indent(_Value);
}

void Frenchie::Application::GUI::next_line(const int _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_line(_Value);
}

void Frenchie::Application::GUI::same_line()
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_line(0);
}

void Frenchie::Application::GUI::next_width(const float& _Value)
{
    next_minimum_width(_Value);
    next_maximum_width(_Value);

    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_width(_Value);
}

void Frenchie::Application::GUI::next_height(const float& _Value)
{
    next_minimum_height(_Value);
    next_maximum_height(_Value);

    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_height(_Value);
}

void Frenchie::Application::GUI::next_size(const gs_vec2f& _Value)
{
    next_minimum_size(_Value);
    next_maximum_size(_Value);
    next_width(_Value.x);
    next_height(_Value.y);
}

void Frenchie::Application::GUI::next_position(const gs_vec2f& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_position(_Value);
}

void Frenchie::Application::GUI::next_minimum_width(const float& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_width(_Value);
}

void Frenchie::Application::GUI::next_minimum_height(const float& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_height(_Value);
}

void Frenchie::Application::GUI::next_minimum_size(const gs_vec2f& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_size(_Value);
}

void Frenchie::Application::GUI::next_maximum_width(const float& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_width(_Value);
}

void Frenchie::Application::GUI::next_maximum_height(const float& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_height(_Value);
}

void Frenchie::Application::GUI::next_maximum_size(const gs_vec2f& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_size(_Value);
}

void Frenchie::Application::GUI::next_content_margin(const gs_vec4f& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_content_margin(_Value);
}

void Frenchie::Application::GUI::next_content_padding(const gs_vec4f& _Value)
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_content_padding(_Value);
}

bool Frenchie::Application::GUI::is_next_node_normal_style_overriden()
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_normal_style();
    return false;
}

bool Frenchie::Application::GUI::is_next_node_hovered_style_overriden()
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_hovered_style();
    return false;
}

bool Frenchie::Application::GUI::is_next_node_pressed_style_overriden()
{
    if(auto found = controller()->find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_pressed_style();
    return false;
}

bool Frenchie::Application::GUI::is_current_node_selected(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return node != nullptr && node->Selected;
}

bool Frenchie::Application::GUI::is_current_node_mouse_hovered(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return node != nullptr && (node->Hover & UINodeHover_Hovered);
}

bool Frenchie::Application::GUI::does_current_node_has_modifier(const ApplicationPlatformBackendKeyModifier::Modifier& _Modifier, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::has_modifier(_Modifier);
}

bool Frenchie::Application::GUI::is_current_node_mouse_down(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down(_Button);
}

bool Frenchie::Application::GUI::is_current_node_mouse_pressed(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed(_Button);
}

bool Frenchie::Application::GUI::is_current_node_mouse_released(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_released(_Button);
}

bool Frenchie::Application::GUI::is_current_node_mouse_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked(_Button);
}

bool Frenchie::Application::GUI::is_current_node_mouse_double_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked(_Button);   
}

bool Frenchie::Application::GUI::is_current_node_key_pressed(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(_Key);
}

bool Frenchie::Application::GUI::is_current_node_key_clicked(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_clicked(_Key);
}

bool Frenchie::Application::GUI::is_current_node_key_down(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_down(_Key);
}

bool Frenchie::Application::GUI::is_current_node_mouse_down(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down();
}

bool Frenchie::Application::GUI::is_current_node_mouse_pressed(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed();
}

bool Frenchie::Application::GUI::is_current_node_mouse_released(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_released();
}

bool Frenchie::Application::GUI::is_current_node_mouse_clicked(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked();
}

bool Frenchie::Application::GUI::is_current_node_mouse_double_clicked(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked();
}

bool Frenchie::Application::GUI::is_current_node_key_pressed(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_pressed();
}

bool Frenchie::Application::GUI::is_current_node_key_clicked(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_clicked();
}

bool Frenchie::Application::GUI::is_current_node_key_down(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_down();
}

gs_2d_boxf Frenchie::Application::GUI::current_bounding_box(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return node != nullptr ? node->State.BoundingBox : gs_2d_boxf();
}

gs_vec2f Frenchie::Application::GUI::current_maximum_size(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return node != nullptr ? node->MaximumSize : gs_vec2f();
}

gs_vec2f Frenchie::Application::GUI::current_minimum_size(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : controller()->rendering_stack_top();
    return node != nullptr ? node->MinimumSize : gs_vec2f();
}