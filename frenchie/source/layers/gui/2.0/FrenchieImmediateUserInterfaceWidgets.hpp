#pragma once

#include <FrenchieImmediateUserInterfaceLayer2.hpp>

// STL
#include <functional>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            enum UIInputStringSettings_ : int
            {
                UIInputStringSettings_NoInput           = 1 << 0,
                UIInputStringSettings_Password          = 1 << 1,
                UIInputStringSettings_NoSelection       = 1 << 2,
                UIInputStringSettings_NoClipBoard       = 1 << 3,
                UIInputStringSettings_ReturnTrueOnEdit  = 1 << 4,
                UIInputStringSettings_StopEditOnEscape  = 1 << 5,
                UIInputStringSettings_ReturnTrueOnEnter = 1 << 6,

                UIInputStringSettings_Defaults          =
                      UIInputStringSettings_ReturnTrueOnEnter
                    | UIInputStringSettings_StopEditOnEscape
            };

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
                bool                Clicked{false};
                std::pair<int, int> Label;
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
                static bool  create(std::string_view _ID, std::pair<int, int> _Label);
                bool                Clicked{false};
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

            // API
            void label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount);

            bool push_button  (const std::string_view _ID, const std::string& _Label = "Button");
            bool menu_button  (const std::string_view _ID, const std::string& _Label = "Button");
            bool check_box    (const std::string_view _ID, bool* _Checked);
            bool radio_button (const std::string_view _ID, bool* _Checked);
            bool slider_button(const std::string_view _ID, bool* _Checked);

            template<typename Type>
            void progressbar_default (std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void progressbar_circular(std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void input_scalar_slider(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);

            bool input_string_mutiline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_Defaults,
                bool                 (*_Filter)(const unsigned int) = nullptr);
            
            bool input_string_singleline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_Defaults,
                bool                 (*_Filter)(const unsigned int) = nullptr);

            template<typename Type>
            void input_scalar(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);
        }
    }
}