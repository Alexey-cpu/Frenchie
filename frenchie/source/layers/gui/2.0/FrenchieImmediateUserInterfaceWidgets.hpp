/** @file FrenchieImmediateUserInterfaceWidgets.hpp
 *  @brief Immediate-mode API for common GUI widgets.
 */
#pragma once

#include <FrenchieImmediateUserInterfaceCore.hpp>

/*! \defgroup <ApplicationLayers> (Application layers)
*  @brief The module contains main application layers.
    @{
*/

/*! @} */

/*! \defgroup <ApplicationImmediateModeUserInterfaceV2> (Application immediate mode user interface version 2)
* @ingroup ApplicationLayers
* @brief The module provides classes and utilities for creating UI in immediate mode.
    @{
*/

/*! @} */

namespace Frenchie
{
    namespace Application
    {
        namespace GUI
        {
            /*! \defgroup <ApplicationImmediateModeUserInterfaceWidgets> (Immediate mode user interface widgets)
            *  @ingroup ApplicationImmediateModeUserInterfaceV2
            *  @brief Immediate-mode API for common GUI widgets.
            *  @{
            */

            /** Options controlling text input behavior. */
            enum UIInputStringSettings_ : int
            {
                /** Prevents editing the input. */
                UIInputStringSettings_NoInput           = 1 << 0,
                /** Masks entered characters as a password. */
                UIInputStringSettings_Password          = 1 << 1,
                /** Disables text selection. */
                UIInputStringSettings_NoSelection       = 1 << 2,
                /** Disables clipboard operations. */
                UIInputStringSettings_NoClipBoard       = 1 << 3,
                /** Reports a change while editing. */
                UIInputStringSettings_ReturnTrueOnEdit  = 1 << 4,
                /** Ends editing when Escape is pressed. */
                UIInputStringSettings_StopEditOnEscape  = 1 << 5,
                /** Reports a change when Enter is pressed. */
                UIInputStringSettings_ReturnTrueOnEnter = 1 << 6,
            };

            /** Options controlling scalar input behavior. */
            enum UIInputScalarSettings_ : int
            {
                /** Prevents editing the input. */
                UIInputScalarSettings_NoInput           = UIInputStringSettings_NoInput,
                /** Reports a change while editing. */
                UIInputScalarSettings_ReturnTrueOnEdit  = UIInputStringSettings_ReturnTrueOnEdit,
                /** Reports a change when Enter is pressed. */
                UIInputScalarSettings_ReturnTrueOnEnter = UIInputStringSettings_ReturnTrueOnEnter,

                /** Default scalar-input behavior: report on Enter. */
                UIInputScalarSettings_Defaults          = UIInputScalarSettings_ReturnTrueOnEnter
            };

            /** Adds a text label identified by @p _ID.
             *  @param _ID Stable widget identifier.
             *  @param _Text Text to display.
             *  @param _MaximumSymbolsCount Maximum number of displayed symbols.
             */
            void label(const std::string_view _ID, const std::string& _Text, const int _MaximumSymbolsCount = gs_huge<int>());

            /** Adds a colored image widget with an optional texture.
             *  @param _ID Stable widget identifier.
             *  @param _Color Tint color.
             *  @param _Texture Texture to display; empty by default.
             */
            void image(const std::string_view _ID, const gs_color _Color, const ApplicationRenderingBackendTexture& _Texture = ApplicationRenderingBackendTexture());

            /** Adds a push button. @return `true` when activated. */
            bool push_button(const std::string_view _ID, const std::string& _Label = "Button");
            /** Adds a menu action. @return `true` when activated. */
            bool menu_action(const std::string_view _ID, const std::string& _Label = "Button");
            /** Adds a combobox action. @return `true` when activated. */
            bool combobox_action(const std::string_view _ID, const std::string& _Label = "Button");
            /** Adds a checkbox bound to @p _Checked.
             *  @return `true` when the checkbox value changes.
             */
            bool check_box(const std::string_view _ID, bool* _Checked);
            /** Adds a radio button bound to @p _Checked.
             *  @return `true` when the control is activated.
             */
            bool radio_button (const std::string_view _ID, bool* _Checked);
            /** Adds a toggle-style slider button bound to @p _Checked.
             *  @return `true` when the value changes.
             */
            bool slider_button(const std::string_view _ID, bool* _Checked);

