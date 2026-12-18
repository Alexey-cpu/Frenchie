/** @file FrenchieImmediateUserInterfaceCore.hpp
 *  @brief Core types and controller for the immediate-mode GUI system.
 */
#pragma once

// Application
#include <FrenchieApplication.hpp>
#include <FrenchieRenderingQueue2DLayer.hpp>

// STL
#include <algorithm>
#include <iostream>
#include <memory>
#include <map>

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
            /*! \defgroup <ApplicationImmediateModeUserInterfaceCore> (Immediate mode user interface core)
            *  @ingroup ApplicationImmediateModeUserInterfaceV2
            *  @brief Core types and controller for the immediate-mode GUI system.
            *  @{
            */

            class UINode;
            class UISystem;
            class UIController;

            /** Bit flags configuring a UI node's interaction, alignment, and sizing. */
            enum UINodeSettings_ : int
            {
                /** No optional node behavior. */
                UINodeSettings_None                        = 0,
                /** Allows the node to be moved. */
                UINodeSettings_Movable                     = 1 << 0,
                /** Allows the node to be resized. */
                UINodeSettings_Resizable                   = 1 << 1,
                /** Keeps the node outside the ordinary parent-child rendering relation. */
                UINodeSettings_Singletone                  = 1 << 2,
                /** Allows the node to be selected. */
                UINodeSettings_Selectable                  = 1 << 3,

                /** Enables scrolling with the mouse wheel. */
                UINodeSettings_ScrollableByWheel           = 1 << 4,
                /** Enables scrolling with arrow keys. */
                UINodeSettings_ScrollableByArrows          = 1 << 5,

                /** Aligns content to the left. */
                UINodeSettings_HorizontalAlignment_Left    = 1 << 6,
                /** Centers content horizontally. */
                UINodeSettings_HorizontalAlignment_Center  = 1 << 7,
                /** Aligns content to the right. */
                UINodeSettings_HorizontalAlignment_Right   = 1 << 8,
                /** Aligns content to the top. */
                UINodeSettings_VerticalAlignment_Top       = 1 << 9,
                /** Centers content vertically. */
                UINodeSettings_VerticalAlignment_Center    = 1 << 10,
                /** Aligns content to the bottom. */
                UINodeSettings_VerticalAlignment_Bottom    = 1 << 11,

                /** Resizes the node to fit its content horizontally. */
                UINodeSettings_ResizeToContentHorizontally = 1 << 12,
                /** Resizes the node to fit its content vertically. */
                UINodeSettings_ResizeToContentVertically   = 1 << 13,

                /** Selects the node on a double-click. */
                UINodeSettings_SelectOnDoubleClick         = 1 << 14,

                UINodeSettings_EnableNullMarginsAndPaddings = 1 << 15,
                
                /** Default node behavior and alignment settings. */
                UINodeSettings_Defaults                    =
                  UINodeSettings_Movable
                | UINodeSettings_Resizable
                | UINodeSettings_ScrollableByWheel
                | UINodeSettings_HorizontalAlignment_Center
                | UINodeSettings_VerticalAlignment_Center
            };

            /** Rendering layers ordered from back to front. */
            enum UINodeRenderingOrder_ : int
            {
                /** Render behind ordinary nodes. */
                UINodeRenderingOrder_Back,
                /** Render in the main layer. */
                UINodeRenderingOrder_Main,
                /** Render above the main layer when focused. */
                UINodeRenderingOrder_Focus,
                /** Render in the modal layer. */
                UINodeRenderingOrder_Modal,
                /** Render above other layers as a popup. */
                UINodeRenderingOrder_Popup
            };

            /** Bit flags describing movement, resize, and other node events. */
            enum UINodeEvents_ : int
            {
                /** No events. */
                UINodeEvents_None               = 0,
                /** Node was moved. */
                UINodeEvents_Moved              = 1 << 0,
                /** Node was resized along its top edge. */
                UINodeEvents_ResizedTop         = 1 << 1,
                /** Node was resized along its left edge. */
                UINodeEvents_ResizedLeft        = 1 << 2,
                /** Node was resized along its right edge. */
                UINodeEvents_ResizedRight       = 1 << 3,
                /** Node was resized along its bottom edge. */
                UINodeEvents_ResizedBottom      = 1 << 4,
                /** Node was resized at its top-left corner. */
                UINodeEvents_ResizedTopLeft     = 1 << 5,
                /** Node was resized at its top-right corner. */
                UINodeEvents_ResizedTopRight    = 1 << 6,
                /** Node was resized at its bottom-left corner. */
                UINodeEvents_ResizedBottomLeft  = 1 << 7,
                /** Node was resized at its bottom-right corner. */
                UINodeEvents_ResizedBottomRight = 1 << 8,
                /** Other node event. */
                UINodeEvents_Other              = 1 << 9,
            };

            /** Hover state of a node. */
            enum UINodeHover_ : int
            {
                /** Node is not hovered. */
                UINodeHover_None    = 0,
                /** Node is hovered. */
                UINodeHover_Hovered = 1
            };

            /** Color slots used by the default GUI skin. */
            enum UISkinColors_ : int
            {
                /** First color slot. */
                UISkinColors_Begin,

                // text/labels
                /** Label and text color. */
                UISkinColors_Text = UISkinColors_Begin,

                /** Color used to draw interaction gizmos. */
                UISkinColors_Gizmos,

                // layouts
                /** Border color for layout containers. */
                UISkinColors_LayoutsBorder,
                /** Background color for layout containers. */
                UISkinColors_LayoutsBackground,

                // buttons
                /** Button border color. */
                UISkinColors_ButtonsBorder,
                /** Default button background color. */
                UISkinColors_ButtonsBackgroundDefault,
                /** Hovered button background color. */
                UISkinColors_ButtonsBackgroundHovered,
                /** Pressed button background color. */
                UISkinColors_ButtonsBackgroundPressed,

                // progress bars
                /** Progress indicator border color. */
                UISkinColors_ProgressBarsBorder,
                /** Default progress indicator background color. */
                UISkinColors_ProgressBarsBackgroundDefault,
                /** Hovered progress indicator background color. */
                UISkinColors_ProgressBarsBackgroundHovered,
                /** Pressed progress indicator background color. */
                UISkinColors_ProgressBarsBackgroundPressed,

                // controlls
                /** Control border color. */
                UISkinColors_ControllsBorder,
                /** Default control background color. */
                UISkinColors_ControllsBackgroundDefault,
                /** Selected control background color. */
                UISkinColors_ControllsBackgroundSelected,

                /** One past the final color slot. */
                UISkinColors_End
            };

            // nested types
            class UIConfiguration final
            {
            public:
                UIConfiguration(){}
                ~UIConfiguration(){}

                // getters
                template<typename Type> Type get(const std::string& _Section, const std::string& _Name);

                template<> std::string get<std::string>(const std::string& _Section, const std::string& _Name)
                {
                    return m_Configuration[_Section][_Name];
                }

                template<> int get<int>(const std::string& _Section, const std::string& _Name)
                {
                    return Frenchie::Core::String::from_string<int>(m_Configuration[_Section][_Name]);
                }

                template<> float get<float>(const std::string& _Section, const std::string& _Name)
                {
                    return Frenchie::Core::String::from_string<float>(m_Configuration[_Section][_Name]);
                }

                template<> double get<double>(const std::string& _Section, const std::string& _Name)
                {
                    return Frenchie::Core::String::from_string<double>(m_Configuration[_Section][_Name]);
                }

                template<> bool get<bool>(const std::string& _Section, const std::string& _Name)
                {
                    return Frenchie::Core::String::from_string<bool>(m_Configuration[_Section][_Name]);
                }

                template<> gs_color get<gs_color>(const std::string& _Section, const std::string& _Name)
                {
                    return Frenchie::Core::String::from_string<gs_color>(m_Configuration[_Section][_Name]);
                }

                template<> gs_vec2f get<gs_vec2f>(const std::string& _Section, const std::string& _Name)
                {
                    auto& _File = m_Configuration[_Section][_Name];

                    if(_File.empty())
                        return gs_vec2f(0.f, 0.f);

                    gs_vec2f vector;

                    char* begin = &_File[0];
                    char* end   = begin;

                    for (; *end != ',' && *end != '\0'; end++);
                    vector.x = Frenchie::Core::String::from_string<float>(std::string_view(begin, (size_t)(end - begin)));

                    if(*end == '\n' || *end == '\0')
                        return vector;

                    begin = ++end;
                    for (;*end != '\0'; end++);

                    vector.y = Frenchie::Core::String::from_string<float>(std::string_view(begin, (size_t)(end - begin)));

                    return vector;
                }

                // setters
                template<typename Type> void set(const std::string& _Section, const std::string& _Name, const Type& _Value);

                template<> void set<std::string>(const std::string& _Section, const std::string& _Name, const std::string& _Value)
                {
                    m_Configuration[_Section][_Name] = _Value;
                }

                template<> void set<int>(const std::string& _Section, const std::string& _Name, const int& _Value)
                {
                    m_Configuration[_Section][_Name] = Frenchie::Core::String::to_string<int>(_Value);
                }

                template<> void set<float>(const std::string& _Section, const std::string& _Name, const float& _Value)
                {
                    m_Configuration[_Section][_Name] = Frenchie::Core::String::to_string<float>(_Value);
                }

                template<> void set<double>(const std::string& _Section, const std::string& _Name, const double& _Value)
                {
                    m_Configuration[_Section][_Name] = Frenchie::Core::String::to_string<double>(_Value);
                }

                template<> void set<bool>(const std::string& _Section, const std::string& _Name, const bool& _Value)
                {
                    m_Configuration[_Section][_Name] = Frenchie::Core::String::to_string<bool>(_Value);
                }

                template<> void set<gs_color>(const std::string& _Section, const std::string& _Name, const gs_color& _Value)
                {
                    m_Configuration[_Section][_Name] = Frenchie::Core::String::to_string<gs_color>(_Value);
                }

                template<> void set<gs_vec2f>(const std::string& _Section, const std::string& _Name, const gs_vec2f& _Value)
                {
                    m_Configuration[_Section][_Name] =
                        std::string(Frenchie::Core::String::to_string<double>(_Value.x))
                        .append(",")
                        .append(Frenchie::Core::String::to_string<double>(_Value.y));
                }

                // API
                bool contains(const std::string& _Section, const std::string& _Name) const
                {
                    auto iterator = m_Configuration.find(_Section);
                    return iterator != m_Configuration.end() && iterator->second.find(_Name) != iterator->second.end();
                }

                bool empty() const
                {
                    return m_Configuration.empty();
                }

                void clear()
                {
                    m_Configuration.clear();
                }

                bool read(const std::u32string& _Path)
                {
                    m_Configuration.clear();

                    // open file
                    std::shared_ptr<FILE> file = std::shared_ptr<FILE>(
                        std::fopen(
                            Frenchie::Core::String::convert_utf32_to_utf8(_Path).c_str(),
                            Frenchie::Core::String::convert_utf32_to_utf8(U"rb").c_str()),
                        [](FILE* _File)
                        {
                            if(_File)
                                fclose(_File);
                        }
                    );
                    
                    if(file == nullptr)
                        return false;

                    // determine file size
                    fseek(file.get(), 0, SEEK_END);
                    long fileSize = ftell(file.get());
                    rewind(file.get()); // Go back to the beginning
                    if (fileSize <= 0)
                        return false;

                    // allocate memory for the content (+1 for null terminator)
                    auto fileBuffer = std::shared_ptr<char>(
                        (char*)malloc(fileSize + 1),
                        [](char* _Buffer)
                        {
                            if(_Buffer)
                                free(_Buffer);
                        }
                    );

                    if (!fileBuffer)
                        return false;

                    // Read the entire file into string buffer
                    size_t bytes_read = fread(fileBuffer.get(), 1, fileSize, file.get());
                    if (bytes_read != fileSize)
                        return false;

                    // add the null terminator to make it a valid C string
                    fileBuffer.get()[fileSize] = '\0';

                    // read file contents
                    char* buffer = fileBuffer.get();
                    std::string currentSection;
                    decltype(m_Configuration) parsedConfig;

                    auto is_empty_symbol = [](const char& _Symbol)->bool
                    {
                        return _Symbol == '\t' ||
                                _Symbol == '\n' ||
                                _Symbol == '\0' ||
                                _Symbol == '\r' ||
                                _Symbol == ' ';
                    };

                    for (int i = 0; i < fileSize; ++i)
                    {
                        if(is_empty_symbol(buffer[i])) continue;

                        // parse current section name
                        if(buffer[i] == '[')
                        {
                            currentSection.clear();

                            int sectionStart  = i;
                            int sectionEnd    = i;
                            int nameStart     = i;
                            int nameEnd       = i;
                            int quotesCount   = 0;
                            int bracketsCount = 0;
                            
                            while (sectionEnd < fileSize)
                            {
                                if(buffer[sectionEnd] == '"')
                                    ++quotesCount;

                                if(!(quotesCount % 2))
                                {
                                    if(buffer[sectionEnd] == '[')
                                    {
                                        nameStart = sectionEnd + 1;
                                        ++bracketsCount;
                                    }

                                    if(buffer[sectionEnd] == ']')
                                    {
                                        nameEnd = sectionEnd;
                                        --bracketsCount;
                                    }
                                }

                                if(buffer[sectionEnd] == '\\') ++sectionEnd;
                                ++sectionEnd;

                                if(sectionEnd < fileSize && buffer[sectionEnd] == '\n' || buffer[sectionEnd] == ';')break;
                            }

                            if(nameStart >= nameEnd || bracketsCount != 0 || (quotesCount % 2))
                                return false;

                            while(sectionEnd > 0 && is_empty_symbol(buffer[sectionEnd - 1]))--sectionEnd;

                            if(sectionStart >= sectionEnd)
                                return false;

                            while (nameStart < fileSize && (buffer[nameStart] == '[' || is_empty_symbol(buffer[nameStart])))++nameStart;
                            while (nameEnd > 0 && is_empty_symbol(buffer[nameEnd-1]))--nameEnd;
                            
                            currentSection = std::string(&buffer[nameStart], nameEnd - nameStart);

                            if(!currentSection.empty() && parsedConfig.find(currentSection) == parsedConfig.end())
                                parsedConfig[currentSection];
                            else
                                return false;

                            i = --sectionEnd;
                            continue;
                        }

                        // parse comment
                        if(buffer[i] == ';')
                        {
                            int commentStart = ++i;
                            int commentEnd   = commentStart;
                            while (commentEnd < fileSize && buffer[commentEnd] != '\n')++commentEnd;
                            i = --commentEnd;
                            continue;
                        }

                        // parse key-value pair
                        {
                            if(currentSection.empty()) return false;

                            // read key value pair sequence
                            int quotesCount       = 0;
                            int equalityCount     = 0;
                            int keyValuePairStart = i;
                            int keyValuePairEnd   = keyValuePairStart;

                            int keyStart = i;
                            int keyEnd   = keyStart;

                            int valueStart = i;
                            int valueEnd   = valueStart;

                            while (keyValuePairEnd < fileSize)
                            {
                                if(buffer[keyValuePairEnd] == '"') ++quotesCount;
                                
                                if(!(quotesCount % 2) && buffer[keyValuePairEnd] == '=')
                                {
                                    keyEnd     = keyValuePairEnd;
                                    valueStart = keyValuePairEnd;
                                    if((++equalityCount) > 1)
                                        return false;
                                }

                                if(buffer[keyValuePairEnd] == '\\')++keyValuePairEnd;
                                ++keyValuePairEnd;

                                valueEnd = keyValuePairEnd;
                                if(keyValuePairEnd < fileSize && !(quotesCount % 2) && (buffer[keyValuePairEnd] == '\n' || buffer[keyValuePairEnd] == ';'))break;
                            }

                            if(equalityCount <= 0 || keyValuePairEnd <= keyValuePairStart || (quotesCount % 2))
                                return false;

                            // parse key
                            while(keyEnd > 0 && is_empty_symbol(buffer[keyEnd-1]))--keyEnd;

                            if(keyEnd <= keyStart)
                                return false;

                            // parse value
                            while (valueStart < fileSize && (buffer[valueStart] == '=' || is_empty_symbol(buffer[valueStart])))++valueStart;
                            while(valueEnd > 0 && is_empty_symbol(buffer[valueEnd-1]))--valueEnd;
                            
                            std::string key   = std::string(&buffer[keyStart], keyEnd - keyStart);
                            std::string value = std::string(&buffer[valueStart], (valueEnd > valueStart ? valueEnd - valueStart : 0));
                            
                            if(parsedConfig[currentSection].find(key) != parsedConfig[currentSection].end())
                                return false;

                            parsedConfig[currentSection][key] = value;
                            i = --keyValuePairEnd;
                        }
                    }
                    
                    m_Configuration = std::move(parsedConfig);

                    return true;
                }

                bool write(const std::u32string& _Path)
                {
                    // open file
                    FILE* file = std::fopen(
                        Frenchie::Core::String::convert_utf32_to_utf8(_Path).c_str(),
                        Frenchie::Core::String::convert_utf32_to_utf8(U"wb").c_str());

                    if(file == nullptr)
                        return false;

                    for(auto& settings : m_Configuration)
                    {
                        fprintf(file, "[%s]\n", settings.first.c_str());

                        for(auto& setting : settings.second)
                        {
                            if(!setting.first.empty() && !setting.second.empty())
                                fprintf(file, "%s=%s\n", setting.first.c_str(), setting.second.c_str());
                        }
                    }

                    fclose(file);

                    return true;
                }

            private:
                std::map<
                    std::string,     // section
                    std::map<
                        std::string, // key
                        std::string  // value
                        >
                        > m_Configuration;
            };

            /** Background color and optional texture for a UI style. */
            struct UIBackgroundStyle final
            {
            public:
                /** Constructs a background style.
                 *  @param _Color Background tint.
                 *  @param _Texture Background texture, empty by default.
                 */
                UIBackgroundStyle(
                    gs_color                           _Color   = gs_color_rgb(128, 128, 128),
                    ApplicationRenderingBackendTexture _Texture = ApplicationRenderingBackendTexture()) :
                    Color(_Color),
                    Texture(_Texture){}
                ~UIBackgroundStyle(){}
                /** Returns the background color. */
                gs_color                           color()   const{ return Color;   }
                /** Returns the background texture. */
                ApplicationRenderingBackendTexture texture() const{ return Texture; }

            private:
                gs_color                           Color   {gs_color_rgb(128, 128, 128)};
                ApplicationRenderingBackendTexture Texture {ApplicationRenderingBackendTexture()};
            };

            /** Border width, corner radius, and color for a UI style. */
            struct UIBorderStyle final
            {
                /** Constructs a border style.
                 *  @param _Width Border width.
                 *  @param _Radius Corner radius.
                 *  @param _Color Border color.
                 */
                UIBorderStyle(
                    float    _Width  = 4.f,
                    float    _Radius = 16.f,
                    gs_color _Color  = gs_color_rgb(32, 32, 32)) :
                        Width (_Width),
                        Radius(_Radius),
                        Color (_Color){}
                ~UIBorderStyle(){}

                /** Returns the border width. */
                float    width () const { return Width; }
                /** Returns the corner radius. */
                float    radius() const { return Radius;}
                /** Returns the border color. */
                gs_color color () const { return Color; };

            private:
                float    Width {8.f};
                float    Radius{0.f};
                gs_color Color {gs_color_rgb(32, 32, 32)};
            };

            /** Font color, size, and rendering font for a UI style. */
            struct UIFontStyle final
            {
            public:
                /** Constructs a font style.
                 *  @param _Color Text color.
                 *  @param _Size Font size.
                 *  @param _Font Font resource; the default font is used when empty.
                 */
                UIFontStyle(
                    gs_color                        _Color = gs_color_rgb(255, 255, 255),
                    float                           _Size  = 24.f,
                    ApplicationRenderingBackendFont _Font  = ApplicationRenderingBackendFont()) :
                    Color(_Color),
                    Size(_Size),
                    Font(_Font){}
                ~UIFontStyle(){}

                /** Returns the text color. */
                gs_color                        color() const { return Color; }
                /** Returns the font size. */
                float                           size()  const { return Size;}
                /** Returns the configured font or the application default font. */
                ApplicationRenderingBackendFont font()  const { return Font.is_null() ? Frenchie::Application::ApplicationRenderingBackend::get_default_font() : Font;}

            private:
                gs_color                        Color {gs_color_rgb(255, 255, 255)};
                float                           Size  {24.f};
                ApplicationRenderingBackendFont Font  {ApplicationRenderingBackendFont()};
            };

            /** Complete visual style for a GUI node. */
            class  UIStyle final
            {
            public:
                /** Background, border, and font components of the style. */
                UIBackgroundStyle Background;
                UIBorderStyle     Border;
                UIFontStyle       Font;

                /** Constructs a style from its component styles. */
                UIStyle(
                    const UIBackgroundStyle& _Background = UIBackgroundStyle(),
                    const UIBorderStyle&     _Border     = UIBorderStyle(),
                    const UIFontStyle&       _Font       = UIFontStyle()) :
                        Background(_Background),
                        Border(_Border),
                        Font(_Font){}
                ~UIStyle(){}
            };

            /** Palette and style presets used by GUI widgets. */
            class  UISkin final
            {
            public:
                /** Creates a skin populated with the default palette. */
                UISkin()
                {
                    Colors.resize(UISkinColors_End);

                    Colors[UISkinColors_Text                         ] = gs_color_rgb(255, 255, 255);

                    Colors[UISkinColors_Gizmos                       ] = gs_color_rgba(32, 32, 255, 128);

                    Colors[UISkinColors_LayoutsBorder                ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_LayoutsBackground            ] = gs_color_rgb(128, 128, 128);

                    Colors[UISkinColors_ButtonsBorder                ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ButtonsBackgroundDefault     ] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ButtonsBackgroundHovered     ] = gs_color_rgb(164, 164, 164);
                    Colors[UISkinColors_ButtonsBackgroundPressed     ] = gs_color_rgb(64, 64, 64);

                    Colors[UISkinColors_ProgressBarsBorder           ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ProgressBarsBackgroundDefault] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ProgressBarsBackgroundHovered] = gs_color_rgb(164, 164, 164);
                    Colors[UISkinColors_ProgressBarsBackgroundPressed] = gs_color_rgb(64, 64, 64);

                    Colors[UISkinColors_ControllsBorder              ] = gs_color_rgb(32, 32, 32);
                    Colors[UISkinColors_ControllsBackgroundDefault   ] = gs_color_rgb(128, 128, 128);
                    Colors[UISkinColors_ControllsBackgroundSelected  ] = gs_color_rgb(164, 164, 164);
                }       

                ~UISkin(){}

                /** Normal, hovered, and pressed styles for a widget category. */
                struct UINodeSkin
                {
                    /** Style used in the normal state. */
                    mutable UIStyle NormalStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(128, 128, 128), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    /** Style used while hovered. */
                    mutable UIStyle HoveredStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(164, 164, 164), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                    
                    /** Style used while pressed. */
                    mutable UIStyle PressedStyle
                    {
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgb(64, 64, 64), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(4.f, 16.f, gs_color_rgb(32, 32, 32)),
                            UIFontStyle(gs_color_rgb(255, 255, 255), 24.f, ApplicationRenderingBackendFont()))
                    };
                };

                /** Builds the three label-state styles from the current skin settings. */
                UINodeSkin labels() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(gs_color_rgba(0, 0, 0, 0), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), gs_color_rgba(0, 0, 0, 0)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                /** Builds the three layout-state styles from the current skin settings. */
                UINodeSkin layouts() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(Colors[UISkinColors_Text], FontHeight, FontRef)),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_LayoutsBackground), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_LayoutsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                /** Builds the three button-state styles from the current skin settings. */
                UINodeSkin buttons() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundHovered), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ButtonsBackgroundPressed), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ButtonsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                /** Builds the three progress-indicator-state styles. */
                UINodeSkin progress_bars() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundHovered), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ProgressBarsBackgroundPressed), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ProgressBarsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }

                /** Builds the three control-state styles. */
                UINodeSkin controlls() const
                {
                    return
                    {
                        // normal
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundDefault), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), Colors[UISkinColors_ControllsBorder]),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),

                        // hovered
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundSelected), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ControllsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font())),
                        
                        // pressed
                        UIStyle(
                            UIBackgroundStyle(color(UISkinColors_ControllsBackgroundSelected), ApplicationRenderingBackendTexture()),
                            UIBorderStyle(border_width(), border_radius(), color(UISkinColors_ControllsBorder)),
                            UIFontStyle(color(UISkinColors_Text), font_height(), font()))
                    };
                }
            
                /** Returns the mutable palette color at the clamped color index. */
                gs_color& color(const int _Color) const
                {
                    return Colors[gs_clamp<int>(_Color, (int)UISkinColors_Begin, (int)UISkinColors_End - 1)];
                }

                /** Returns the clamped border width setting. */
                float& border_width() const
                {
                    return (BorderWidth = gs_clamp(BorderWidth, border_width_minimum(), border_width_maximum()));
                }

                /** Returns the minimum supported border width. */
                float border_width_minimum() const
                {
                    return 1.f;
                }

                /** Returns the maximum supported border width. */
                float border_width_maximum() const
                {
                    return 4.f;
                }

                /** Returns the clamped border-radius setting. */
                float& border_radius() const
                {
                    return (BorderRadius = gs_clamp(BorderRadius, border_radius_minimum(), border_radius_maximum()));
                }

                /** Returns the minimum supported border radius. */
                float border_radius_minimum() const
                {
                    return 16.f;
                }

                /** Returns the maximum supported border radius. */
                float border_radius_maximum() const
                {
                    return 32.f;
                }

                /** Returns the clamped font-height setting. */
                float& font_height() const
                {
                    return (FontHeight = gs_clamp(FontHeight, font_height_minimum(), font_height_maximum()));
                }

                /** Returns the minimum font height supported by the active font. */
                float font_height_minimum() const
                {
                    return font().SizeInPixels * 0.5f;
                }

                /** Returns the maximum font height supported by the active font. */
                float font_height_maximum() const
                {
                    return font().SizeInPixels * 2.f;
                }

                /** Returns the configured font or the application default font. */
                ApplicationRenderingBackendFont font() const
                {
                    return FontRef.is_null() ? Frenchie::Application::ApplicationRenderingBackend::get_default_font() : FontRef;
                }

                /** Returns a human-readable name for a skin color slot. */
                std::string color_name(const int _Color) const
                {
                    switch (_Color)
                    {
                    case UISkinColors_Text:
                        return "Text";
                    case UISkinColors_Gizmos:
                        return "Gizmos";
                    case UISkinColors_LayoutsBorder:
                        return "Layouts border";
                    case UISkinColors_LayoutsBackground:
                        return "Layouts background";
                    case UISkinColors_ButtonsBorder:
                        return "Buttons border";
                    case UISkinColors_ButtonsBackgroundDefault:
                        return "Buttons background default";
                    case UISkinColors_ButtonsBackgroundHovered:
                        return "Buttons background hovered";
                    case UISkinColors_ButtonsBackgroundPressed:
                        return "Buttons background pressed";
                    case UISkinColors_ProgressBarsBorder:
                        return "Progress bars border";
                    case UISkinColors_ProgressBarsBackgroundDefault:
                        return "Progress bars background default";
                    case UISkinColors_ProgressBarsBackgroundHovered:
                        return "Progress bars background hovered";
                    case UISkinColors_ProgressBarsBackgroundPressed:
                        return "Progress bars background pressed";
                    case UISkinColors_ControllsBorder:
                        return "Controlls border";
                    case UISkinColors_ControllsBackgroundDefault:
                        return "Controlls background default";
                    case UISkinColors_ControllsBackgroundSelected:
                        return "Controlls background selected";
                    }

                    return "Unknown color";
                }

            private:
                mutable std::vector<gs_color>           Colors;
                mutable float                           BorderWidth {1.f};
                mutable float                           BorderRadius{16.f};
                mutable float                           FontHeight  {24.f};
                mutable ApplicationRenderingBackendFont FontRef;
            };

            /** Base class representing a persistent GUI node.
             *  Nodes are identified by their ID and reused by the UI controller across
             *  immediate-mode submissions.
             */
            class  UINode
            {
            public:
                /** Geometry and render-depth data associated with a node. */
                struct Data final
                {
                    /** Node bounds in UI coordinates. */
                    gs_2d_boxf BoundingBox{gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(512.f, 512.f))};
                    /** Node depth in its layout hierarchy. */
                    int        Depth      {0};
                    /** Rendering thickness. */
                    int        Thickness  {0};
                    /** Depth used when rendering gizmos. */
                    int        GizmoDepth {0};
                };

                /** Constructs a node with a stable identifier. */
                UINode(std::string_view _ID);
                /** Destroys the node. */
                ~UINode();

                /** Measures this node and its content. */
                virtual void measure();
                /** Computes this node's layout. */
                virtual void layout();
                /** Renders this node. */
                virtual void render();
                /** Renders node interaction gizmos. */
                virtual void gizmos();
                /** Processes node input and interaction events. */
                virtual void events();
                /** Determines whether this node intercepts input. */
                virtual bool intercept();
                /** Restores transient node state after processing. */
                virtual void restore();
                /** Saves node state to file. */
                virtual void save();
                /** Loads node state from file. */
                virtual void load();
                
                /** Returns this node's depth. */
                int  depth() const;
                /** Enables this node. */
                void enable();
                /** Disables this node. */
                void disable();
                /** Reports whether this node is enabled. */
                bool enabled() const;

                /** Returns the greatest border width required by this node's styles. */
                float get_maximum_border_width()  const;
                /** Returns the greatest border radius required by this node's styles. */
                float get_maximum_border_radius() const;
                /** Returns the greatest font size required by this node's styles. */
                float get_maximum_font_size()   const;

                /** Returns the box used to clip this node's rendering. */
                virtual gs_2d_boxf get_clipping_box() const;
                /** Returns the visible portion of this node's bounding box. */
                gs_2d_boxf       get_visible_box() const;
                /** Returns this node's parent, if any. */
                UINode*          get_parent() const;
                /** Returns this node's scope, if any. */
                UINode*          get_scope() const;
                /** Returns this node's rendering order. */
                int              get_order() const;
                /** Returns this node's stable identifier. */
                std::string_view get_id() const;

                /** Sets this node's parent. */
                virtual void set_parent(UINode*);
                /** Sets this node's scope. */
                void set_scope(UINode*);
                /** Sets this node's rendering order. */
                void set_order(const int);

                /** Current and cached geometry and render-depth data. */
                mutable Data       State;
                mutable Data       Cache;
                /** Visual styles for the normal, hovered, and pressed states. */
                mutable UIStyle    NormalStyle;
                mutable UIStyle    HoveredStyle;
                mutable UIStyle    PressedStyle;
                /** Node behavior and layout flags. */
                mutable int        Settings       {UINodeSettings_::UINodeSettings_Defaults};
                /** Events currently associated with this node. */
                mutable int        Events         {UINodeEvents_::UINodeEvents_None};
                /** Current pointer-hover state. */
                mutable int        Hover          {UINodeHover_::UINodeHover_None};
                /** Horizontal indentation used by layout. */
                mutable int        Indent         {0};
                /** Layout line index. */
                mutable int        Line           {1};
                /** Whether this node is selected. */
                mutable bool       Selected       {false};
                /** Bounds occupied by node content. */
                mutable gs_2d_boxf ContentBox     {gs_2d_boxf(gs_vec2f(0.f, 0.f), gs_vec2f(0.f, 0.f))};
                /** Minimum permitted node dimensions. */
                mutable gs_vec2f   MinimumSize    {gs_vec2f(4.f, 4.f)};
                /** Maximum permitted node dimensions. */
                mutable gs_vec2f   MaximumSize    {gs_vec2f(gs_huge<float>(), gs_huge<float>())};
                /** Content padding on each side. */
                mutable gs_vec4f   Padding {gs_vec4f(0.f)};
                /** Outer margin on each side. */
                mutable gs_vec4f   Margin  {gs_vec4f(0.f)};

            private:
                mutable std::string ID;
                mutable bool        Enabled{true};
                mutable UINode*     Parent {nullptr};
                mutable UINode*     Scope  {nullptr};
                mutable int         Order  {UINodeRenderingOrder_Main};
            };

            /** Node and event flags captured during input processing. */
            struct UIEvent
            {
                /** Node affected by the event, if any. */
                UINode* Node  {nullptr};
                /** Bitwise combination of UINodeEvents_ values. */
                int     Events{UINodeEvents_None};
            };

            /** Base class for systems that participate in GUI controller execution. */
            class  UISystem
            {
            public:
                /** Constructs a system. */
                UISystem(){}
                /** Destroys the system. */
                virtual ~UISystem(){}
                /** Executes this system. Override to implement system behavior. */
                virtual void execute(){}
            };

            /** Application layer that owns and processes GUI nodes and systems. */
            class  UIController : public Frenchie::Application::Layer
            {
            public:
                UIController();
                virtual ~UIController();
                virtual bool awake() override;
                virtual void quit() override;
                virtual bool allows_multiple_instances() const override;
                virtual void frame_start() override;
                virtual void frame_input() override;
                
                /** Returns the first node in the controller tree whose parent is @p _Node. */
                auto begin_nodes_of(const UINode* _Node) const
                {
                    return std::lower_bound(
                        m_Tree.begin(),
                        m_Tree.end(),
                        _Node,
                        [this](const UINode* _Item, const UINode* _Parent)
                        {return std::less<const UINode*>()(_Item->get_parent(), _Parent);});
                }
                
                /** Returns the end iterator for nodes whose parent is @p _Node. */
                auto end_nodes_of(const UINode* _Node) const
                {
                    return std::upper_bound(
                        m_Tree.begin(),
                        m_Tree.end(),
                        _Node,
                        [this](const UINode* _Parent, const UINode* _Item)
                        {return std::less<const UINode*>()(_Parent, _Item->get_parent());});
                }

                /** Calls @p _Callback for every enabled node in the controller tree. */
                template<typename Callback>
                void foreach_node(const Callback& _Callback)
                {
                    for(auto node : m_Tree)
                    {
                        if(node != nullptr && node->enabled())
                            _Callback(node);
                    }
                }

                /** Checks whether the node @p _Node is rendered this frame. */
                bool node_is_rendered(UINode* _Node)
                {
                    for(auto node : m_Tree)
                    {
                        if(_Node == node)
                            return true;
                    }

                    return false;
                }

                /** Clears controller cache. */
                void clear_cache()
                {
                    if(m_Cache.empty())
                        return;

                    std::vector<UINode*> removes;

                    for(auto entry : m_Cache)
                    {
                        if(!node_is_rendered(entry.second.get()))
                            removes.push_back(entry.second.get());
                    }

                    for(auto remove : removes)
                    {
                        if(remove != nullptr)
                            m_Cache.erase(std::string(remove->get_id()));
                    }
                }

                /** Calls @p _Callback for each enabled direct child of @p _Node. */
                template<typename Callback>
                void foreach_node_of(const UINode* _Node, const Callback& _Callback) const
                {
                    auto begin = begin_nodes_of(_Node);
                    auto end   = end_nodes_of(_Node);

                    for(auto it = begin; it != end; ++it)
                    {
                        if((*it) != nullptr && (*it)->enabled())
                            _Callback(*it);
                    }
                }

                /** Returns the number of child nodes belonging to @p _Node. */
                size_t count_children_of(const UINode* _Node);
                /** Applies per-submission settings to a node. */
                void setup_node(UINode*, const int);
                /** Clears the per-submission node settings. */
                void reset_node();

                /** Returns a cached node with @p _ID, creating one when needed.
                 *  @tparam Type Concrete node type.
                 *  @return The matching node, or `nullptr` if the cached node is not of Type.
                 */
                template<typename Type>
                Type* request_node(std::string_view _ID)
                {
                    if(auto found = m_Cache.find(std::string(_ID)); found != m_Cache.end())
                        return dynamic_cast<Type*>(found->second.get());
                    return dynamic_cast<Type*>((m_Cache[std::string(_ID)] = std::make_shared<Type>(_ID)).get());
                };

                /** Begins submitting a node and pushes it onto the rendering stack.
                 *  @tparam Type Concrete node type.
                 *  @param _ID Stable node identifier.
                 *  @param _Settings Node settings for this submission.
                 *  @return `true` if the node was created or retrieved successfully.
                 */
                template<typename Type>
                bool begin_node(std::string_view _ID, const int _Settings = UINodeSettings_Defaults)
                {
                    if(UINode* node = request_node<Type>(_ID); node != nullptr)
                    {
                        node->set_parent(!(node->Settings & UINodeSettings_Singletone) ? rendering_stack_top() : nullptr);
                        node->set_scope(rendering_stack_top());
                        m_Stack.push_back(node);
                        m_Tree.push_back(node);
                        setup_node(node, _Settings);
                        return true;
                    }

                    return false;
                }

                /** Ends the current node submission and resets per-node settings.
                 *  @tparam Type Kept for compatibility with typed node begin/end pairs.
                 */
                template<typename Type>
                void end_node()
                {
                    if(!m_Stack.empty())
                    {
                        m_Queue.push_back(m_Stack.back());
                        m_Stack.pop_back();
                    }

                    reset_node();
                }

                /** Adds a system of Type unless one is already registered.
                 *  @tparam Type UISystem-derived system type.
                 *  @param _Args Arguments forwarded to the system constructor.
                 */
                template<typename Type, typename ...Args>
                void push_system(Args... _Args)
                {
                    if(auto found = std::find_if(
                        m_Systems.begin(),
                        m_Systems.end(),
                        [](const std::shared_ptr<UISystem>& _System)->bool{return std::dynamic_pointer_cast<Type>(_System) != nullptr;}); found == m_Systems.end())
                    {
                        m_Systems.push_back(std::make_shared<Type>(_Args...));
                    }
                }

                /** Finds the first registered system of Type.
                 *  @tparam Type UISystem-derived system type.
                 *  @return The matching system, or `nullptr` if none is registered.
                 */
                template<typename Type>
                Type* find_system() const
                {
                    if(auto found = std::find_if(
                        m_Systems.begin(),
                        m_Systems.end(),
                        [](const std::shared_ptr<UISystem>& _System)->bool{return std::dynamic_pointer_cast<Type>(_System) != nullptr;}); found != m_Systems.end())
                    {
                        return dynamic_cast<Type*>((*found).get());
                    }

                    return nullptr;
                }

                /** Returns the rendering queue, creating and registering it on first use. */
                std::shared_ptr<RenderingQueue2D>& renderer() const
                {
                    if(m_Renderer == nullptr)
                        m_Renderer = Frenchie::Application::App::push_layer<RenderingQueue2D>();
                    return m_Renderer;
                }

                /** Returns the current top of the node-submission stack.
                 *  @tparam Type Requested node type.
                 *  @return The top node cast to Type, or `nullptr` when unavailable or incompatible.
                 */
                template<typename Type = UINode>
                Type* rendering_stack_top() const
                {
                    return dynamic_cast<Type*>(!m_Stack.empty() ? m_Stack[m_Stack.size() - 1] : nullptr);
                }

                /** Returns the current top of the rendered-node queue.
                 *  @tparam Type Requested node type.
                 *  @return The top node cast to Type, or `nullptr` when unavailable or incompatible.
                 */
                template<typename Type = UINode>
                Type* rendered_stack_top() const
                {
                    return dynamic_cast<Type*>(!m_Queue.empty() ? m_Queue[m_Queue.size() - 1] : nullptr);
                }

                /** Returns the GUI skin used by this controller. */
                UISkin& skin() const;

                /** Stores text and returns its controller-local lookup range. */
                std::pair<int, int> absorb_text(const std::string_view _Text);
                /** Retrieves text previously stored using absorb_text(). */
                std::string_view request_text(const std::pair<int, int>&);

            private:
                mutable std::string                                    m_Text;
                mutable UISkin                                         m_Skin;
                mutable std::map<std::string, std::shared_ptr<UINode>> m_Cache;
                mutable std::vector<UINode*>                           m_Stack;
                mutable std::vector<UINode*>                           m_Queue;
                mutable std::vector<UINode*>                           m_Tree;
                mutable std::vector<std::shared_ptr<UISystem>>         m_Systems;
                mutable std::shared_ptr<RenderingQueue2D>              m_Renderer;
            };

            /*! @} */
        }
    }
}