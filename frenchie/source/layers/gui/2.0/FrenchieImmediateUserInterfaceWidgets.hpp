#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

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

            enum UIInputScalarSettings_ : int
            {
                UIInputScalarSettings_NoInput           = UIInputStringSettings_NoInput,
                UIInputScalarSettings_ReturnTrueOnEdit  = UIInputStringSettings_ReturnTrueOnEdit,
                UIInputScalarSettings_ReturnTrueOnEnter = UIInputStringSettings_ReturnTrueOnEnter,

                UIInputScalarSettings_Defaults          = UIInputScalarSettings_ReturnTrueOnEnter
            };

            void label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount = gs_huge<int>());

            void image(const std::string_view _ID, const gs_color _Color, const ApplicationRenderingBackendTexture& _Texture = ApplicationRenderingBackendTexture());

            bool push_button(const std::string_view _ID, const std::string& _Label = "Button");
            bool menu_action(const std::string_view _ID, const std::string& _Label = "Button");
            bool combobox_action(const std::string_view _ID, const std::string& _Label = "Button");
            bool check_box(const std::string_view _ID, bool* _Checked);
            bool radio_button (const std::string_view _ID, bool* _Checked);
            bool slider_button(const std::string_view _ID, bool* _Checked);

            template<typename Type>
            void progressbar_default (std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void progressbar_circular(std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void input_scalar_slider(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);

            bool input_string_multiline(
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
            bool input_scalar(
                std::string_view _ID,
                Type*            _Input,
                const Type       _Min = (Type)0,
                const Type       _Max = (Type)65535,
                const int        _Delta = 1,
                const int        _Settings = UIInputScalarSettings_Defaults);

            void input_color(std::string_view _ID, gs_color* _Input);
        }
    }
}