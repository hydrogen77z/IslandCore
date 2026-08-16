#include "pch.h"
#include "Window.h"
#include "Application.h"

using winrt::IslandCore::implementation::Window;

static void SetButtonBaseStyle(winrt::Windows::UI::Xaml::Controls::ContentPresenter const& button, const wchar_t* name, const wchar_t* glyph)
{
	button.winrt::Windows::UI::Xaml::Controls::ContentPresenter::ContentPresenter();
	winrt::Windows::UI::Xaml::Automation::AutomationProperties::SetName(button, name);
	winrt::Windows::UI::Xaml::Controls::FontIcon icon;
	icon.Glyph(glyph);
	icon.FontSize(10);

	button.Width(Window::_CaptionButtonWidth);
	button.Content(icon);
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

	_transparentBrush = Windows::UI::Xaml::Application::Current().Resources().TryLookup(box_value(L"SystemControlTransparentBrush")).try_as<Windows::UI::Xaml::Media::SolidColorBrush>();
	if (_transparentBrush == nullptr)
	{
		_transparentBrush = Windows::UI::Xaml::Media::SolidColorBrush{ Windows::UI::Colors::Transparent() };
	}
	bool isLight;
	if (auto content = _contentPresenter.Content().try_as<Windows::UI::Xaml::FrameworkElement>())
	{
		isLight = content.ActualTheme() == Windows::UI::Xaml::ElementTheme::Light;
	}
	else
	{
		isLight = implementation::Application::_current->RequestedTheme() == Windows::UI::Xaml::ApplicationTheme::Light;
	}
	OnReloadCaptionForegroundResources(isLight);
	OnReloadCaptionAccentColorResourcesWithoutDispatcher();
	_ColorValuesChangedEvent = implementation::Application::_current->_settings.ColorValuesChanged({ this, &Window::OnSystemColorValuesChanged });

	_captionButtons.HorizontalAlignment(Windows::UI::Xaml::HorizontalAlignment::Right);
	_captionButtons.VerticalAlignment(Windows::UI::Xaml::VerticalAlignment::Top);

	SetButtonBaseStyle(_minimizeButton, L"Minimize", g_minimizeGlyph);
	SetButtonBaseStyle(_maximizeButton, L"Maximize", _isMaximized ? g_restoreGlyph : g_maximizeGlyph);
	SetButtonBaseStyle(_closeButton, L"Close", g_closeGlyph);

	Windows::UI::Xaml::Controls::Canvas::SetLeft(_maximizeButton, _CaptionButtonWidth);
	Windows::UI::Xaml::Controls::Canvas::SetLeft(_closeButton, _CaptionButtonWidth * 2);

	_captionButtons.Width(_CaptionButtonWidth * 3);
	_captionButtons.Children().Append(_minimizeButton);
	_captionButtons.Children().Append(_maximizeButton);
	_captionButtons.Children().Append(_closeButton);

	SetCaptionNormal();
	_PassthroughElements.VectorChanged({ this, &Window::OnTitleBarPassthroughElementsChanged });
}

void Window::UpdateCaptionButtons()
{
	auto set_height = [this](double height)
		{
			_captionButtons.Height(height);
			_minimizeButton.Height(height);
			_maximizeButton.Height(height);
			_closeButton.Height(height);
			_titleBarMinHeight = (uint32_t)height;
		};

	auto buttonVisible = true;

	switch (_TitleBarHeightOption)
	{
	case winrt::IslandCore::TitleBarHeightOption::Standard:
		set_height(32);
		break;
	case winrt::IslandCore::TitleBarHeightOption::Tall:
		set_height(48);
		break;
	default:
		set_height(0);
		buttonVisible = false;
		break;
	}

	_captionButtons.Visibility(_ExtendsContentIntoTitleBar && buttonVisible ? Windows::UI::Xaml::Visibility::Visible : Windows::UI::Xaml::Visibility::Collapsed);
}

bool Window::TryGetButtonForPoint(POINT point, int clientWidth, LRESULT& button) const
{
	if (_captionButtons.Visibility() == Windows::UI::Xaml::Visibility::Collapsed)
	{
		return false;
	}

	auto actualWidth = _CaptionButtonWidth * _currentDpi / USER_DEFAULT_SCREEN_DPI;
	auto actualHeight = _titleBarMinHeight * _currentDpi / USER_DEFAULT_SCREEN_DPI;

	ScreenToClient(_hWnd, &point);

	if (point.y > actualHeight)
	{
		return false;
	}

	if (point.x > clientWidth - actualWidth) // Close
	{
		button = HTCLOSE;
		return true;
	}

	if (point.x > clientWidth - (actualWidth * 2)) // Max
	{
		button = HTMAXBUTTON;
		return true;
	}

	if (point.x > clientWidth - (actualWidth * 3)) // Min
	{
		button = HTMINBUTTON;
		return true;
	}
	return false;
}

