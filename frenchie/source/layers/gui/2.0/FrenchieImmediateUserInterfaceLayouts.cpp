#include <FrenchieImmediateUserInterfaceLayouts.hpp>
#include <FrenchieImmediateUserInterfaceWidgets.hpp>

using namespace Frenchie::Application;
using namespace Frenchie::Application::GUI;

// UIPanel
UIPanel::UIPanel(std::string_view _ID) : UINode(_ID){}
UIPanel::~UIPanel(){}

void UIPanel::measure()
{
    // measure self
    UINode::measure();

    Padding = gs_clamp(Padding, compute_default_padding(get_maximum_border_width()), gs_vec4f(gs_huge<float>()));
    Margin  = gs_clamp(Margin, compute_default_margin(get_maximum_border_width(), get_maximum_border_radius()), gs_vec4f(gs_huge<float>()));

    ContentBox = gs_2d_boxf(
        ContentBox.Min - gs_vec2f(Margin.x, Margin.y),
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
    // layout self
    State.BoundingBox = gs_2d_boxf(
        State.BoundingBox.Min,
        State.BoundingBox.Min + gs_clamp(State.BoundingBox.size(), MinimumSize, MaximumSize));

    // layout scrollbars
    UIStyle style       = render_request_node_style(this);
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
    layout_nodes_as_scroll_area(
        this,
        State.BoundingBox,
        gs_vec2f(-HorizontalScroll.get_slider_position(), -VerticalScroll.get_slider_position()),
        Padding,
        Margin);
}

void UIScrollArea::gizmos ()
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

// UIPopup
UIPopup::UIPopup(std::string_view _ID) : UIScrollArea(_ID){}
UIPopup::~UIPopup(){}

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

//
bool Frenchie::Application::GUI::begin_panel(const std::string_view _ID, const int _Settings)
{
    render_setup_layout_style();
    return controller()->begin_node<UIPanel>(_ID, _Settings);
}

void Frenchie::Application::GUI::end_panel()
{
    controller()->end_node<UIPanel>();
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

bool Frenchie::Application::GUI::begin_menu(const std::string_view _ID)
{
    if(controller()->rendering_stack_top())
    {
        UIPopup* popup = controller()->rendering_stack_top<UIPopup>();

        menu_button(std::string(_ID).append("/Button"), std::string(_ID));

        gs_2d_boxf box = current_bounding_box(controller()->rendered_stack_top());

        next_position(
            popup ?
                gs_vec2f(box.Min.x + box.width(), box.Min.y) :
                    gs_vec2f(box.Min.x + box.width(), box.Max.y));        

        bool gone = false;

        for(UINode* scope = controller()->rendering_stack_top(); scope != nullptr; scope = scope->get_scope())
        {
            if(auto menu = dynamic_cast<UIPopup*>(scope); menu != nullptr && !menu->Shown)
                gone = true;
        }

        if(begin_popup(
            _ID,
              is_current_node_mouse_hovered(controller()->rendered_stack_top()),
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