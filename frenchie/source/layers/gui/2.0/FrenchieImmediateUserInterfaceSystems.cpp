#include <FrenchieImmediateUserInterfaceSystems.hpp>
#include <FrenchieImmediateUserInterfaceHelpers.hpp>

using namespace Frenchie::Application::GUI;

// UIEventsSystem
UIEventsSystem::UIEventsSystem(){}
UIEventsSystem::~UIEventsSystem(){}

void UIEventsSystem::execute()
{
    // find hovered node
    controller()->foreach_node([&](UINode* _Node){_Node->Hover = UINodeHover_None;});
    UINode* hoveredNode = find_hovered_node();
    set_hovered(hoveredNode);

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
    if(([this]()->bool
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
        controller()->foreach_node([&](UINode* _Node){_Node->Events = UINodeEvents_None;});

        // setup new hover
        set_hovered(eventsCatcher);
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

void UIEventsSystem::set_hovered(UINode* _Node)
{
    if(_Node == nullptr)
        return;
        
    controller()->foreach_node([&](UINode* _Node){_Node->Hover = UINodeHover_None;});
    _Node->Hover = UINodeHover_Hovered;
}

UINode* UIEventsSystem::find_hovered_node()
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

UINode* UIEventsSystem::find_selected_node()
{
    UINode* selected = nullptr;

    controller()->foreach_node([&](UINode* _Node)
    {
        if(selected == nullptr && _Node->Selected)
            selected = _Node;
    });

    return selected;
}

// UILayoutSystem
UILayoutSystem::UILayoutSystem(){}
UILayoutSystem::~UILayoutSystem(){}

void UILayoutSystem::execute()
{
    controller()->foreach_node_of(
        nullptr,
        [this](UINode* _Node){layout (_Node);});

    controller()->foreach_node_of(
        nullptr,
        [this](UINode* _Node){measure(_Node);});
}

void UILayoutSystem::measure(UINode* _Node)
{
    if(_Node == nullptr) return;

    _Node->measure();
    controller()->foreach_node_of( _Node, [this](UINode* _Node){measure(_Node);});
}

void UILayoutSystem::layout(UINode* _Node)
{
    if(_Node == nullptr) return;

    _Node->layout();
    controller()->foreach_node_of(_Node, [this](UINode* _Node){layout(_Node);});
}

// UIRenderingSystem
UIRenderingSystem::UIRenderingSystem(){}
UIRenderingSystem::~UIRenderingSystem(){}

void UIRenderingSystem::execute()
{
    std::stable_sort(
        controller()->begin_nodes_of(nullptr),
        controller()->end_nodes_of(nullptr),
        [](const UINode* _A, const UINode* _B){return _A->get_order() < _B->get_order();});

    int depth = 0;

    controller()->foreach_node_of(nullptr, [this, &depth](UINode* _Node){render(_Node, depth);});
}

void UIRenderingSystem::render(UINode* _Node, int& _Depth)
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

// UIMaintananceSystem
UIMaintananceSystem::UIMaintananceSystem(){}
UIMaintananceSystem::~UIMaintananceSystem(){}

void UIMaintananceSystem::execute()
{
    // clear cache
    if(Frenchie::Application::App::wants_clear_cache())
        controller()->clear_cache();

    // load state
    if(!m_Configuration.empty())
    {
        controller()->foreach_node([this](UINode* _Node){_Node->load();});
        m_Configuration.clear();
    }

    // save state
    if(Frenchie::Application::App::is_closed())
    {
        m_Configuration.clear();
        controller()->foreach_node([this](UINode* _Node){_Node->save();});
    }

    // save cache
    controller()->foreach_node([this](UINode* _Node)
    {
        if(_Node->Events == UINodeEvents_None)
            _Node->Cache = _Node->State;
        _Node->restore();
    });

    reset();
}

UIConfiguration& UIMaintananceSystem::get_config() const
{
    return m_Configuration;
}

std::u32string UIMaintananceSystem::get_configuration_file_path() const
{
    return m_ConfigurationFilePath;
}

void UIMaintananceSystem::reset()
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

bool UIMaintananceSystem::has_normal_style() const
{
    return m_NormalStyle.has_value();
}

bool UIMaintananceSystem::has_hovered_style() const
{
    return m_HoveredStyle.has_value();
}

bool UIMaintananceSystem::has_pressed_style() const
{
    return m_PressedStyle.has_value();
}

void UIMaintananceSystem::set_configuration_file_path(const std::u32string& _Path)
{
    m_ConfigurationFilePath = _Path;
}

void UIMaintananceSystem::set_normal_style(const UIStyle& _Style)
{
    m_NormalStyle = _Style;
}

void UIMaintananceSystem::set_hovered_style(const UIStyle& _Style)
{
    m_HoveredStyle = _Style;
}

void UIMaintananceSystem::set_pressed_style(const UIStyle& _Style)
{
    m_PressedStyle = _Style;
}

void UIMaintananceSystem::set_indent(const int _Indent)
{
    m_Indent = _Indent;
}

void UIMaintananceSystem::set_order(const int _Order)
{
    m_Order = _Order;
}

void UIMaintananceSystem::set_line(const int _Line)
{
    m_Line = _Line;
}

void UIMaintananceSystem::set_position(const gs_vec2f& _Position)
{
    m_Position = _Position;
}

void UIMaintananceSystem::set_width(const float _Width)
{
    m_Width = _Width;
}

void UIMaintananceSystem::set_height(const float _Height)
{
    m_Height = _Height;
}

void UIMaintananceSystem::set_minimum_width(const float _Width)
{
    m_MinimumWidth = _Width;
}

void UIMaintananceSystem::set_minimum_height(const float _Height)
{
    m_MinimumHeight = _Height;
}

void UIMaintananceSystem::set_minimum_size(const gs_vec2f& _Size)
{
    m_MinimumWidth  = _Size.x;
    m_MinimumHeight = _Size.y;
}

void UIMaintananceSystem::set_maximum_width(const float _Width)
{
    m_MaximumWidth = _Width;
}

void UIMaintananceSystem::set_maximum_height(const float _Height)
{
    m_MaximumHeight = _Height;
}

void UIMaintananceSystem::set_maximum_size(const gs_vec2f& _Size)
{
    m_MaximumWidth  = _Size.x;
    m_MaximumHeight = _Size.y;
}

void UIMaintananceSystem::set_content_margin(const gs_vec4f& _Margin)
{
    m_ContentMargin = _Margin;
}

void UIMaintananceSystem::set_content_padding(const gs_vec4f& _Padding)
{
    m_ContentPadding = _Padding;
}

void UIMaintananceSystem::submit_to_rendering_node()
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

void UIMaintananceSystem::submit_to_rendered_node()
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