            /** Displays a non-interactive linear progress indicator.
             *  @param _ID Stable widget identifier.
             *  @param _Input Current progress value.
             *  @param _Min Lower bound of the progress range.
             *  @param _Max Upper bound of the progress range.
             */
            template<typename Type>
            void progressbar_default (std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            /** Displays a non-interactive circular progress indicator.
             *  @param _ID Stable widget identifier.
             *  @param _Input Current progress value.
             *  @param _Min Lower bound of the progress range.
             *  @param _Max Upper bound of the progress range.
             */
            template<typename Type>
            void progressbar_circular(std::string_view _ID, Type _Input, const Type _Min, const Type _Max);

            /** Adds a scalar input controlled by a slider.
             *  @param _ID Stable widget identifier.
             *  @param _Input Pointer to the value to edit.
             *  @param _Min Minimum allowed value.
             *  @param _Max Maximum allowed value.
             *  @param _Delta Slider step.
             */
            template<typename Type>
            bool input_scalar_slider(
                std::string_view                                    _ID,
                Type*                                               _Input,
                const Type                                          _Min      = (Type)0,
                const Type                                          _Max      = (Type)65535,
                const int                                           _Delta    = 1,
                const std::optional<std::pair<gs_color, gs_color>>& _Gradient = std::optional<std::pair<gs_color, gs_color>>());

            /** Adds a multiline text input.
             *  @param _ID Stable widget identifier.
             *  @param _Input Pointer to the string to edit.
             *  @param _Settings Bitwise combination of UIInputStringSettings_ values.
             *  @param _Filter Optional predicate deciding whether a character is accepted.
             *  @return Whether the configured input action was reported.
             */
            bool input_string_multiline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_StopEditOnEscape,
                bool                 (*_Filter)(const unsigned int) = nullptr);
            
            /** Adds a single-line text input.
             *  @param _ID Stable widget identifier.
             *  @param _Input Pointer to the string to edit.
             *  @param _Settings Bitwise combination of UIInputStringSettings_ values.
             *  @param _Filter Optional predicate deciding whether a character is accepted.
             *  @return Whether the configured input action was reported.
             */
            bool input_string_singleline(
                const std::string_view _ID,
                std::string*           _Input,
                const int              _Settings = UIInputStringSettings_ReturnTrueOnEnter | UIInputStringSettings_StopEditOnEscape,
                bool                 (*_Filter)(const unsigned int) = nullptr);

            /** Adds an editable scalar input.
             *  @param _ID Stable widget identifier.
             *  @param _Input Pointer to the value to edit.
             *  @param _Min Minimum allowed value.
             *  @param _Max Maximum allowed value.
             *  @param _Delta Input step.
             *  @param _Settings Bitwise combination of UIInputScalarSettings_ values.
             *  @return Whether the configured input action was reported.
             */
            template<typename Type>
            bool input_scalar(
                std::string_view  _ID,
                Type*             _Input,
                const Type        _Min      = (Type)0,
                const Type        _Max      = (Type)65535,
                const int         _Delta    = 1,
                const int         _Settings = UIInputScalarSettings_Defaults);

            /** Adds a color input bound to @p _Input. */
            void input_color(std::string_view _ID, gs_color* _Input);

            /** Adds RGBA color picker bound to @p _Input. */
            void color_picker_rgba(std::string_view _ID, gs_color* _Input);

            /** Adds HSVA color picker bound to @p _Input. */
            void color_picker_hsva(std::string_view _ID, gs_color* _Input);

            /*! @} */
        }
    }
}