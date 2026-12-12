#include <FrenchieImmediateUserInterfaceLayer2.hpp>

// STL
#include <optional>
#include <functional>

using namespace Frenchie::Application;
using namespace Frenchie::Application::UserInterface;

namespace Frenchie
{
    namespace Application
    {
        namespace UserInterface
        {
            class Helpers final
            {
            public:

                static float      gizmo_radius();
                static gs_color   gizmo_color();

                static gs_vec4f   compute_default_margin(float _BorderWidth, float _BorderRadius);
                static gs_vec4f   compute_default_padding(float _BorderWidth);
                static float      compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize);
                static gs_vec2f   compute_aligned_position(const gs_2d_boxf& _MarginBox, const gs_2d_boxf& _PaddingBox, const int _Settings);
                static gs_2d_boxf compute_margin_box(const gs_2d_boxf& _Box, const gs_vec4f& _Margin);

                static UIStyle    render_request_node_style(const UIController* _Controller, const UINode* _Target);
                static void       render_setup_button_style(UIController* _Controller);
                static void       render_setup_layout_style(UIController* _Controller);
                static void       render_setup_progress_style(UIController* _Controller);
                static void       render_setup_labels_style(UIController* _Controller);
                static void       render_setup_inputs_style(UIController* _Controller);

                static void       layout_nodes_as_panel(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
                static void       layout_nodes_as_scroll_area(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec2f& _Offset, const gs_vec4f& _Padding, const gs_vec4f& _Margin);
                static void       layout_nodes_as_vertical_stack(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);
                static void       layout_nodes_as_horizontal_stack(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings);

                static auto       node_events_catch_resize_event(UIController* _Controller, UINode* _Target);
                static void       node_events_process_resize_event(UINode* _Target, const int _Events);
                static bool       node_events_if_wants_resize_event(UINode* _Target, const int _Events);

                static auto       node_events_catch_move_event(UIController* _Controller, UINode* _Target);
                static void       node_events_process_move_event(UINode* _Target, const int _Events);
                static bool       node_events_if_wants_move_event(UINode* _Target, const int _Events);
            };
        }
    }
}

// Helpers
float Helpers::gizmo_radius()
{
    return 32.f;
}

gs_color Helpers::gizmo_color()
{
    return gs_color_rgba(128, 128, 255, 64);
}

gs_vec4f Helpers::compute_default_margin(float _BorderWidth, float _BorderRadius)
{
    return _BorderWidth * 2.f + _BorderRadius * 0.5f;
}

gs_vec4f Helpers::compute_default_padding(float _BorderWidth)
{
    return _BorderWidth * 2.f;
}

float Helpers::compute_text_line_height(float _BorderWidth, float _BorderRadius, float _FontSize)
{
    return _FontSize + _BorderRadius * 2.f + _BorderWidth * 0.5f;
}

gs_vec2f Helpers::compute_aligned_position(const gs_2d_boxf& _MarginBox, const gs_2d_boxf& _PaddingBox, const int _Settings)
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

gs_2d_boxf Helpers::compute_margin_box(const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Margin)
{
    // extract margin
    float topMargin     = _Margin.x;
    float leftMargin    = _Margin.y;
    float rightMargin   = _Margin.z;
    float bottomMargin  = _Margin.w;

    return gs_2d_boxf(_BoundingBox.Min + gs_vec2f(leftMargin, topMargin), _BoundingBox.Max - gs_vec2f(rightMargin, bottomMargin));
}

void Helpers::render_setup_button_style(UIController* _Controller)
{
    if(_Controller == nullptr) return;

    if(!_Controller->is_next_node_normal_style_overriden())
        _Controller->next_normal_style(_Controller->skin().Buttons.NormalStyle);

    if(!_Controller->is_next_node_hovered_style_overriden())
        _Controller->next_hovered_style(_Controller->skin().Buttons.HoveredStyle);

    if(!_Controller->is_next_node_pressed_style_overriden())
        _Controller->next_pressed_style(_Controller->skin().Buttons.PressedStyle);
}

void Helpers::render_setup_layout_style(UIController* _Controller)
{
    if(_Controller == nullptr) return;

    if(!_Controller->is_next_node_normal_style_overriden())
        _Controller->next_normal_style(_Controller->skin().Layouts.NormalStyle);

    if(!_Controller->is_next_node_hovered_style_overriden())
        _Controller->next_hovered_style(_Controller->skin().Layouts.HoveredStyle);

    if(!_Controller->is_next_node_pressed_style_overriden())
        _Controller->next_pressed_style(_Controller->skin().Layouts.PressedStyle);
}

void Helpers::render_setup_progress_style(UIController* _Controller)
{
    if(_Controller == nullptr) return;

    if(!_Controller->is_next_node_normal_style_overriden())
        _Controller->next_normal_style(_Controller->skin().ProgressBars.NormalStyle);

    if(!_Controller->is_next_node_hovered_style_overriden())
        _Controller->next_hovered_style(_Controller->skin().ProgressBars.HoveredStyle);

    if(!_Controller->is_next_node_pressed_style_overriden())
        _Controller->next_pressed_style(_Controller->skin().ProgressBars.PressedStyle);
}

void Helpers::render_setup_labels_style(UIController* _Controller)
{
    if(_Controller == nullptr) return;

    if(!_Controller->is_next_node_normal_style_overriden())
        _Controller->next_normal_style(_Controller->skin().Labels.NormalStyle);

    if(!_Controller->is_next_node_hovered_style_overriden())
        _Controller->next_hovered_style(_Controller->skin().Labels.HoveredStyle);

    if(!_Controller->is_next_node_pressed_style_overriden())
        _Controller->next_pressed_style(_Controller->skin().Labels.PressedStyle);
}

void Helpers::render_setup_inputs_style(UIController* _Controller)
{
    if(_Controller == nullptr) return;

    if(!_Controller->is_next_node_normal_style_overriden())
        _Controller->next_normal_style(_Controller->skin().Inputs.NormalStyle);

    if(!_Controller->is_next_node_hovered_style_overriden())
        _Controller->next_hovered_style(_Controller->skin().Inputs.HoveredStyle);

    if(!_Controller->is_next_node_pressed_style_overriden())
        _Controller->next_pressed_style(_Controller->skin().Inputs.PressedStyle);
}

void Helpers::layout_nodes_as_panel(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Controller == nullptr || _Target == nullptr)
        return;

    // layout children
    gs_2d_boxf marginBox  = compute_margin_box(_BoundingBox, _Margin);
    gs_2d_boxf paddingBox = compute_margin_box(marginBox, _Padding);
    gs_vec2f   position   = paddingBox.Min;
    gs_2d_boxf contentBox = gs_2d_boxf(position, position);

    _Controller->foreach_node_of(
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

    _Controller->foreach_node_of(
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

void Helpers::layout_nodes_as_scroll_area(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec2f& _Offset, const gs_vec4f& _Padding, const gs_vec4f& _Margin)
{
    if(_Controller == nullptr || _Target == nullptr)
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

    _Controller->foreach_node_of(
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

void Helpers::layout_nodes_as_vertical_stack(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Controller == nullptr || _Target == nullptr)
        return;

    // extract padding
    float topPadding    = _Padding.x;
    float bottomPadding = _Padding.w;

    // compute total size
    gs_vec2f totalsize  = gs_vec2f(0.f, 0.f);
    int      childCount = 0;

    _Controller->foreach_node_of(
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

    _Controller->foreach_node_of(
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

    _Controller->foreach_node_of(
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

void Helpers::layout_nodes_as_horizontal_stack(const UIController* _Controller, const UINode* _Target, const gs_2d_boxf& _BoundingBox, const gs_vec4f& _Padding, const gs_vec4f& _Margin, const int _Settings)
{
    if(_Controller == nullptr || _Target == nullptr)
        return;

    // extract padding
    float leftPadding   = _Padding.y;
    float rightPadding  = _Padding.z;

    // compute total size
    gs_vec2f totalsize  = gs_vec2f(0.f, 0.f);
    int      childCount = 0;

    _Controller->foreach_node_of(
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

    _Controller->foreach_node_of(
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

    _Controller->foreach_node_of(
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

auto Helpers::node_events_catch_resize_event(UIController* _Controller, UINode* _Target)
{
    // nested types
    struct EventsInfo
    {
        UINode* Node  {nullptr};
        int     Events{UINodeEvents_None};   
    };

    // auxiliary lambdas
    auto wants_resize_top = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.top_left()  - Helpers::gizmo_radius() * 0.5f,
            selfVisibleBox.top_right() + Helpers::gizmo_radius() * 0.5f)
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTop);
    };

    auto wants_resize_left = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.top_left()    - Helpers::gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_left() + Helpers::gizmo_radius() * 0.5f)
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedLeft);
    };

    auto wants_resize_right = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.top_right()    - Helpers::gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_right() + Helpers::gizmo_radius() * 0.5f)
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedRight);
    };

    auto wants_resize_bottom = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.bottom_left()  - Helpers::gizmo_radius() * 0.5f,
            selfVisibleBox.bottom_right() + Helpers::gizmo_radius() * 0.5f)
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottom);
    };

    auto wants_resize_top_left = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.top_left() - Helpers::gizmo_radius(),
            selfVisibleBox.top_left() + Helpers::gizmo_radius())
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTopLeft);
    };

    auto wants_resize_top_right = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.top_right() - Helpers::gizmo_radius(),
            selfVisibleBox.top_right() + Helpers::gizmo_radius())
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedTopRight);
    };

    auto wants_resize_bottom_left = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.bottom_left() - Helpers::gizmo_radius(),
            selfVisibleBox.bottom_left() + Helpers::gizmo_radius())
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottomLeft);
    };

    auto wants_resize_bottom_right = [](UIController* _Controller, UINode* _Target)->bool
    {
        if(_Controller == nullptr || _Target == nullptr)
            return false;

        gs_2d_boxf selfVisibleBox = _Target->get_visible_box(_Controller);

        return gs_2d_boxf(
            selfVisibleBox.bottom_right() - Helpers::gizmo_radius(),
            selfVisibleBox.bottom_right() + Helpers::gizmo_radius())
            .contains(_Controller->renderer()->get_cursor_postion()) || (_Target->Events & UINodeEvents_ResizedBottomRight);
    };

    if(_Controller == nullptr || _Target == nullptr || node_events_if_wants_move_event(_Target, _Target->Events))
        return EventsInfo({nullptr, 0});

    // catch resize event
    UINode* resized = _Target;

    if(wants_resize_top_left(_Controller, _Target))
    {
        for(auto parent = resized; parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top_left(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedTopLeft});
    }
    if(wants_resize_top_right(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top_right(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedTopRight});
    }
    if(wants_resize_bottom_left(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom_left(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedBottomLeft});
    }
    if(wants_resize_bottom_right(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom_right(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedBottomRight});
    }
    if(wants_resize_top(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_top(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedTop});
    }
    if(wants_resize_left(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_left(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedLeft});
    }
    if(wants_resize_right(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_right(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedRight});
    }
    if(wants_resize_bottom(_Controller, _Target))
    {
        for(auto parent = resized->get_parent(); parent != nullptr; parent = parent->get_parent())
        {
            if(wants_resize_bottom(_Controller, parent) && (parent->Settings & UINodeSettings_Resizable))
                resized = parent;
        }

        if(!(resized->Settings & UINodeSettings_Resizable))
            return EventsInfo({nullptr, 0});

        return EventsInfo({resized, UINodeEvents_ResizedBottom});
    }

    return EventsInfo({nullptr, UINodeEvents_None});
}

