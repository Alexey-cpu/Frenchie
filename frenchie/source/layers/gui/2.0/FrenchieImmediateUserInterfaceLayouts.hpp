#pragma once

#include <FrenchieImmediateUserInterfaceLayer2.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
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

                // nested types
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

            // UIPopup
            class UIPopup : public UIScrollArea
            {
            public:
                UIPopup(std::string_view _ID);
                virtual ~UIPopup();
                virtual void layout() override;
                bool Shown{false};
            };

            // layouts
            bool begin_panel(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_panel();

            bool begin_scroll_area(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_scroll_area();

            bool begin_vertical_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_vertical_stack();

            bool begin_horizontal_stack(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_horizontal_stack();

            bool begin_grid(const std::string_view _ID, const int _Settings = UINodeSettings_Defaults);
            void end_grid();

            bool begin_grid_place(const int _Row, const int _Column, const int _Settings = UINodeSettings_Defaults);
            void end_grid_place();

            bool begin_popup(const std::string_view _ID, bool _Show, bool _Hide, const int _Settings = UINodeSettings_Defaults);
            void end_popup();

            bool begin_menu(const std::string_view _ID);
            void end_menu();
        }
    }
}