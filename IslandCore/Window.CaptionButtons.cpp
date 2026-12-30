#include "pch.h"
#include "Window.h"
#include "Application.h"
#include <windows.ui.composition.interop.h>

using winrt::IslandCore::implementation::Window;

static void SetButtonGlyph(winrt::Windows::UI::Xaml::Controls::ContentPresenter& button, const wchar_t* glyph)
{
    button.Content().as<winrt::Windows::UI::Xaml::Controls::FontIcon>().Glyph(glyph);
}
static void SetButtonBaseStyle(winrt::Windows::UI::Xaml::Controls::ContentPresenter& button, const wchar_t* name, const wchar_t* glyph)
{
    winrt::Windows::UI::Xaml::Controls::FontIcon icon;
    icon.Glyph(glyph);

    //winrt::Windows::UI::Xaml::Controls::Viewbox viewbox;
    //viewbox.Width(10);
    //viewbox.Height(10);
    //viewbox.Child(icon);

    button = winrt::Windows::UI::Xaml::Controls::ContentPresenter();
    //button.Width(Window::_CaptionButtonWidth);
    button.Content(icon);
    winrt::Windows::UI::Xaml::Automation::AutomationProperties::SetName(button, name);
}

static constexpr const wchar_t* g_minimizeGlyph = L"\xE921";
static constexpr const wchar_t* g_maximizeGlyph = L"\xE922";
static constexpr const wchar_t* g_restoreGlyph = L"\xE923";
static constexpr const wchar_t* g_closeGlyph = L"\xE8BB";

void Window::TryInitializeCaptionButtons()
{
    if (_closeButton || _ExtendsContentIntoTitleBar == false)
    {
        return;
    }

    _transparentBrush.Color(Windows::UI::Colors::Transparent());

    //bool isLight;
    //if (auto content = _contentPresenter.Content().try_as<Windows::UI::Xaml::FrameworkElement>())
    //{
    //    isLight = content.ActualTheme() == Windows::UI::Xaml::ElementTheme::Light;
    //}
    //else
    //{
    //    isLight = implementation::Application::_current->RequestedTheme() == Windows::UI::Xaml::ApplicationTheme::Light;
    //}
    //OnReloadCaptionAccentColorResourcesWithoutDispatcher();
    OnReloadCaptionAccentResources(true);

    _captionButtons.Opacity(0);
    _captionButtons.IsHitTestVisible(false);
    _captionButtons.HorizontalAlignment(Windows::UI::Xaml::HorizontalAlignment::Left);
    _captionButtons.VerticalAlignment(Windows::UI::Xaml::VerticalAlignment::Top);

    auto sourceVisual = Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(_captionButtons);
    auto compositor = sourceVisual.Compositor();

    auto desktopCompositor = compositor.as<ABI::Windows::UI::Composition::Desktop::ICompositorDesktopInterop>();
    desktopCompositor->CreateDesktopWindowTarget(_hWnd_TitleBar, true, (ABI::Windows::UI::Composition::Desktop::IDesktopWindowTarget**)put_abi(_desktopWindowTarget));

    //constexpr uint32_t _SourceWidth = _CaptionButtonWidth * 3;
    //constexpr uint32_t _SourceHeight = _CaptionButtonTallHeight;

    constexpr uint32_t _CaptionButtons_MaxWidth = 5 * (_CaptionButtonWidth * 3) + 30;
    constexpr uint32_t _CaptionButtons_MaxHeight = 5 * (_CaptionButtonTallHeight);
    constexpr Windows::Foundation::Numerics::float2 _CaptionButtons_MaxSize = { _CaptionButtons_MaxWidth, _CaptionButtons_MaxHeight };

    //uint32_t sourceWidth = ((_CaptionButtonWidth * _currentDpi + (USER_DEFAULT_SCREEN_DPI / 2)) / USER_DEFAULT_SCREEN_DPI) * 3;
    //uint32_t sourceHeight = _SourceHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;

    //auto sourceSize = _SourceSize * scale;

    //float sourceWidth_f = static_cast<float>(sourceWidth);
    //float sourceHeight_f = static_cast<float>(sourceHeight);

    auto visualSurface = compositor.CreateVisualSurface();
    visualSurface.SourceVisual(sourceVisual);
    visualSurface.SourceSize(_CaptionButtons_MaxSize);
    //visualSurface.SourceOffset({ 0, 0 });

    auto surfaceBrush = compositor.CreateSurfaceBrush(visualSurface);
    surfaceBrush.Stretch(Windows::UI::Composition::CompositionStretch::None);
    //surfaceBrush.SnapToPixels(true);
    
    _spriteVisual = compositor.CreateSpriteVisual();
    _spriteVisual.Brush(surfaceBrush);
    _spriteVisual.Size(_CaptionButtons_MaxSize);
    //_spriteVisual.Scale({ 1.25f, 1.25f, 0 });
    //_spriteVisual.IsPixelSnappingEnabled(true);
    //_spriteVisual.BorderMode(Windows::UI::Composition::CompositionBorderMode::Hard);
    
    _desktopWindowTarget.Root(_spriteVisual);

    SetButtonBaseStyle(_minimizeButton, L"Minimize", g_minimizeGlyph);
    SetButtonBaseStyle(_maximizeButton, L"Maximize", _isMaximized ? g_restoreGlyph : g_maximizeGlyph);
    SetButtonBaseStyle(_closeButton, L"Close", g_closeGlyph);

    //Windows::UI::Xaml::Controls::Canvas::SetLeft(_maximizeButton, _CaptionButtonWidth);
    //Windows::UI::Xaml::Controls::Canvas::SetLeft(_closeButton, _CaptionButtonWidth * 2);
    //Windows::UI::Xaml::Controls::Grid::SetColumn(_maximizeButton, 1);
    //Windows::UI::Xaml::Controls::Grid::SetColumn(_closeButton, 2);
    
    //auto add_column = [&]
    //{
    //    //Windows::UI::Xaml::Controls::ColumnDefinition column;
    //    //column.Width(Windows::UI::Xaml::GridLengthHelper::Auto());
    //    //_captionButtons.ColumnDefinitions().Append(column);
    //};
    //
    //add_column();
    //add_column();
    //add_column();

    _captionButtons.Children().Append(_minimizeButton);
    _captionButtons.Children().Append(_maximizeButton);
    _captionButtons.Children().Append(_closeButton);

    UpdateCaptionButtonsScale();
    RecomputeDragRegions();

    SetCaption_Cleared();

    _PassthroughElements.VectorChanged({ this, &Window::OnTitleBarPassthroughElementsChanged });
}

