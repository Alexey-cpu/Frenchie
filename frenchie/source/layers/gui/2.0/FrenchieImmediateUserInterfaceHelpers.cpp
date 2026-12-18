#include <FrenchieImmediateUserInterfaceHelpers.hpp>
#include <FrenchieImmediateUserInterfaceSystems.hpp>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

float Frenchie::Application::GUI::gizmo_radius()
{
    return 16.f;
}

gs_color Frenchie::Application::GUI::gizmo_color()
{
    return controller()->skin().color(UISkinColors_Gizmos);
}

gs_vec4f Frenchie::Application::GUI::compute_default_margin(float _BorderWidth, float _BorderRadius)
{
    return _BorderWidth * 0.5f + _BorderRadius * 0.5f;
}

gs_vec4f Frenchie::Application::GUI::compute_default_padding(float _BorderWidth)
{
    return _BorderWidth * 0.5f;
}

float Frenchie::Application::GUI::compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize)
{
    return _FontSize + _BorderRadius * 0.5f + _BorderWidth * 0.5f;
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
        next_normal_style(controller()->skin().buttons().NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().buttons().HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().buttons().PressedStyle);
}

void Frenchie::Application::GUI::render_setup_layout_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().layouts().NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().layouts().HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().layouts().PressedStyle);
}

void Frenchie::Application::GUI::render_setup_progress_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().progress_bars().NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().progress_bars().HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().progress_bars().PressedStyle);
}

void Frenchie::Application::GUI::render_setup_labels_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().labels().NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().labels().HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().labels().PressedStyle);
}

void Frenchie::Application::GUI::render_setup_controlls_style()
{
    if(!is_next_node_normal_style_overriden())
        next_normal_style(controller()->skin().controlls().NormalStyle);

    if(!is_next_node_hovered_style_overriden())
        next_hovered_style(controller()->skin().controlls().HoveredStyle);

    if(!is_next_node_pressed_style_overriden())
        next_pressed_style(controller()->skin().controlls().PressedStyle);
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
                position = gs_vec2f(origin.x + _Node->Indent, position.y + maxHeight * _Node->Line + (topPadding + bottomPadding) * 0.5f);
                maxHeight = 0.f;
            }
            else
            {
                position += gs_vec2f(_Node->State.BoundingBox.size().x + (leftPadding + rightPadding) * 0.5f + _Node->Indent, 0.f);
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

UIEvent Frenchie::Application::GUI::node_events_catch_move_event(UINode* _Target)
{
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

std::shared_ptr<Frenchie::Application::GUI::UIController> Frenchie::Application::GUI::controller()
{
    return Frenchie::Application::App::push_layer<Frenchie::Application::GUI::UIController>();
}

UIConfiguration* Frenchie::Application::GUI::configuration()
{
    if(auto system = controller()->find_system<UIMaintananceSystem>(); system != nullptr)
        return &system->get_config();
    return nullptr;
}

UIStyle Frenchie::Application::GUI::render_request_node_style(const UINode* _Target)
{
    return _Target != nullptr ? render_request_node_style(_Target, _Target->State.BoundingBox) : UIStyle();
}

UIStyle Frenchie::Application::GUI::render_request_node_style(const UINode* _Target, const gs_2d_boxf _BoundingBox)
{
    if(_Target == nullptr)
        return UIStyle();

    if(_Target->Hover == UINodeHover_None && !_Target->Selected)
        return _Target->NormalStyle;

    if(_Target->get_visible_box().clip_with(_BoundingBox).contains(controller()->renderer()->get_cursor_postion()) || _Target->Selected)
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