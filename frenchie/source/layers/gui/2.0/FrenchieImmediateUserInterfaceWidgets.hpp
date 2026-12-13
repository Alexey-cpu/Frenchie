#pragma once

#include <FrenchieImmediateUserInterfaceLayer2.hpp>

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            void label(
                const std::string_view _ID,
                const std::string&     _Text           = "Default text",
                const int              _MaximumSymbols = gs_huge<int>());
            
            bool push_button  (const std::string_view _ID, const std::string& _Label = "Button");

            bool check_box    (const std::string_view _ID, bool* _Checked);
            bool radio_button (const std::string_view _ID, bool* _Checked);
            bool slider_button(const std::string_view _ID, bool* _Checked);

            template<typename Type>
            void progressbar_default (std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void progressbar_circular(std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            template<typename Type>
            void input_scalar_slider(std::string_view _ID, Type* _Input, const Type _Min = (Type)0, const Type _Max = (Type)65535, const int _Delta = 1);
        }
    }
}