void Window::UpdateCaptionButtonsHeightAndVisible()
{
    auto set_height = [this](double height)
    {
        if (_closeButton)
        {
            _captionButtons.Height(height);
            _minimizeButton.Height(height);
            _maximizeButton.Height(height);
            _closeButton.Height(height);
        }
    };

    auto captionButtonHeight = _TitleBarButtonHeightOption == IslandCore::TitleBarButtonHeightOption::Tall ? _CaptionButtonTallHeight : _CaptionButtonStandardHeight;
    _actualCaptionButtonHeight = DipToPixel(captionButtonHeight);

    UpdateWindowTitleBarSize();
    set_height(captionButtonHeight);

    _captionButtons.Visibility(_ExtendsContentIntoTitleBar && _IsTitleBarButtonsVisible ? Windows::UI::Xaml::Visibility::Visible : Windows::UI::Xaml::Visibility::Collapsed);
}

void Window::UpdateCaptionButtonsScale()
{
    if (!_closeButton)
    {
        return;
    }

    _actualCaptionButtonWidth = DipToPixel(_CaptionButtonWidth);
    _actualCaptionButtonHeight = DipToPixel(_TitleBarButtonHeightOption == IslandCore::TitleBarButtonHeightOption::Tall ? _CaptionButtonTallHeight : _CaptionButtonStandardHeight);

    int32_t expectSize = (_currentDpi + 9) / 10;
    double fontSize = (static_cast<double>(expectSize) * USER_DEFAULT_SCREEN_DPI) / _currentDpi;
    double captionButtonWidth = static_cast<double>(_actualCaptionButtonWidth) * USER_DEFAULT_SCREEN_DPI / _currentDpi;

    auto set_size = [this, captionButtonWidth, fontSize](Windows::UI::Xaml::Controls::ContentPresenter const& presenter)
    {
        presenter.Width(captionButtonWidth);
        presenter.Content().as<Windows::UI::Xaml::Controls::FontIcon>().FontSize(fontSize);
    };

    set_size(_minimizeButton);
    set_size(_maximizeButton);
    set_size(_closeButton);

    Windows::UI::Xaml::Controls::Canvas::SetLeft(_maximizeButton, captionButtonWidth);
    Windows::UI::Xaml::Controls::Canvas::SetLeft(_closeButton, 2 * captionButtonWidth);

    float scale = static_cast<float>(_currentDpi) / USER_DEFAULT_SCREEN_DPI;

    _spriteVisual.Scale({ scale, scale, 0 });
}