void Helpers::node_events_process_resize_event(UINode* _Target, const int _Events)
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

bool Helpers::node_events_if_wants_resize_event(UINode* _Target, const int _Events)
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

auto Helpers::node_events_catch_move_event(UIController* _Controller, UINode* _Target)
{
    struct EventsInfo
    {
        UINode* Node  {nullptr};
        int     Events{UINodeEvents_None};   
    };

    if(_Controller == nullptr || _Target == nullptr || !(_Target->Settings & UINodeSettings_Movable) || node_events_if_wants_resize_event(_Target, _Target->Events))
        return EventsInfo({nullptr, 0});

    UINode* moved = _Target;

    for(auto parent = moved->get_parent(); parent != nullptr; parent = parent->get_parent())
    {
        if(moved->Settings & UINodeSettings_Movable)
            moved = parent;
    }

    return EventsInfo({moved, UINodeEvents_Moved});
}

void Helpers::node_events_process_move_event(UINode* _Target, const int _Events)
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

bool Helpers::node_events_if_wants_move_event(UINode* _Target, const int _Events)
{
    return _Target != nullptr && (_Events & UINodeEvents_Moved);
}

// UINodes

// UINode
UINode::UINode(std::string_view _ID) : ID(_ID){}
UINode::~UINode(){}

void UINode::measure(UIController* _Controller)
{
    if(_Controller == nullptr)
        return;

    std::optional<gs_2d_boxf> box;

    _Controller->foreach_node_of(
        this,
        [this, _Controller, &box](UINode* _Node)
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

void UINode::layout (UIController* _Controller)
{
    Helpers::layout_nodes_as_panel(
        _Controller,
        this,
        State.BoundingBox,
        gs_clamp(gs_vec4f(0.f), Helpers::compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>())),
        gs_clamp(gs_vec4f(0.f), Helpers::compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>())),
        Settings);
}

void UINode::render (UIController* _Controller)
{
    if(_Controller == nullptr)
        return;

    // border
    _Controller->renderer()->push_rectangle_filled(
        State.BoundingBox.Min,
        State.BoundingBox.Max,
        NormalStyle.Border.color(),
        _Controller->renderer()->calculate_transform_matrix((float)depth()),
        NormalStyle.Border.radius());

    // fill
    _Controller->renderer()->push_rectangle_filled(
        State.BoundingBox.Min + NormalStyle.Border.width(),
        State.BoundingBox.Max - NormalStyle.Border.width(),
        NormalStyle.Background.color(),
        _Controller->renderer()->calculate_transform_matrix((float)depth()),
        NormalStyle.Border.radius(),
        NormalStyle.Background.texture());
}

