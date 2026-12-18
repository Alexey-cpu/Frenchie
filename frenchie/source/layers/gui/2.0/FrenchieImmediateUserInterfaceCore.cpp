#include <FrenchieImmediateUserInterfaceCore.hpp>
#include <FrenchieImmediateUserInterfaceHelpers.hpp>
#include <FrenchieImmediateUserInterfaceSystems.hpp>

// STL
#include <optional>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            class UIWorkspace : public UINode
            {
            public:
                UIWorkspace(std::string_view _ID) : UINode(_ID){}
                virtual ~UIWorkspace(){}
                
                virtual void measure() override
                {
                    MinimumSize       = controller()->renderer()->current_viewport().size();
                    MaximumSize       = MinimumSize;
                    State.BoundingBox = controller()->renderer()->current_viewport();

                    UINode::measure();
                }

                virtual void layout() override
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

                virtual void render() override
                {
                    auto style = render_request_node_style(this);

                    // border
                    controller()->renderer()->push_rectangle_filled(
                        State.BoundingBox.Min,
                        State.BoundingBox.Max,
                        style.Border.color(),
                        controller()->renderer()->calculate_transform_matrix((float)depth()));

                    // fill
                    controller()->renderer()->push_rectangle_filled(
                        State.BoundingBox.Min + style.Border.width(),
                        State.BoundingBox.Max - style.Border.width(),
                        style.Background.color(),
                        controller()->renderer()->calculate_transform_matrix((float)depth()),
                        0.f,
                        style.Background.texture());
                }
            };
        }
    }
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

void UINode::save(){}

void UINode::load(){}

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
    return Order;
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
    Order = _Order;
}

// UIController
UIController::UIController() : Frenchie::Application::Layer("Frenchie::Application::UserInterface::UIController"){}
UIController::~UIController(){}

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

    render_setup_layout_style();
    next_rendering_order(UINodeRenderingOrder_Back);
    begin_node<UIWorkspace>(next_id("Workpspace"), UINodeSettings_VerticalAlignment_Top | UINodeSettings_HorizontalAlignment_Left);
}

void UIController::frame_input()
{
    if(controller()->rendering_stack_top<UIWorkspace>())
        end_node<UIWorkspace>();

    GS_ASSERT(m_Stack.empty());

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

UISkin& UIController::skin() const
{
    return m_Skin;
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

bool UIController::awake()
{
    push_system<UILayoutSystem>();
    push_system<UIRenderingSystem>();
    push_system<UIEventsSystem>();
    push_system<UIMaintananceSystem>();

    // read config file
    if(auto system = find_system<UIMaintananceSystem>(); system != nullptr)
        system->get_config().read(system->get_configuration_file_path());

    return true;
}

void UIController::quit()
{
    // save config file
    if(auto system = find_system<UIMaintananceSystem>(); system != nullptr)
        system->get_config().write(system->get_configuration_file_path());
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