//LRESULT Window::GetButtonForPoint(int32_t pointX, int32_t clientWidth) const
//{
//    //if (_captionButtons.Visibility() == Windows::UI::Xaml::Visibility::Collapsed)
//    //{
//    //	return false;
//    //}
//
//    //LONG actualWidth = static_cast<LONG>(_CaptionButtonWidth * _currentDpi / USER_DEFAULT_SCREEN_DPI);
//    //LONG actualHeight = static_cast<LONG>(_titleBarMinHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI);
//
//    //ScreenToClient(_hWnd, &point);
//
//    //if (pointX > clientWidth - actualWidth) // Close
//    //{
//    //    return HTCLOSE;
//    //}
//    //
//    //if (pointX > clientWidth - (actualWidth * 2)) // Max
//    //{
//    //    return HTMAXBUTTON;
//    //}
//    //
//    //if (pointX > clientWidth - (actualWidth * 3)) // Min
//    //{
//    //    return HTMINBUTTON;
//    //}
//    //return HTCAPTION;
//}

void Window::SetCaption_NormalStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
    button.Background(_transparentBrush);
    button.Foreground(_isActivated ? _normalForegroundBrush : _inactiveForegroundBrush);
}

void Window::SetCaption_PointerOverStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
    button.Background(_pointerOverBackgroundBrush);
    button.Foreground(_pointerOverForegroundBrush);
}

void Window::SetCaption_ClosePointerOverStyle()
{
    _closeButton.Background(_closePointerOverBackgroundBrush);
    _closeButton.Foreground(_closePointerOverForegroundBrush);
}

void Window::SetCaption_PressedStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
    button.Background(_pressedBackgroundBrush);
    button.Foreground(_pressedForegroundBrush);
}

void Window::SetCaption_ClosePressedStyle()
{
    _closeButton.Background(_closePressedBackgroundBrush);
    _closeButton.Foreground(_closePressedForegroundBrush);
}

void Window::SetCaption_Maximized()
{
    if (_closeButton)
    {
        SetButtonGlyph(_maximizeButton, _isMaximized ? g_restoreGlyph : g_maximizeGlyph);
    }
}

void Window::SetCaption_Activated()
{
    _isNormal = false;
    if (_closeButton)
    {
        _pressedButton = 0;
        SetCaption_Cleared();
    }
}

void Window::SetCaption_Cleared()
{
    if (_isNormal)
    {
        return;
    }
    _pressedButton = 0;
    _isNormal = true;

    // Set Normal Style
    SetCaption_Normal();
}

//void Window::SetCaptionPointerOverOrNormal(bool cond, WPARAM button)
//{
//    switch (button)
//    {
//        case HTMINBUTTON:
//            cond ? SetCaption_PointerOverStyle(_minimizeButton) : SetCaption_NormalStyle(_minimizeButton);
//            break;
//        case HTMAXBUTTON:
//            cond ? SetCaption_PointerOverStyle(_maximizeButton) : SetCaption_NormalStyle(_maximizeButton);
//            break;
//        case HTCLOSE:
//            cond ? SetCaption_ClosePointerOverStyle() : SetCaption_NormalStyle(_closeButton);
//            break;
//    }
//}
//void Window::SetCaptionPressedOrNormal(bool cond, WPARAM button)
//{
//    switch (button)
//    {
//        case HTMINBUTTON:
//            cond ? SetCaption_PressedStyle(_minimizeButton) : SetCaption_NormalStyle(_minimizeButton);
//            break;
//        case HTMAXBUTTON:
//            cond ? SetCaption_PressedStyle(_maximizeButton) : SetCaption_NormalStyle(_maximizeButton);
//            break;
//        case HTCLOSE:
//            cond ? SetCaption_ClosePressedStyle() : SetCaption_NormalStyle(_closeButton);
//            break;
//    }
//}