void UINode::gizmos (UIController* _Controller)
{
    if(auto resize = Helpers::node_events_catch_resize_event(_Controller, this); Helpers::node_events_if_wants_resize_event(resize.Node, resize.Events) && resize.Node == this)
    {
        auto selfVisibleBox = get_visible_box(_Controller);

        switch (resize.Events)
        {
        case UINodeEvents_ResizedTop:
            _Controller->renderer()->push_rectangle_filled(
                selfVisibleBox.top_left() - gs_vec2f(0.f, Helpers::gizmo_radius()) * 0.5f,
                selfVisibleBox.top_right() + gs_vec2f(0.f, Helpers::gizmo_radius()) * 0.5f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                Helpers::gizmo_radius());
            break;

        case UINodeEvents_ResizedLeft:
            _Controller->renderer()->push_rectangle_filled(
                selfVisibleBox.top_left() - gs_vec2f(Helpers::gizmo_radius(), 0.f) * 0.5f,
                selfVisibleBox.bottom_left() + gs_vec2f(Helpers::gizmo_radius(), 0.f) * 0.5f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                Helpers::gizmo_radius());
            break;

        case UINodeEvents_ResizedRight:
            _Controller->renderer()->push_rectangle_filled(
                selfVisibleBox.top_right() - gs_vec2f(Helpers::gizmo_radius(), 0.f) * 0.5f,
                selfVisibleBox.bottom_right() + gs_vec2f(Helpers::gizmo_radius(), 0.f) * 0.5f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                Helpers::gizmo_radius());
            break;

        case UINodeEvents_ResizedBottom:
            _Controller->renderer()->push_rectangle_filled(
                selfVisibleBox.bottom_left() - gs_vec2f(0.f, Helpers::gizmo_radius()) * 0.5f,
                selfVisibleBox.bottom_right() + gs_vec2f(0.f, Helpers::gizmo_radius()) * 0.5f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                Helpers::gizmo_radius());
            break;

        case UINodeEvents_ResizedTopLeft:
            _Controller->renderer()->push_arc_filled(
                selfVisibleBox.top_left(),
                Helpers::gizmo_radius(),
                Helpers::gizmo_radius(),
                0.f,
                360.f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;
        
        case UINodeEvents_ResizedTopRight:
            _Controller->renderer()->push_arc_filled(
                selfVisibleBox.top_right(),
                Helpers::gizmo_radius(),
                Helpers::gizmo_radius(),
                0.f,
                360.f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;

        case UINodeEvents_ResizedBottomLeft:
            _Controller->renderer()->push_arc_filled(
                selfVisibleBox.bottom_left(),
                Helpers::gizmo_radius(),
                Helpers::gizmo_radius(),
                0.f,
                360.f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;

        case UINodeEvents_ResizedBottomRight:
            _Controller->renderer()->push_arc_filled(
                selfVisibleBox.bottom_right(),
                Helpers::gizmo_radius(),
                Helpers::gizmo_radius(),
                0.f,
                360.f,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++));
            break;
        }
    }
}

void UINode::events (UIController* _Controller)
{
    if(_Controller == nullptr)
        return;

    // catch resize event
    if(auto resize = Helpers::node_events_catch_resize_event(_Controller, this); Helpers::node_events_if_wants_resize_event(resize.Node, resize.Events))
    {
        Helpers::node_events_process_resize_event(resize.Node, resize.Events);
        return;
    }

    // catch move event
    if(auto resize = Helpers::node_events_catch_move_event(_Controller, this); Helpers::node_events_if_wants_move_event(resize.Node, resize.Events))
    {
        Helpers::node_events_process_move_event(resize.Node, resize.Events);
        return;
    }
}

bool UINode::intercept (UIController* _Controller)
{
    (void)_Controller;
    return false;
}

void UINode::restore(UIController*)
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

gs_2d_boxf UINode::get_clipping_box(const UIController* _Controller) const
{
    auto calculate_clipping_box = [](const UIController* _Controller, const UINode* _Node)->gs_2d_boxf
    {
        if(_Node == nullptr)
        {
            return _Controller != nullptr ?
                        _Controller->renderer()->current_viewport() :
                            gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(gs_huge<float>(), gs_huge<float>()));
        }

        const UINode* next        = _Node;
        UINode*       parent      = _Node->get_parent();
        gs_2d_boxf    clippingBox = next->State.BoundingBox;

        while (parent)
        {
            next        = parent;
            parent      = parent->get_parent();
            clippingBox = clippingBox.clip_with(next->get_visible_box(_Controller));
        }

        return clippingBox;
    };

    return calculate_clipping_box(_Controller, this);
}

gs_2d_boxf UINode::get_visible_box(const UIController* _Context) const
{
    return State.BoundingBox.clip_with(get_clipping_box(_Context));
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

// Layouts

// UIPanel
class UIPanel : public UINode
{
public:
    UIPanel(std::string_view _ID) : UINode(_ID){}
    virtual ~UIPanel(){}

    void measure(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        // measure self
        UINode::measure(_Controller);

        Padding = gs_clamp(Padding, Helpers::compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>()));
        Margin  = gs_clamp(Margin, Helpers::compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>()));

        ContentBox = gs_2d_boxf(
            ContentBox.Min - gs_vec2f(Margin.x, Margin.y),
            ContentBox.Max + gs_vec2f(Margin.z, Margin.w));
    }

    virtual void layout (UIController* _Controller) override
    {
        // layout self
        State.BoundingBox = gs_2d_boxf(
            State.BoundingBox.Min,
            State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

        // layout children
        Helpers::layout_nodes_as_panel(
            _Controller,
            this,
            State.BoundingBox,
            Padding,
            Margin,
            Settings);
    }

    mutable gs_vec4f Padding {gs_vec4f(0.f)};
    mutable gs_vec4f Margin  {gs_vec4f(0.f)};
};

// UIScrollArea
class UIScrollArea : public UIPanel
{
public:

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

    UIScrollArea(std::string_view _ID) : UIPanel(_ID){}
    virtual ~UIScrollArea(){}

    virtual void measure (UIController* _Controller) override
    {
        UIPanel::measure(_Controller);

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

    virtual void layout (UIController* _Controller) override
    {
        // layout self
        State.BoundingBox = gs_2d_boxf(
            State.BoundingBox.Min,
            State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

        // layout scrollbars
        UIStyle style       = Helpers::render_request_node_style(_Controller, this);
        float   scrollWidth = style.Border.radius() * 2.f;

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
        Helpers::layout_nodes_as_scroll_area(
            _Controller,
            this,
            State.BoundingBox,
            gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position()),
            gs_clamp(Padding, Helpers::compute_default_padding(NormalStyle.Border.width()), gs_vec4f(gs_huge<float>())),
            gs_clamp(Margin, Helpers::compute_default_margin(NormalStyle.Border.width(), NormalStyle.Border.radius()), gs_vec4f(gs_huge<float>())));
    }

    virtual void gizmos (UIController* _Controller) override
    {
        if(_Controller == nullptr || ((Hover == UINodeHover_None) && !Selected))
            return;

        // render default gizmos
        UIPanel::gizmos(_Controller);

        if(Helpers::node_events_if_wants_move_event(this, Events) ||
            Helpers::node_events_if_wants_resize_event(this, Events))
        {
            return;
        }

        // render scrollbars        
        UIStyle style = Helpers::render_request_node_style(_Controller, this);

        // render vertical scrollbar
        if(
            VerticalScroll.is_scrollable() &&
            (VerticalScrollBar.contains(_Controller->renderer()->get_cursor_postion()) || VerticalScrollBarSliderMoves) &&
            !HorizontalScrollBarSliderMoves)
        {
            // scrool bar
            _Controller->renderer()->push_rectangle_filled(
                VerticalScrollBar.Min,
                VerticalScrollBar.Max,
                style.Border.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());  

            _Controller->renderer()->push_rectangle_filled(
                VerticalScrollBar.Min + style.Border.width(),
                VerticalScrollBar.Max - style.Border.width(),
                style.Background.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());

            // scroll bar slider
            _Controller->renderer()->push_rectangle_filled(
                VerticalScrollBarSlider.Min,
                VerticalScrollBarSlider.Max,
                style.Border.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());

            return;
        }

        // render horizontal scrollbar
        if(
            HorizontalScroll.is_scrollable() &&
            (HorizontalScrollBar.contains(_Controller->renderer()->get_cursor_postion()) || HorizontalScrollBarSliderMoves) &&
            !VerticalScrollBarSliderMoves)
        {
            // scrool bar
            _Controller->renderer()->push_rectangle_filled(
                HorizontalScrollBar.Min,
                HorizontalScrollBar.Max,
                style.Border.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());  

            _Controller->renderer()->push_rectangle_filled(
                HorizontalScrollBar.Min + style.Border.width(),
                HorizontalScrollBar.Max - style.Border.width(),
                style.Background.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());

            // scroll bar slider
            _Controller->renderer()->push_rectangle_filled(
                HorizontalScrollBarSlider.Min,
                HorizontalScrollBarSlider.Max,
                style.Border.color(),
                _Controller->renderer()->calculate_transform_matrix((float)State.GizmoDepth++),
                style.Border.radius());
            
            return;
        }
    }

    virtual void events (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        float    deltaTime        = 1.f / (float)_Controller->renderer()->get_rendering_queue_metrics().FrameRate;
        gs_vec2f deltaScroll      = gs_vec2f(HorizontalScroll.get_slider_offset_scale(), VerticalScroll.get_slider_offset_scale()) * ContentBox.size();
        gs_vec2f mouseWheelOffset = Frenchie::Application::ApplicationPlatformBackend::get_mouse_wheel_scroll_offset();

        // catch resize event
        if(!VerticalScrollBarSliderMoves && !HorizontalScrollBarSliderMoves)
        {
            if(auto resize = Helpers::node_events_catch_resize_event(_Controller, this); Helpers::node_events_if_wants_resize_event(resize.Node, resize.Events))
            {
                Helpers::node_events_process_resize_event(resize.Node, resize.Events);
                return;
            }
        }

        // catch vertical scroll bar events
        if(VerticalScroll.is_scrollable())
        {
            // scroll by slider
            if(VerticalScrollBar.contains(_Controller->renderer()->get_cursor_postion()) && 
                Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                VerticalScrollBarSliderMoves          = true;

                VerticalScroll.set_slider_offset(
                    _Controller->renderer()->get_cursor_postion().y -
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
            if(HorizontalScrollBar.contains(_Controller->renderer()->get_cursor_postion()) && 
                Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                HorizontalScrollBarSliderMoves          = true;

                HorizontalScroll.set_slider_offset(
                    _Controller->renderer()->get_cursor_postion().x -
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

        UIPanel::events(_Controller);
    }

    virtual bool intercept(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return false;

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

        if(VerticalScroll.is_scrollable() && VerticalScrollBar.contains(_Controller->renderer()->get_cursor_postion()))
            return true;

        if(HorizontalScroll.is_scrollable() && HorizontalScrollBar.contains(_Controller->renderer()->get_cursor_postion()))
            return true;

        return VerticalScrollBarSliderMoves || HorizontalScrollBarSliderMoves;
    }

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
    UIVerticalStack(std::string_view _ID) : UIPanel(_ID){}
    virtual ~UIVerticalStack(){}

    virtual void measure (UIController* _Controller) override
    {
        UIPanel::measure(_Controller);

        // cache previous layout data
        if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentHorizontally)
        {
            if(!PrevMinimumWidth.has_value())
                PrevMinimumWidth = MinimumSize.x;

            if(!PrevMaximumWidth.has_value())
                PrevMaximumWidth = MaximumSize.x;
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

    virtual void layout (UIController* _Controller) override
    {
        // layout self
        State.BoundingBox = gs_2d_boxf(
            State.BoundingBox.Min,
            State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

        // layout children
        Helpers::layout_nodes_as_vertical_stack(
            _Controller,
            this,
            State.BoundingBox,
            Padding,
            Margin,
            Settings);
    }

    mutable std::optional<float> PrevMinimumWidth {std::optional<float>()};
    mutable std::optional<float> PrevMaximumWidth {std::optional<float>()};
};

// UIHorizontalStack
class UIHorizontalStack : public UIPanel
{
public:
    UIHorizontalStack(std::string_view _ID) : UIPanel(_ID){}
    virtual ~UIHorizontalStack(){}

    virtual void measure (UIController* _Controller) override
    {
        UIPanel::measure(_Controller);

        // cache previous layout data
        if(Settings & UINodeSettings_::UINodeSettings_ResizeToContentVertically)
        {
            if(!PrevMinimumHeight.has_value())
                PrevMinimumHeight = MinimumSize.y;

            if(!PrevMaximumHeight.has_value())
                PrevMaximumHeight = MaximumSize.y;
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

    virtual void layout (UIController* _Controller) override
    {
        // layout self
        State.BoundingBox = gs_2d_boxf(
            State.BoundingBox.Min,
            State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

        // layout children
        Helpers::layout_nodes_as_horizontal_stack(
            _Controller,
            this,
            State.BoundingBox,
            Padding,
            Margin,
            Settings);
    }

    mutable std::optional<float> PrevMinimumHeight{std::optional<float>()};
    mutable std::optional<float> PrevMaximumHeight{std::optional<float>()};
};

// UIGridPlace
class UIGridPlace : public UIPanel
{
public:
    UIGridPlace(std::string_view _ID) : UIPanel(_ID){}
    virtual ~UIGridPlace(){}
    int Row   {0};
    int Column{0};
};

// UIGrid
class UIGrid : public UIPanel
{
public:
    UIGrid(std::string_view _ID) : UIPanel(_ID){}
    virtual ~UIGrid(){}

    virtual void layout (UIController* _Context) override
    {
        if(_Context == nullptr || _Context->renderer() == nullptr)
            return;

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

        _Context->foreach_node_of(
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

        _Context->foreach_node_of(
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
        gs_vec2f origin   = Helpers::compute_aligned_position(paddingBox, contentBox, Settings);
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

        _Context->foreach_node_of(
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

    std::vector<gs_2d_boxf> Cells     {std::vector<gs_2d_boxf>()};
    std::vector<gs_2d_boxf> CellsCache{std::vector<gs_2d_boxf>()};
    int                     ColsCount {4};
    int                     RowsCount {4};
};

// UIPopup
class UIPopup : public UIScrollArea
{
public:
    UIPopup(std::string_view _ID);
    virtual ~UIPopup();
    virtual void layout(UIController*) override;
    bool Shown{false};
};

// Widgets
class UILabel : public UINode
{
public:
    UILabel(const std::string_view _ID) : UINode(_ID){}
    virtual ~UILabel(){}

    virtual void layout (UIController* _Controller) override
    {
        if(_Controller == nullptr) return;

        std::string_view text            = _Controller->request_text(Text);
        UIStyle          textStyle       = Helpers::render_request_node_style(_Controller, this);
        gs_2d_boxf       textBoundingBox = _Controller->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
        float            textLineHeight  = Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

        MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
        MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
        State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        std::string_view text            = _Controller->request_text(Text);
        UIStyle          textStyle       = Helpers::render_request_node_style(_Controller, this);
        gs_2d_boxf       textBoundingBox = _Controller->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());

        _Controller->renderer()->push_text_wrapped(
            gs_vec2f(State.BoundingBox.Min.x, State.BoundingBox.center().y - textBoundingBox.height() * 0.5f),
            text.begin(),
            text.end(),
            MaximumSymbolsCount,
            textStyle.Font.size(),
            textStyle.Font.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            textStyle.Font.font());
    }

    virtual void gizmos (UIController* _Controller) override{(void)_Controller;}
    virtual void events (UIController* _Controller) override{(void)_Controller;}

    static void create(UIController* _Controller, std::string_view _ID, std::pair<int, int> _Text, const int _MaximumSymbolsCount)
    {
        if(_Controller == nullptr)
            return;

        Helpers::render_setup_labels_style(_Controller);

        if(_Controller->begin_node<UILabel>(_ID))
        {
            UILabel* widget = _Controller->rendering_stack_top<UILabel>();
            widget->Text                = _Text;
            widget->MaximumSymbolsCount = _MaximumSymbolsCount;
            widget->Settings            = UINodeSettings_None;
            _Controller->end_node<UILabel>();
        }
    }
    
    std::pair<int, int> Text               {std::pair<int, int>()};
    int                 MaximumSymbolsCount{gs_huge<int>()};
};

// UIPushButton
class UIPushButton : public UINode
{
public:
    UIPushButton(const std::string_view _ID) : UINode(_ID)
    {
        State.BoundingBox = gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(256.f, 128.f));
    }

    virtual ~UIPushButton(){}

    virtual void layout (UIController* _Controller) override{(void)_Controller;}

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        auto style = Helpers::render_request_node_style(_Controller, this);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // text
        auto label = _Controller->request_text(Label);

        gs_2d_boxf textBoundingBox = _Controller->renderer()->calculate_bounding_box(
            label.begin(),
            label.end(),
            style.Font.size(),
            style.Font.font());

        _Controller->renderer()->push_text_wrapped(
            gs_clamp(
                State.BoundingBox.center() - textBoundingBox.size() * 0.5f,
                State.BoundingBox.Min + style.Border.width(),
                State.BoundingBox.Max - style.Border.width()),
            label.begin(),
            label.end(),
            State.BoundingBox,
            style.Font.size(),
            style.Font.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos (UIController* _Controller) override{(void)_Controller;}

    virtual void events (UIController* _Controller) override
    {
        if(_Controller == nullptr || !get_visible_box(_Controller).contains(_Controller->renderer()->get_cursor_postion()))
            return;

        Clicked = Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked();
        UINode::events(_Controller);
    }

    static bool create(UIController* _Controller, std::string_view _ID, std::pair<int, int> _Label)
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIPushButton>(_ID))
        {
            UIPushButton* widget = _Controller->rendering_stack_top<UIPushButton>();
            widget->Label    = _Label;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIPushButton>();
            return widget->Clicked;
        }

        return false;
    }

    bool                Clicked{false};
    std::pair<int, int> Label;
};

// UIPopupButton
class UIPopupButton : public UIPushButton
{
public:
    UIPopupButton(const std::string_view _ID) : UIPushButton(_ID){}
    virtual ~UIPopupButton(){}

    virtual void layout (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        std::string_view text            = _Controller->request_text(Label);
        UIStyle          textStyle       = Helpers::render_request_node_style(_Controller, this);
        gs_2d_boxf       textBoundingBox = _Controller->renderer()->calculate_bounding_box(text.begin(), text.end(), textStyle.Font.size(), textStyle.Font.font());
        float            textLineHeight  = Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

        MinimumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MinimumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
        MaximumSize       = gs_vec2f(gs_max(textBoundingBox.width() + textLineHeight * 0.5f, MaximumSize.x), gs_max(textLineHeight, textBoundingBox.height()));
        State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(textBoundingBox.size(), MinimumSize, MaximumSize));
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        auto label = _Controller->request_text(Label);
        auto style = Helpers::render_request_node_style(_Controller, this);

        // fill
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // text
        gs_2d_boxf textBoundingBox = _Controller->renderer()->calculate_bounding_box(
            label.begin(),
            label.end(),
            style.Font.size(),
            style.Font.font());

        _Controller->renderer()->push_text_wrapped(
            gs_clamp(
                gs_vec2f(State.BoundingBox.Min.x, (State.BoundingBox.center() - textBoundingBox.size() * 0.5f).y),
                State.BoundingBox.Min + style.Border.width(),
                State.BoundingBox.Max - style.Border.width()),
            label.begin(),
            label.end(),
            State.BoundingBox,
            style.Font.size(),
            style.Font.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos (UIController* _Controller) override{(void)_Controller;}

    virtual void events (UIController* _Controller) override{(void)_Controller;}

    static bool  create (UIController* _Controller, std::string_view _ID, std::pair<int, int> _Label)
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIPopupButton>(_ID))
        {
            UIPopupButton* widget = _Controller->rendering_stack_top<UIPopupButton>();
            widget->Label    = _Label;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIPopupButton>();
            return widget->Clicked;
        }

        return false;
    }

    bool                Clicked{false};
    std::pair<int, int> Label;
};

// UICheckButton
class UICheckBox : public UINode
{
public:
    UICheckBox(const std::string_view _ID) : UINode(_ID){}
    virtual ~UICheckBox(){}

    virtual void layout (UIController* _Controller) override
    {
        MinimumSize       = Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());
        MaximumSize       = MinimumSize;
        State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        auto style = Helpers::render_request_node_style(_Controller, this);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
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

            _Controller->renderer()->push_line(
                line.P1,
                line.P2,
                style.Border.width(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()));

            _Controller->renderer()->push_line(
                line.P1,
                gs_vec2f(
                    State.BoundingBox.center().x + State.BoundingBox.width() * 0.5f * 0.7f,
                    State.BoundingBox.center().y - State.BoundingBox.height() * 0.5f * 0.9f),
                style.Border.width(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                line);
        }
    }

    virtual void gizmos (UIController* _Controller) override
    {
        (void)_Controller;
    }

    virtual void events (UIController* _Controller) override
    {
        if(_Controller == nullptr || !get_visible_box(_Controller).contains(_Controller->renderer()->get_cursor_postion()))
            return;
            
        if(Checked != nullptr && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            *Checked = !(*Checked);
        UINode::events(_Controller);
    }

    static bool create(UIController* _Controller, std::string_view _ID, bool* _Checked)
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UICheckBox>(_ID))
        {
            UICheckBox* widget = _Controller->rendering_stack_top<UICheckBox>();
            widget->Checked  = _Checked;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UICheckBox>();
            return widget->Checked != nullptr && *widget->Checked;
        }

        return false;
    }

    bool* Checked{nullptr};
};

// UIRadioButton
class UIRadioButton : public UICheckBox
{
public:
    UIRadioButton(const std::string_view _ID) : UICheckBox(_ID){}
    virtual ~UIRadioButton(){}

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr) return;

        auto style = Helpers::render_request_node_style(_Controller, this);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // radio ellipse
        if(Checked != nullptr && *Checked)
        {
            _Controller->renderer()->push_rectangle_filled(
                State.BoundingBox.Min + style.Border.width(),
                State.BoundingBox.Max - style.Border.width(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius(),
                style.Background.texture());
        }
    }

    static bool create(UIController* _Controller, std::string_view _ID, bool* _Checked)
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIRadioButton>(_ID))
        {
            UIRadioButton* widget = _Controller->rendering_stack_top<UIRadioButton>();
            widget->Checked  = _Checked;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIRadioButton>();
            return widget->Checked != nullptr && *widget->Checked;
        }

        return false;
    }
};

// UISliderButton
class UISliderButton : public UICheckBox
{
public:
    UISliderButton(const std::string_view _ID) : UICheckBox(_ID){}
    virtual ~UISliderButton(){}

    virtual void layout (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        MinimumSize       = gs_vec2f(
            Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()) * 2.f,
            Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
        
        MaximumSize       = MinimumSize;
        State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr) return;

        auto style = Helpers::render_request_node_style(_Controller, this);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        if(Checked != nullptr && *Checked)
        {
            // fill
            _Controller->renderer()->push_rectangle_filled(
                State.BoundingBox.Min + HoveredStyle.Border.width(),
                State.BoundingBox.Max - HoveredStyle.Border.width(),
                HoveredStyle.Background.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                HoveredStyle.Border.radius(),
                HoveredStyle.Background.texture());

            // radio ellipse
            _Controller->renderer()->push_rectangle_filled(
                gs_vec2f(State.BoundingBox.center().x, State.BoundingBox.Min.y) + gs_vec2f(0.f, style.Border.width()),
                State.BoundingBox.Max - style.Border.width(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius(),
                style.Background.texture());
        }
        else
        {
            // fill
            _Controller->renderer()->push_rectangle_filled(
                State.BoundingBox.Min + NormalStyle.Border.width(),
                State.BoundingBox.Max - NormalStyle.Border.width(),
                NormalStyle.Background.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                NormalStyle.Border.radius(),
                NormalStyle.Background.texture());

            _Controller->renderer()->push_rectangle_filled(
                State.BoundingBox.Min + style.Border.width(),
                gs_vec2f(State.BoundingBox.center().x, State.BoundingBox.Max.y) - gs_vec2f(0.f, style.Border.width()),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                style.Border.radius(),
                style.Background.texture());
        }
    }

    static bool create(UIController* _Controller, std::string_view _ID, bool* _Checked)
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UISliderButton>(_ID))
        {
            UISliderButton* widget = _Controller->rendering_stack_top<UISliderButton>();
            widget->Checked  = _Checked;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UISliderButton>();
            return widget->Checked != nullptr && *widget->Checked;
        }

        return false;
    }
};

// UIInputString
template<bool Multiline = true>
class UIInputString : public UIScrollArea
{
public:

    UIInputString(const std::string_view _ID) : UIScrollArea(_ID){}
    virtual ~UIInputString(){}

    virtual void measure (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        // measure self
        UIScrollArea::measure(_Controller);

        if(TextRef == nullptr)
            return;
        
        gs_2d_boxf marginBox  = Helpers::compute_margin_box(State.BoundingBox, Margin);
        gs_2d_boxf paddingBox = Helpers::compute_margin_box(marginBox, Padding);
        UIStyle    style      = Helpers::render_request_node_style(_Controller, this);
        
        if(!Multiline)
        {
            MinimumSize       = gs_vec2f(MinimumSize.x, Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
            MaximumSize       = gs_vec2f(MaximumSize.x, Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size()));
            State.BoundingBox = gs_2d_boxf(State.BoundingBox.Min, State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));
        }

        TextPosition = paddingBox.Min + gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position());

        ContentBox   = gs_2d_boxf(
            TextPosition,
            TextPosition + _Controller->renderer()->calculate_bounding_box(
                (*TextRef).begin(),
                (*TextRef).end(),
                style.Font.size(),
                style.Font.font(),
                SymbolChanger).size());
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        // render text
        std::string& text        = *TextRef;
        UIStyle      style       = Helpers::render_request_node_style(_Controller, this);
        float        fontScale   = style.Font.font().get_scale(style.Font.size());
        gs_2d_boxf   clippingBox = get_clipping_box(_Controller);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min + style.Border.width(),
            State.BoundingBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius(),
            style.Background.texture());

        // text
        _Controller->renderer()->push_clip_box(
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
            _Controller->renderer()->push_text(
                TextPosition,
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                style.Font.font(),
                false,
                [&](const gs_2d_boxf& _CurrentSymbolBoundingBox, const gs_vec2f& _CursorPosition, const int& _Utf8IteratorPosition, const unsigned int&)
                {
                    // calculate hovered symbol position and bounding box
                    if(_CurrentSymbolBoundingBox.contains(_Controller->renderer()->get_cursor_postion()))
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
            _Controller->renderer()->push_text(
                TextPosition,
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()),
                style.Font.font(),
                true,
                [&](const gs_2d_boxf&, const gs_vec2f& _CursorPosition, const int& _Utf8IteratorPosition, const unsigned int& _Symbol)
                {
                    if(_Utf8IteratorPosition >= Cursor.get_left() && _Utf8IteratorPosition <= Cursor.get_right())
                    {
                        _Controller->renderer()->push_rectangle_filled(
                            _CursorPosition,
                            _CursorPosition + gs_vec2f(
                                (style.Font.font().contains_glyph(_Symbol) ? style.Font.font().retrieve_glyph(_Symbol).Advance * fontScale : 0.f),
                                style.Font.size()),
                            Helpers::gizmo_color(),
                            _Controller->renderer()->calculate_transform_matrix((float)depth()));
                    }
                },
                SymbolChanger);
        }

        // render hovered symbol bounding box
        if(_Controller->is_current_node_mouse_hovered(this) && CursorRenderingData.HoveredSymbolBoundingBox.has_value())
        {
            _Controller->renderer()->push_rectangle_filled(
                CursorRenderingData.HoveredSymbolBoundingBox.value().Min,
                CursorRenderingData.HoveredSymbolBoundingBox.value().Max,
                Helpers::gizmo_color(),
                _Controller->renderer()->calculate_transform_matrix((float)depth()));
            CursorRenderingData.HoveredSymbolBoundingBox.reset();
        }

        // render cursor
        if(_Controller->is_current_node_selected(this))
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

            if(renderCursor || _Controller->is_current_node_key_down(this) || _Controller->is_current_node_mouse_down(this))
            {
                _Controller->renderer()->push_rectangle_filled(
                    CursorRenderingData.CursorPosition,
                    CursorRenderingData.CursorPosition + gs_vec2f(4.f, style.Font.size()),
                    style.Font.color(),
                    _Controller->renderer()->calculate_transform_matrix((float)depth()));
            }
        }

        _Controller->renderer()->pop_clip_box();
    }

    virtual void gizmos (UIController* _Controller) override
    {
        if(Multiline)
            UIScrollArea::gizmos(_Controller);
    }

    virtual void events (UIController* _Controller) override
    {
        if(catch_textual_events(_Controller))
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
            UIScrollArea::events(_Controller);
    }

    bool catch_textual_events(UIController* _Controller)
    {
        if(_Controller == nullptr || TextRef == nullptr)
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
        gs_2d_boxf marginBox  = Helpers::compute_margin_box(State.BoundingBox, Margin);
        gs_2d_boxf paddingBox = Helpers::compute_margin_box(marginBox, Padding);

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
    std::function<unsigned char(unsigned char)> SymbolChanger               {[this](unsigned char _Symbol){return Config & UIInputStringSettings_Password ? '*' : _Symbol;}};

    static bool create(UIController* _Controller, std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
    {
        if(_Controller == nullptr)
            return false;

        Helpers::render_setup_inputs_style(_Controller);

        if(_Controller->begin_node<UIInputString<Multiline>>(_ID))
        {
            UIInputString<Multiline>* widget = _Controller->rendering_stack_top<UIInputString<Multiline>>();
            widget->TextRef  = _Input;
            widget->Config   = _Settings;
            widget->Filter   = _Filter;
            widget->Settings = UINodeSettings_Selectable;
            _Controller->end_node<UIInputString<Multiline>>();
            return widget->Edited;
        }

        return false;
    }
};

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

    virtual void layout (UIController* _Controller) override
    {
        (void)_Controller;
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        UIStyle    style       = Helpers::render_request_node_style(_Controller, this);
        float      input       = gs_clamp<float>((float)Value, (float)Minimum, (float)Maximum) - (float)Minimum;
        float      range       = (float)(Maximum - Minimum);
        float      progress    = gs_clamp(input / range, 0.f, 1.f);
        gs_2d_boxf boundingBox = State.BoundingBox;

        // border
        _Controller->renderer()->push_rectangle_filled(
            boundingBox.Min,
            boundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // fill
        gs_vec2f offset = gs_vec2f(
            gs_min(boundingBox.width() * 0.1f, style.Border.radius()),
            gs_min(boundingBox.height() * 0.1f, style.Border.radius()));

        _Controller->renderer()->push_rectangle_filled(
            boundingBox.Min + offset,
            boundingBox.Min + offset + gs_vec2f((boundingBox.width() - offset.x * 2.f) * progress, boundingBox.height() - offset.y * 2.f),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // text
        std::string text = Frenchie::Core::String::format("%.2f %%", (progress * 100.f));

        auto textBox = _Controller->renderer()->calculate_bounding_box(
                text.begin(),
                text.end(),
                style.Font.size(),
                style.Font.font());

        _Controller->renderer()->push_text_wrapped(
            gs_clamp(boundingBox.center() - textBox.size() * 0.5f, boundingBox.Min, boundingBox.Max),
            text.begin(),
            text.end(),
            State.BoundingBox,
            style.Font.size(),
            style.Font.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos (UIController* _Controller) override
    {
        (void)_Controller;
    }

    virtual void events (UIController* _Controller) override
    {
        UINode::events(_Controller);
    }

    static  void create(UIController* _Controller, std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
    {
        if(_Controller == nullptr)
            return;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIProgressBarDefault<Type>>(_ID))
        {
            UIProgressBarDefault<Type>* widget = _Controller->rendering_stack_top<UIProgressBarDefault<Type>>();
            widget->Value    = _Input;
            widget->Minimum  = _Min;
            widget->Maximum  = _Max;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIProgressBarDefault<Type>>();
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

    virtual void layout (UIController* _Controller) override
    {
        (void)_Controller;
    }

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        UIStyle    style       = Helpers::render_request_node_style(_Controller, this);
        float      input       = gs_clamp<float>((float)Value, (float)Minimum, (float)Maximum) - (float)Minimum;
        float      range       = (float)(Maximum - Minimum);
        float      progress    = gs_clamp(input / range, 0.f, 1.f);
        gs_2d_boxf boundingBox = State.BoundingBox;

        // border
        _Controller->renderer()->push_arc_filled(
            boundingBox.center(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f,
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f,
            0.f,
            360.f,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()));

        // fill
        _Controller->renderer()->push_arc_filled(
            boundingBox.center(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f - style.Border.width(),
            gs_min(boundingBox.width(), boundingBox.height()) * 0.5f - style.Border.width(),
            0.f,
            360.f * progress,
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()));

        // text
        std::string text = Frenchie::Core::String::format("%.2f %%", (progress * 100.f));

        _Controller->renderer()->push_text_wrapped(
            gs_clamp(
                boundingBox.center() - _Controller->renderer()->calculate_bounding_box(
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
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Font.font());
    }

    virtual void gizmos (UIController* _Controller) override
    {
        (void)_Controller;
    }

    static void create(UIController* _Controller, std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
    {
        if(_Controller == nullptr)
            return;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIProgressBarCircular<Type>>(_ID))
        {
            UIProgressBarCircular<Type>* widget = _Controller->rendering_stack_top<UIProgressBarCircular<Type>>();
            widget->Value     = _Input;
            widget->Minimum   = _Min;
            widget->Maximum   = _Max;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIProgressBarCircular<Type>>();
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

    virtual void layout (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        UIStyle style      = Helpers::render_request_node_style(_Controller, this);
        float   lineHeight = Helpers::compute_text_line_height(get_maximum_border_width(), get_maximum_border_radius(), get_maximum_font_size());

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

    virtual void render (UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        UIStyle style = Helpers::render_request_node_style(_Controller, this);

        // border
        _Controller->renderer()->push_rectangle_filled(
            State.BoundingBox.Min,
            State.BoundingBox.Max,
            style.Border.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());

        // slider
        _Controller->renderer()->push_rectangle_filled(
            SliderBox.Min + style.Border.width(),
            SliderBox.Max - style.Border.width(),
            style.Background.color(),
            _Controller->renderer()->calculate_transform_matrix((float)depth()),
            style.Border.radius());
    }

    virtual void gizmos (UIController* _Controller) override
    {
        (void)_Controller;
    }

    virtual void events (UIController* _Controller) override
    {
        if(_Controller == nullptr || !get_visible_box(_Controller).contains(_Controller->renderer()->get_cursor_postion()))
            return;

        if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
        {
            SliderMoved            = true;
            SliderPosition         = (_Controller->renderer()->get_cursor_postion().x - State.BoundingBox.Min.x - SliderBox.width() * 0.5f) / (State.BoundingBox.width() - SliderBox.width());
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

        UINode::events(_Controller);
    }

    static void create(UIController* _Controller, std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
    {
        if(_Controller == nullptr)
            return;

        Helpers::render_setup_button_style(_Controller);

        if(_Controller->begin_node<UIInputScalarSlider<Type>>(_ID))
        {
            UIInputScalarSlider<Type>* widget = _Controller->rendering_stack_top<UIInputScalarSlider<Type>>();
            widget->Value    = _Input;
            widget->Minimum  = _Min;
            widget->Maximum  = _Max;
            widget->Delta    = _Delta;
            widget->Settings = UINodeSettings_None;
            _Controller->end_node<UIInputScalarSlider<Type>>();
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

    virtual void measure(UIController* _Controller) override
    {
        if(!Selected && Value != nullptr)
            Text = Frenchie::Core::String::format(Format, *Value);

        UIInputString<false>::measure(_Controller);
    }

    virtual void events(UIController* _Controller) override
    {
        if(_Controller == nullptr || Value == nullptr)
            return;

        UIInputString<false>::events(_Controller);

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

    static void create(UIController* _Controller, std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta, const std::string& _Format)
    {
        if(_Controller == nullptr)
            return;

        Helpers::render_setup_inputs_style(_Controller);

        if(_Controller->begin_node<UIInputScalar<Type>>(_ID))
        {
            UIInputScalar<Type>* widget = _Controller->rendering_stack_top<UIInputScalar<Type>>();
            widget->Value     = _Input;
            widget->Minimum   = _Min;
            widget->Maximum   = _Max;
            widget->Delta     = _Delta;
            widget->Format    = _Format;
            widget->Settings  = UINodeSettings_Selectable;
            widget->Config   |= UIInputStringSettings_ReturnTrueOnEnter | UIInputStringSettings_StopEditOnEscape;
            _Controller->end_node<UIInputScalar<Type>>();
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

// systems

// UIEventsSystem
class UIEventsSystem : public UISystem
{
public:
    UIEventsSystem(){}
    virtual ~UIEventsSystem(){}

    virtual void execute(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        // find hovered node
        _Controller->foreach_node([&](UINode* _Node){_Node->Hover = UINodeHover_None;});
        UINode* hoveredNode = find_hovered_node(_Controller);
        if(hoveredNode != nullptr)
            hoveredNode->Hover = UINodeHover_Hovered;

        // select hovered node on click
        if(Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            _Controller->foreach_node([&](UINode* _Node){_Node->Selected = false;});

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
            _Controller->foreach_node([&](UINode* _Node)
            {
                if(!_Node->Selected)
                    _Node->Events = UINodeEvents_None;
            });
        }

        // check if anything already catches events
        if(([_Controller]()->bool
        {
            UINode* eventsCatcher = nullptr;

            _Controller->foreach_node(
                [&](UINode* _Node)
                {
                    if(_Node->Events != UINodeEvents_None || _Node->Selected)
                        eventsCatcher = _Node;
                });

            if(eventsCatcher == nullptr)
                return false;

            eventsCatcher->events(_Controller);

            return true;
        })())
        {
            return;
        }

        // catch events of a hovered node
        if(UINode* eventsCatcher = hoveredNode != nullptr ? hoveredNode : find_selected_node(_Controller); eventsCatcher != nullptr)
        {
            // reset all
            _Controller->foreach_node([&](UINode* _Node)
            {
                _Node->Hover  = UINodeHover_None;
                _Node->Events = UINodeEvents_None;
            });

            // setup new hover
            eventsCatcher->Hover = UINodeHover_Hovered;
            eventsCatcher->events(_Controller);

            // pass focus
            if((eventsCatcher->Events != UINodeEvents_None)
                || eventsCatcher->Selected
                || Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed())
            {
                _Controller->foreach_node([&](UINode* _Node)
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

    UINode* find_hovered_node(UIController* _Controller)
    {
        UINode* node  = nullptr;
        float   depth = 0.f;

        _Controller->foreach_node(
            [&](UINode* _Node)
            {
                if(gs_2d_boxf visibleBox = _Node->get_visible_box(_Controller);
                    visibleBox.area() > 4.f &&
                    visibleBox.contains(_Controller->renderer()->get_cursor_postion()) &&
                    (node == nullptr || _Node->State.Depth > depth))
                {
                    depth = _Node->State.Depth;
                    node  = _Node;
                }
            }
        );

        for(UINode* ancestor = node; ancestor != nullptr; ancestor = ancestor->get_parent())
        {
            if(ancestor->intercept(_Controller))
                return ancestor;
        }
            
        return node;
    }

    UINode* find_selected_node(UIController* _Controller)
    {
        if(_Controller == nullptr)
            return nullptr;

        UINode* selected = nullptr;

        _Controller->foreach_node([&](UINode* _Node)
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

    virtual void execute(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        _Controller->foreach_node_of(
            nullptr,
            [this, _Controller](UINode* _Node){layout (_Controller, _Node);});

        _Controller->foreach_node_of(
            nullptr,
            [this, _Controller](UINode* _Node){measure(_Controller, _Node);});
    }

private:
    void measure(UIController* _Controller, UINode* _Node)
    {
        if(_Node == nullptr || _Controller == nullptr) return;

        _Node->measure(_Controller);

        _Controller->foreach_node_of(
            _Node,
            [this, _Controller](UINode* _Node){measure(_Controller, _Node);});
    }

    void layout(UIController* _Controller, UINode* _Node)
    {
        if(_Node == nullptr || _Controller == nullptr) return;

        _Node->layout(_Controller);

        _Controller->foreach_node_of(
            _Node,
            [this, _Controller](UINode* _Node){layout(_Controller, _Node);});
    }
};

// UIRenderingSystem
class UIRenderingSystem : public UISystem
{
public:
    UIRenderingSystem(){}
    virtual ~UIRenderingSystem(){}

    virtual void execute(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;

        std::stable_sort(
            _Controller->begin_nodes_of(nullptr),
            _Controller->end_nodes_of(nullptr),
            [](const UINode* _A, const UINode* _B){return _A->get_order() < _B->get_order();});

        int depth = 0;

        _Controller->foreach_node_of(nullptr, [this, _Controller, &depth](UINode* _Node){render(_Controller, _Node, depth);});
    }

private:
    void render(UIController* _Controller, UINode* _Node, int& _Depth)
    {
        if(_Controller == nullptr)
            return;

        // render self
        _Node->State.Depth = _Depth;
        _Node->render(_Controller);
        _Depth += _Node->State.Thickness + 1;

        gs_2d_boxf clippingBox = _Node->get_clipping_box(_Controller);

        _Controller->renderer()->push_clip_box(
            gs_2d_boxf(
                clippingBox.Min + _Node->get_maximum_border_width(),
                clippingBox.Max - _Node->get_maximum_border_width()));

        _Controller->foreach_node_of(_Node, [this, _Controller, &_Depth](UINode* _Node){render(_Controller, _Node, _Depth);});

        _Controller->renderer()->pop_clip_box();
        _Node->State.GizmoDepth = _Depth + 1;
        _Node->gizmos(_Controller);
        _Depth = _Node->State.GizmoDepth + 1;
    }
};

// UIMaintananceSystem
class UIMaintananceSystem : public UISystem
{
public:
    UIMaintananceSystem(){}
    virtual ~UIMaintananceSystem(){}

    virtual void execute(UIController* _Controller) override
    {
        if(_Controller == nullptr)
            return;
            
        _Controller->foreach_node([this, _Controller](UINode* _Node)
        {
            if(_Node->Events == UINodeEvents_None)
                _Node->Cache = _Node->State;
            _Node->restore(_Controller);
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

    void submit_to_rendering_node(UIController* _Controller)
    {
        if(_Controller == nullptr)
            return;

        if(auto node = _Controller->rendering_stack_top(); node != nullptr)
        {
            if(m_NormalStyle.has_value())
                _Controller->rendering_stack_top()->NormalStyle = m_NormalStyle.value();
            m_NormalStyle.reset();

            if(m_HoveredStyle.has_value())
                _Controller->rendering_stack_top()->HoveredStyle = m_HoveredStyle.value();
            m_HoveredStyle.reset();

            if(m_PressedStyle.has_value())
                _Controller->rendering_stack_top()->PressedStyle = m_PressedStyle.value();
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

            if(auto panel = dynamic_cast<UIPanel*>(node); panel != nullptr)
            {
                if(m_ContentMargin.has_value())
                    panel->Margin = m_ContentMargin.value();
                if(m_ContentPadding.has_value())
                    panel->Padding = m_ContentPadding.value();
            }
            m_ContentMargin.reset();
            m_ContentPadding.reset();

            if(m_Order.has_value())
                node->set_order(m_Order.value());
            m_Order.reset();
        }
    }

    void submit_to_rendered_node(UIController* _Controller)
    {
        if(_Controller == nullptr)
            return;

        if(auto node = _Controller->rendered_stack_top(); node != nullptr)
        {
            if(m_Line.has_value())
                _Controller->rendered_stack_top()->Line = m_Line.value();
            m_Line.reset();

            if(m_Indent.has_value())
                _Controller->rendered_stack_top()->Line = m_Indent.value();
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

UIPopup::UIPopup(std::string_view _ID) : UIScrollArea(_ID){}
UIPopup::~UIPopup(){}
void UIPopup::layout(UIController* _Controller)
{
    if(_Controller == nullptr)
        return;

    float width = 0.f;

    _Controller->foreach_node_of(
        this,
        [&](const UINode* _Node)
        {
            if(auto button = dynamic_cast<const UIPopupButton*>(_Node); button != nullptr)
                width = gs_max(button->State.BoundingBox.width(), width);
        });

    _Controller->foreach_node_of(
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

    UIScrollArea::layout(_Controller);
}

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
            system->execute(this);
    }
}

std::string UIController::next_id(const std::string_view _ID)
{
    if(auto top = rendering_stack_top(); top != nullptr)
        return std::string(top->get_id()).append("/").append(std::string(_ID));
    return std::string(_ID);
}

void UIController::next_normal_style(const UIStyle& _Style)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_normal_style(_Style);
}

void UIController::next_hovered_style(const UIStyle& _Style)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_hovered_style(_Style);
}

void UIController::next_pressed_style(const UIStyle& _Style)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_pressed_style(_Style);
}

void UIController::next_rendering_order(const int _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_order(_Value);
}

void UIController::next_indent(const int _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_indent(_Value);
}

void UIController::next_line(const int _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_line(_Value);
}

void UIController::same_line()
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_line(0);
}

void UIController::next_width(const float& _Value)
{
    next_minimum_width(_Value);
    next_maximum_width(_Value);

    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_width(_Value);
}

void UIController::next_height(const float& _Value)
{
    next_minimum_height(_Value);
    next_maximum_height(_Value);

    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_height(_Value);
}

void UIController::next_size(const gs_vec2f& _Value)
{
    next_minimum_size(_Value);
    next_maximum_size(_Value);
    next_width(_Value.x);
    next_height(_Value.y);
}

void UIController::next_position(const gs_vec2f& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_position(_Value);
}

void UIController::next_minimum_width(const float& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_width(_Value);
}

void UIController::next_minimum_height(const float& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_height(_Value);
}

void UIController::next_minimum_size(const gs_vec2f& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_minimum_size(_Value);
}

void UIController::next_maximum_width(const float& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_width(_Value);
}

void UIController::next_maximum_height(const float& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_height(_Value);
}

void UIController::next_maximum_size(const gs_vec2f& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_maximum_size(_Value);
}

void UIController::next_content_margin(const gs_vec4f& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_content_margin(_Value);
}

void UIController::next_content_padding(const gs_vec4f& _Value)
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->set_content_padding(_Value);
}

bool UIController::is_next_node_normal_style_overriden() const
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_normal_style();
    return false;
}

bool UIController::is_next_node_hovered_style_overriden() const
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_hovered_style();
    return false;
}

bool UIController::is_next_node_pressed_style_overriden() const
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        return found->has_pressed_style();
    return false;
}

bool UIController::is_current_node_selected(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return node != nullptr && node->Selected;
}

bool UIController::is_current_node_mouse_hovered(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return node != nullptr && (node->Hover & UINodeHover_Hovered);
}

bool UIController::does_current_node_has_modifier(const ApplicationPlatformBackendKeyModifier::Modifier& _Modifier, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::has_modifier(_Modifier);
}

bool UIController::is_current_node_mouse_down(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down(_Button);
}

bool UIController::is_current_node_mouse_pressed(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed(_Button);
}

bool UIController::is_current_node_mouse_released(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_released(_Button);
}

bool UIController::is_current_node_mouse_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked(_Button);
}

bool UIController::is_current_node_mouse_double_clicked(const ApplicationPlatformBackendMouseButton::Button& _Button, const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked(_Button);   
}

bool UIController::is_current_node_key_pressed(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_pressed(_Key);
}

bool UIController::is_current_node_key_clicked(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_clicked(_Key);
}

bool UIController::is_current_node_key_down(const ApplicationPlatformBackendKey::Key& _Key, const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_down(_Key);
}

bool UIController::is_current_node_mouse_down(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down();
}

bool UIController::is_current_node_mouse_pressed(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_pressed();
}

bool UIController::is_current_node_mouse_released(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_released();
}

bool UIController::is_current_node_mouse_clicked(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked();
}

bool UIController::is_current_node_mouse_double_clicked(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_double_clicked();
}

bool UIController::is_current_node_key_pressed(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_pressed();
}

bool UIController::is_current_node_key_clicked(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_clicked();
}

bool UIController::is_current_node_key_down(const UINode* _Node)
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return is_current_node_mouse_hovered(node) && Frenchie::Application::ApplicationPlatformBackend::is_key_down();
}

gs_2d_boxf UIController::current_bounding_box(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return node != nullptr ? node->State.BoundingBox : gs_2d_boxf();
}

gs_vec2f   UIController::current_maximum_size(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return node != nullptr ? node->MaximumSize : gs_vec2f();
}

gs_vec2f   UIController::current_minimum_size(const UINode* _Node) const
{
    const UINode* node = _Node != nullptr ? _Node : rendering_stack_top();
    return node != nullptr ? node->MinimumSize : gs_vec2f();
}

void UIController::setup_node(UINode* _Node, const int _Settings)
{
    // setup settings
    if(_Node != nullptr)
        _Node->Settings = _Settings;

    // setup submited paramters
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
    {
        found->submit_to_rendering_node(this);
        found->submit_to_rendered_node(this);
        found->reset();
    }
}

void UIController::reset_node()
{
    if(auto found = find_system<UIMaintananceSystem>(); found != nullptr)
        found->reset();
}

bool UIController::begin_panel(const std::string_view _ID, const int _Settings)
{
    Helpers::render_setup_layout_style(this);
    return begin_node<UIPanel>(_ID, _Settings);
}

void UIController::end_panel()
{
    end_node<UIPanel>();
}

bool UIController::begin_scroll_area(const std::string_view _ID, const int _Settings)
{
    Helpers::render_setup_layout_style(this);
    return begin_node<UIScrollArea>(_ID, _Settings);
}

void UIController::end_scroll_area()
{
    end_node<UIScrollArea>();
}

bool UIController::begin_vertical_stack(const std::string_view _ID, const int _Settings)
{
    Helpers::render_setup_layout_style(this);
    return begin_node<UIVerticalStack>(_ID, _Settings);
}

void UIController::end_vertical_stack()
{
    end_node<UIVerticalStack>();
}

bool UIController::begin_horizontal_stack(const std::string_view _ID, const int _Settings)
{
    Helpers::render_setup_layout_style(this);
    return begin_node<UIHorizontalStack>(_ID, _Settings);
}

void UIController::end_horizontal_stack()
{
    end_node<UIHorizontalStack>();
}

bool UIController::begin_grid(const std::string_view _ID, const int _Settings)
{
    Helpers::render_setup_layout_style(this);
    return begin_node<UIGrid>(_ID, _Settings);
}

void UIController::end_grid()
{
    end_node<UIGrid>();
}

bool UIController::begin_grid_place(const int _Row, const int _Column, const int _Settings)
{
    Helpers::render_setup_layout_style(this);

    if(begin_node<UIGridPlace>(next_id(Frenchie::Core::String::format("Place-%d-%d", _Row, _Column)), _Settings))
    {
        UIGridPlace* place = rendering_stack_top<UIGridPlace>();
        place->Row    = gs_max(_Row, 0);
        place->Column = gs_max(_Column, 0);
        return true;
    }

    return false;
}

void UIController::end_grid_place()
{
    end_node<UIGridPlace>();
}

bool UIController::begin_popup(const std::string_view _ID, bool _Show, bool _Hide, const int _Settings)
{
    next_rendering_order(UINodeRenderingOrder_Popup);

    if(auto node = request_node<UIPopup>(_ID); node != nullptr)
    {
        if(_Show) node->Shown = true;
        if(_Hide) node->Shown = false;

        if(!node->Shown)
            node->disable();
        else
            node->enable();

        if(begin_node<UIPopup>(_ID, _Settings | UINodeSettings_Singletone))
            return true;
    }

    return false;
}

void UIController::end_popup()
{
    end_node<UIPopup>();
}

bool UIController::begin_menu(const std::string_view _ID)
{
    if(rendering_stack_top())
    {
        UIPopup* popup = rendering_stack_top<UIPopup>();

        menu_button(std::string(_ID).append("/Button"), std::string(_ID));

        gs_2d_boxf box = current_bounding_box(rendered_stack_top());

        next_position(
            popup ?
                gs_vec2f(box.Min.x + box.width(), box.Min.y) :
                    gs_vec2f(box.Min.x + box.width(), box.Max.y));        

        bool gone = false;

        for(UINode* scope = rendering_stack_top(); scope != nullptr; scope = scope->get_scope())
        {
            if(auto menu = dynamic_cast<UIPopup*>(scope); menu != nullptr && !menu->Shown)
                gone = true;
        }

        if(begin_popup(
            _ID,
              is_current_node_mouse_hovered(rendered_stack_top()),
              (Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_clicked() &&
              gs_vector_length(Frenchie::Application::ApplicationPlatformBackend::get_window_cursor_dragdelta()) < 8.f) || gone,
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
            next_position(renderer()->get_cursor_postion());  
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

void UIController::end_menu()
{
    end_popup();
}

void UIController::label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount)
{
    UILabel::create(this, _ID, absorb_text(_Text), _MaximumSymbolsCount);
}

bool UIController::push_button(const std::string_view _ID, const std::string& _Label)
{
    return UIPushButton::create(this, _ID, absorb_text(_Label));
}

bool UIController::menu_button(const std::string_view _ID, const std::string& _Label)
{
    return UIPopupButton::create(this, _ID, absorb_text(_Label));
}

bool UIController::check_box(const std::string_view _ID, bool* _Checked)
{
    return UICheckBox::create(this, _ID, _Checked);
}

bool UIController::radio_button(const std::string_view _ID, bool* _Checked)
{
    return UIRadioButton::create(this, _ID, _Checked);
}

bool UIController::slider_button(const std::string_view _ID, bool* _Checked)
{
    return UISliderButton::create(this, _ID, _Checked);
}

bool UIController::input_string_mutiline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<true>::create(this, _ID, _Input, _Settings, _Filter);
}

bool UIController::input_string_singleline(const std::string_view _ID, std::string* _Input, const int _Settings, bool (*_Filter)(const unsigned int))
{
    return UIInputString<false>::create(this, _ID, _Input, _Settings, _Filter);
}

#define Type float
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type double
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type long double
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type int
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type short
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned short
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned int
template<> void UIController::progressbar_default<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarDefault<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type float
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type double
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type long double
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type int
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type short
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned short
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type unsigned int
template<> void UIController::progressbar_circular<Type>(std::string_view _ID, Type _Input, const Type _Min, const Type _Max)
{
    UIProgressBarCircular<Type>::create(this, _ID, _Input, _Min, _Max);
}
#undef Type

#define Type float
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type double
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type long double
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type int
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type short
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type unsigned short
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type unsigned int
template<> void UIController::input_scalar_slider<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalarSlider<Type>::create(this, _ID, _Input, _Min, _Max, _Delta);
}
#undef Type

#define Type float
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%f");
}
#undef Type

#define Type double
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%.4f");
}
#undef Type

#define Type long double
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%.4f");
}
#undef Type

#define Type int
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type

#define Type short
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type

#define Type unsigned short
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%u");
}
#undef Type

#define Type unsigned int
template<> void UIController::input_scalar<Type>(std::string_view _ID, Type* _Input, const Type _Min, const Type _Max, const int _Delta)
{
    UIInputScalar<Type>::create(this, _ID, _Input, _Min, _Max, _Delta, "%d");
}
#undef Type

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

std::shared_ptr<Frenchie::Application::UserInterface::UIController> Frenchie::Application::GUI()
{
    return Frenchie::Application::App::push_layer<UserInterface::UIController>();
}

UIStyle Helpers::render_request_node_style(const UIController* _Controller, const UINode* _Target)
{
    if(_Controller == nullptr || _Target == nullptr)
        return UIStyle();

    if(_Target->Hover == UINodeHover_None && !_Target->Selected)
        return _Target->NormalStyle;

    if(_Target->get_visible_box(_Controller).contains(_Controller->renderer()->get_cursor_postion()) || _Target->Selected)
        return Frenchie::Application::ApplicationPlatformBackend::is_mouse_button_down() ? _Target->PressedStyle : _Target->HoveredStyle;

    return _Target->NormalStyle;
}