void Window::SetCaptionNormalStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
	button.Background(_transparentBrush);
	button.Foreground(_isActivated ? _foregroundBrush : _accentLight1Brush);
}

void Window::SetCaptionMinMaxPointerOverStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
	button.Background(_accentBrush);
	button.Foreground(_foregroundPointerOverBrush);
}

void Window::SetCaptionClosePointerOverStyle()
{
	_closeButton.Background(_closeBrush);
	_closeButton.Foreground(_closeForegroundPointerOverBrush);
}

void Window::SetCaptionMinMaxPressedStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button)
{
	button.Background(_accentLight1Brush);
	button.Foreground(_foregroundPressedBrush);
}

void Window::SetCaptionClosePressedStyle()
{
	_closeButton.Background(_closePressedBrush);
	_closeButton.Foreground(_closeForegroundPressedBrush);
}

void Window::SetCaptionMaximized()
{
	if (_closeButton)
	{
		_maximizeButton.Content().as<Windows::UI::Xaml::Controls::FontIcon>().Glyph(_isMaximized ? g_restoreGlyph : g_maximizeGlyph);
	}
}

void Window::SetCaptionActivated()
{
	_isNormal = false;
	if (_closeButton)
	{
		_pressedButton.reset();
		SetCaptionNormal();
	}
}

void Window::SetCaptionNormal()
{
	if (_isNormal)
	{
		return;
	}

	_isNormal = true;

	// Set Normal Style
	SetCaptionNormalStyle(_minimizeButton);
	SetCaptionNormalStyle(_maximizeButton);
	SetCaptionNormalStyle(_closeButton);
}

void Window::SetCaptionPointerOverOrNormal(bool cond, LRESULT button)
{
	if (cond && button == HTMINBUTTON)
	{
		SetCaptionMinMaxPointerOverStyle(_minimizeButton);
	}
	else
	{
		SetCaptionNormalStyle(_minimizeButton);
	}

	if (cond && button == HTMAXBUTTON)
	{
		SetCaptionMinMaxPointerOverStyle(_maximizeButton);
	}
	else
	{
		SetCaptionNormalStyle(_maximizeButton);
	}

	if (cond && button == HTCLOSE)
	{
		SetCaptionClosePointerOverStyle();
	}
	else
	{
		SetCaptionNormalStyle(_closeButton);
	}
}
void Window::SetCaptionPressedOrNormal(bool cond, LRESULT button)
{
	if (cond && button == HTMINBUTTON)
	{
		SetCaptionMinMaxPressedStyle(_minimizeButton);
	}
	else
	{
		SetCaptionNormalStyle(_minimizeButton);
	}

	if (cond && button == HTMAXBUTTON)
	{
		SetCaptionMinMaxPressedStyle(_maximizeButton);
	}
	else
	{
		SetCaptionNormalStyle(_maximizeButton);
	}

	if (cond && button == HTCLOSE)
	{
		SetCaptionClosePressedStyle();
	}
	else
	{
		SetCaptionNormalStyle(_closeButton);
	}
}

void Window::SetCaptionPointerOver(LRESULT button)
{
	if (_pressedButton.has_value())
	{
		auto overInPressedButton = _pressedButton == button;
		_isNormal = !overInPressedButton;
		SetCaptionPressedOrNormal(overInPressedButton, button);
	}
	else
	{
		_isNormal = false;
		SetCaptionPointerOverOrNormal(true, button);
	}
}

void Window::SetCaptionPressed(LRESULT button)
{
	_isNormal = false;
	_pressedButton = button;

	SetCaptionPressedOrNormal(true, button);
}

void Window::SetCaptionReleased()
{
	if (!_pressedButton.has_value())
	{
		return;
	}

	_pressedButton.reset();

	SetCaptionNormal();
}

void Window::SetCaptionReleased(LRESULT button)
{
	bool clicked = _pressedButton.has_value() && _pressedButton.value() == button;

	if (clicked)
	{
		switch (_pressedButton.value())
		{
			case HTMINBUTTON:
			{
				PostMessageW(_hWnd, WM_SYSCOMMAND, SC_MINIMIZE, 0);
				break;
			}
			case HTMAXBUTTON:
			{
				POINT pt;
				GetCursorPos(&pt);
				PostMessageW(_hWnd, WM_SYSCOMMAND, _isMaximized ? SC_RESTORE : SC_MAXIMIZE, MAKELPARAM(pt.x, pt.y));
				break;
			}
			case HTCLOSE:
			{
				PostMessageW(_hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
				break;
			}
		}
	}

	_pressedButton.reset();
	_isNormal = clicked;

	// Set Hover
	SetCaptionPointerOverOrNormal(!clicked, button);
}