void Window::SetCaption_PointerOver(WPARAM button)
{
    if (button == HTMINBUTTON)
    {
        SetCaption_PointerOverStyle(_minimizeButton);
    }
    else
    {
        SetCaption_NormalStyle(_minimizeButton);
    }

    if (button == HTMAXBUTTON)
    {
        SetCaption_PointerOverStyle(_maximizeButton);
    }
    else
    {
        SetCaption_NormalStyle(_maximizeButton);
    }

    if (button == HTCLOSE)
    {
        SetCaption_ClosePointerOverStyle();
    }
    else
    {
        SetCaption_NormalStyle(_closeButton);
    }
}
void Window::SetCaption_Pressed(WPARAM button)
{
    if (button == HTMINBUTTON)
    {
        SetCaption_PressedStyle(_minimizeButton);
    }
    else
    {
        SetCaption_NormalStyle(_minimizeButton);
    }

    if (button == HTMAXBUTTON)
    {
        SetCaption_PressedStyle(_maximizeButton);
    }
    else
    {
        SetCaption_NormalStyle(_maximizeButton);
    }

    if (button == HTCLOSE)
    {
        SetCaption_ClosePressedStyle();
    }
    else
    {
        SetCaption_NormalStyle(_closeButton);
    }
}
void Window::SetCaption_Normal()
{
    //_isNormal = true;
    SetCaption_NormalStyle(_minimizeButton);
    SetCaption_NormalStyle(_maximizeButton);
    SetCaption_NormalStyle(_closeButton);
}

void Window::SetCaption_MoveTo(WPARAM button)
{
    _isNormal = false;
    if (_pressedButton != 0)
    {
        if (_pressedButton == button)
        {
            SetCaption_Pressed(button);
        }
        else
        {
            SetCaption_Normal();
        }
        return;
    }

    //if (_lastOverButton != button)
    //{
    //    SetCaption_Normal(_lastOverButton);
    //}
    //_lastOverButton = button;
    SetCaption_PointerOver(button);
}

void Window::SetCaption_ButtonDown(WPARAM button)
{
    _isNormal = false;
    _pressedButton = button;
    SetCaption_Pressed(button);
}

void Window::SetCaption_ButtonUp(WPARAM button)
{
    bool clicked = _pressedButton == button;

    _isNormal = false;
    _pressedButton = 0;

    if (clicked)
    {
        switch (button)
        {
            case HTMINBUTTON:
            {
                PostMessageW(_hWnd, WM_SYSCOMMAND, SC_MINIMIZE, 0);
                break;
            }
            case HTMAXBUTTON:
            {
                PostMessageW(_hWnd, WM_SYSCOMMAND, _isMaximized ? SC_RESTORE : SC_MAXIMIZE, 0);
                break;
            }
            case HTCLOSE:
            {
                PostMessageW(_hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
                break;
            }
        }
        SetCaption_Cleared();
        //SetCaption_Normal(button);
        return;
    }

    SetCaption_PointerOver(button);
}

//void Window::SetCaptionPointerOver(LRESULT button)
//{
//    if (_selectedButton != 0)
//    {
//        auto overInPressedButton = _selectedButton == button;
//        _isNormal = !overInPressedButton;
//        SetCaptionPressedOrNormal(overInPressedButton, button);
//    }
//    else
//    {
//        _isNormal = false;
//        SetCaptionPointerOverOrNormal(true, button);
//    }
//}

//void Window::SetCaptionPressed(LRESULT button)
//{
//    _isNormal = false;
//    _selectedButton = button;
//
//    SetCaptionPressedOrNormal(true, button);
//}

//void Window::SetCaptionReleased()
//{
//    if (_selectedButton == 0)
//    {
//        return;
//    }
//    _selectedButton = 0;
//    SetCaption_Normal();
//}

//void Window::SetCaptionReleased(LRESULT button)
//{
//    bool clicked = _selectedButton == button;
//
//    if (clicked)
//    {
//        switch (_selectedButton)
//        {
//            case HTMINBUTTON:
//            {
//                PostMessageW(_hWnd, WM_SYSCOMMAND, SC_MINIMIZE, 0);
//                break;
//            }
//            case HTMAXBUTTON:
//            {
//                //POINT pt;
//                //GetCursorPos(&pt);
//                //PostMessageW(_hWnd, WM_SYSCOMMAND, _isMaximized ? SC_RESTORE : SC_MAXIMIZE, MAKELPARAM(pt.x, pt.y));
//                PostMessageW(_hWnd, WM_SYSCOMMAND, _isMaximized ? SC_RESTORE : SC_MAXIMIZE, 0);
//                break;
//            }
//            case HTCLOSE:
//            {
//                PostMessageW(_hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
//                break;
//            }
//        }
//    }
//
//    _selectedButton = 0;
//    _isNormal = clicked;
//
//    // Set Hover
//    SetCaptionPointerOverOrNormal(!clicked, button);
//}
