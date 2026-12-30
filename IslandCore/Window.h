#pragma once
#include "Window.g.h"
#include "IslandHelper.h"

#define ARGB(x) { static_cast<uint8_t>((x >> 24) & 0xff), static_cast<uint8_t>((x >> 16) & 0xff), static_cast<uint8_t>((x >> 8) & 0xff), static_cast<uint8_t>(x & 0xff) }

namespace winrt::IslandCore::implementation
{
    struct Window : WindowT<Window>
    {
        Window();

        #pragma region Projection API
        void Activate();
        void Close();
        void Show();
        void Hide();

        double MinWidth();
        void MinWidth(double value);
        double MinHeight();
        void MinHeight(double value);
        double MaxWidth();
        void MaxWidth(double value);
        double MaxHeight();
        void MaxHeight(double value);

        hstring Title();
        void Title(hstring const& value);

        winrt::Windows::UI::Xaml::UIElement Content();
        void Content(winrt::Windows::UI::Xaml::UIElement const& value);

        winrt::Windows::UI::WindowId Handle();
        winrt::Windows::Graphics::SizeInt32 Size();
        winrt::Windows::Graphics::RectInt32 Bounds();
        bool IsVisible();
        bool IsMaximized();

        bool ExtendsContentIntoTitleBar();
        void ExtendsContentIntoTitleBar(bool value);

        bool IsTitleBarButtonsVisible();
        void IsTitleBarButtonsVisible(bool value);

        winrt::IslandCore::TitleBarButtonHeightOption TitleBarButtonHeightOption();
        void TitleBarButtonHeightOption(winrt::IslandCore::TitleBarButtonHeightOption const& value);

        double TitleBarHeight();
        void TitleBarHeight(double value);

        Windows::UI::Xaml::ElementTheme RequestedTheme();
        void RequestedTheme(Windows::UI::Xaml::ElementTheme const& value);

        Windows::UI::Xaml::ElementTheme ActualTheme();

        Windows::Foundation::Collections::IVector<winrt::Windows::UI::Xaml::UIElement> PassthroughElements();
        void RecomputeDragRegions();

        void Move(int32_t x, int32_t y);
        void Resize(int32_t width, int32_t height);
        void SetPosition(int32_t x, int32_t y, int32_t width, int32_t height);

        winrt::event_token ActualThemeChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::Windows::UI::Xaml::FrameworkElement, winrt::Windows::Foundation::IInspectable> const& handler);
        void ActualThemeChanged(winrt::event_token const& token) noexcept;
        winrt::event_token Activated(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowActivatedEventArgs> const& handler);
        void Activated(winrt::event_token const& token) noexcept;
        winrt::event_token Closing(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowClosingEventArgs> const& handler);
        void Closing(winrt::event_token const& token) noexcept;
        winrt::event_token Closed(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::Windows::Foundation::IInspectable> const& handler);
        void Closed(winrt::event_token const& token) noexcept;
        winrt::event_token SizeChanged(winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowSizeChangedEventArgs> const& handler);
        void SizeChanged(winrt::event_token const& token) noexcept;

        winrt::event<winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowActivatedEventArgs>> _Activated;
        winrt::event<winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowClosingEventArgs>> _Closing;
        winrt::event<winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::Windows::Foundation::IInspectable>> _Closed;
        winrt::event<winrt::Windows::Foundation::TypedEventHandler<winrt::IslandCore::Window, winrt::IslandCore::WindowSizeChangedEventArgs>> _SizeChanged;
        #pragma endregion

        void OnActivatedChanged(WPARAM activated);
        bool OnClosing();
        void OnClosed();
        void OnClosedFromApplication(IInspectable const& sender, IInspectable const& args);
        void OnSizeChanged(int32_t width, int32_t height);
        void OnRootContainerLoadedOnce();

        void SetNewDpi(UINT newDpi);
        void SetXamlIslandSize(int32_t width, int32_t height) const;
        void OnXamlContentSizeChanged(Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::SizeChangedEventArgs const& args);
        void OnContentActualThemeChanged(Windows::UI::Xaml::FrameworkElement const& sender, IInspectable const& args);
        void OnReloadCaptionAccentResources(bool reloadSettings);
        void OnReloadCaptionThemeResources(bool isLight);

        int32_t GetTitleBarHeight() const;

        void UpdateExtendsContentIntoTitleBar();
        void UpdateSystemBorderHeight();
        void UpdateWindowPosition() const;
        void UpdateExtendedFrameSize() const;
        void UpdateWindowTitleBarSize() const;
        void UpdateWindowTitleBarDragRegions() const;
        void OnTitleBarPassthroughElementsChanged(Windows::Foundation::Collections::IObservableVector<Windows::UI::Xaml::UIElement> const& sender, Windows::Foundation::Collections::IVectorChangedEventArgs const& args);

        // Message handler for the window
        LRESULT OnNcCalcSize(WPARAM wParam, LPARAM lParam);
        LRESULT OnNcHitTest(LONG relativeRightX, LONG relativeY);

        LRESULT WindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
        LRESULT WindowTitleProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

        template <bool _IsTitleBar> static LRESULT __stdcall WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

        static constexpr int32_t _CaptionButtonWidth = 46;
        static constexpr int32_t _CaptionButtonStandardHeight = 32;
        static constexpr int32_t _CaptionButtonTallHeight = 48;

        double _MinWidth{};
        double _MinHeight{};
        double _MaxWidth{ std::numeric_limits<double>::infinity() };
        double _MaxHeight{ std::numeric_limits<double>::infinity() };

        bool _ExtendsContentIntoTitleBar{ false };
        bool _IsTitleBarButtonsVisible{ true };

        // Extra Member
        bool _isAccentCaptionEnabled{ false };
        bool _isAccentLight{ false };
        // Extra Member End

        IslandCore::TitleBarButtonHeightOption _TitleBarButtonHeightOption{ IslandCore::TitleBarButtonHeightOption::Standard };
        double _TitleBarHeight{ 0 };

        winrt::event_token _ClosedFromApplication{};
        //winrt::event_token _TitleBarElementSizeChangedEvent{};
        Windows::Foundation::Collections::IObservableVector<winrt::Windows::UI::Xaml::UIElement> _PassthroughElements{ single_threaded_observable_vector<winrt::Windows::UI::Xaml::UIElement>() };

        //Windows::System::DispatcherQueue _dispatcher{ nullptr };
        Windows::UI::Xaml::Controls::Grid _rootContainer{};
        Windows::UI::Xaml::Controls::ContentPresenter _contentPresenter{};

        template <typename P, int32_t _Offset> constexpr P DipToPixel_Offset(P value) const
        {
            return static_cast<P>((value * _currentDpi + _Offset) / USER_DEFAULT_SCREEN_DPI);
        }

        template <typename P> constexpr P DipToPixel(P value) const
        {
            return DipToPixel_Offset<P, USER_DEFAULT_SCREEN_DPI / 2>(value);
        }
        template <typename P> constexpr P DipToPixelFloor(P value) const
        {
            return DipToPixel_Offset<P, 0>(value);
        }
        template <typename P> constexpr P DipToPixelCeil(P value) const
        {
            return DipToPixel_Offset<P, USER_DEFAULT_SCREEN_DPI - 1>(value);
        }

        template <typename T, typename P> constexpr T DipToPixelTo(P value) const
        {
            return static_cast<T>(DipToPixel<P>(value));
        }
        template <typename T, typename P> constexpr T DipToPixelFloorTo(P value) const
        {
            return static_cast<T>(DipToPixelFloor<P>(value));
        }
        template <typename T, typename P> constexpr T DipToPixelCeilTo(P value) const
        {
            return static_cast<T>(DipToPixelCeil<P>(value));
        }

        // Caption Buttons
        void UpdateCaptionButtonsHeightAndVisible();
        void UpdateCaptionButtonsScale();
        void TryInitializeCaptionButtons();

        void SetCaption_NormalStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaption_PointerOverStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaption_ClosePointerOverStyle();
        void SetCaption_PressedStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaption_ClosePressedStyle();

        //void SetCaptionNormalStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        //void SetCaptionMinMaxPointerOverStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        //void SetCaptionClosePointerOverStyle();
        //void SetCaptionMinMaxPressedStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        //void SetCaptionClosePressedStyle();

        void SetCaption_Maximized();
        void SetCaption_Activated();
        void SetCaption_Cleared();

        //void SetCaptionPointerOverOrNormal(bool cond, WPARAM button);
        //void SetCaptionPressedOrNormal(bool cond, WPARAM button);

        void SetCaption_PointerOver(WPARAM button);
        void SetCaption_Pressed(WPARAM button);
        void SetCaption_Normal();

        void SetCaption_MoveTo(WPARAM button);
        void SetCaption_ButtonDown(WPARAM button);
        void SetCaption_ButtonUp(WPARAM button);

        //void SetCaptionPointerOver(LRESULT button);
        //void SetCaptionPressed(LRESULT button);
        //void SetCaptionReleased();
        //void SetCaptionReleased(LRESULT button);

        bool _isActivated{ true };
        bool _isMaximized{ false };
        bool _isTracking{ false };
        bool _isNormal{ false };

        bool _isEnterSizeMove{ false };
        bool _isSizing{ false };
        bool _disableAutoRecomputeDragRegions{ false };
        bool _isDestroying{ false };

        int32_t _resizeBorderHeight{ 0 };
        int32_t _clientReserveBorderHeight{ 1 };
        //int32_t _captionButtonHeight{ _CaptionButtonStandardHeight };

        int32_t _actualCaptionButtonWidth{};
        int32_t _actualCaptionButtonHeight{};

        //double _actualCaptionButtonWidth{};
        WPARAM _pressedButton{};

        static constexpr Windows::UI::Color _LightForeground                        = ARGB(0xE4000000);
        static constexpr Windows::UI::Color _LightPointerOverForeground             = ARGB(0xFF000000);
        static constexpr Windows::UI::Color _LightPressedForeground                 = ARGB(0x9E000000);

        static constexpr Windows::UI::Color _DarkForeground                         = ARGB(0xFFFFFFFF);
        static constexpr Windows::UI::Color _DarkPointerOverForeground              = ARGB(0xFFFFFFFF);
        static constexpr Windows::UI::Color _DarkPressedForeground                  = ARGB(0xC5FFFFFF);

        static constexpr Windows::UI::Color _LightNoAccentInactiveForeground        = ARGB(0x5C000000);
        static constexpr Windows::UI::Color _LightNoAccentPointerOverBackground     = ARGB(0x0F000000);
        static constexpr Windows::UI::Color _LightNoAccentPressedBackground         = ARGB(0x0A000000);

        static constexpr Windows::UI::Color _DarkNoAccentInactiveForeground         = ARGB(0x5DFFFFFF);
        static constexpr Windows::UI::Color _DarkNoAccentPointerOverBackground      = ARGB(0x0FFFFFFF);
        static constexpr Windows::UI::Color _DarkNoAccentPressedBackground          = ARGB(0x0AFFFFFF);

        static constexpr Windows::UI::Color _ClosePointerOverBackground             = ARGB(0xFFC42B1C);
        static constexpr Windows::UI::Color _ClosePressedBackground                 = ARGB(0xFFB3271C);

        Windows::UI::Xaml::Media::SolidColorBrush _transparentBrush{};

        Windows::UI::Xaml::Media::SolidColorBrush _normalForegroundBrush{};
        Windows::UI::Xaml::Media::SolidColorBrush _pointerOverForegroundBrush{};
        Windows::UI::Xaml::Media::SolidColorBrush _pressedForegroundBrush{};

        Windows::UI::Xaml::Media::SolidColorBrush _inactiveForegroundBrush{};             // Relative -> AccentDark1
        Windows::UI::Xaml::Media::SolidColorBrush _pointerOverBackgroundBrush{};          // Relative -> Accent 
        Windows::UI::Xaml::Media::SolidColorBrush _pressedBackgroundBrush{};              // Relative -> AccentLight1

        Windows::UI::Xaml::Media::SolidColorBrush _closePointerOverForegroundBrush{ _DarkForeground };
        Windows::UI::Xaml::Media::SolidColorBrush _closePressedForegroundBrush{ _DarkPressedForeground };

        Windows::UI::Xaml::Media::SolidColorBrush _closePointerOverBackgroundBrush{ _ClosePointerOverBackground };
        Windows::UI::Xaml::Media::SolidColorBrush _closePressedBackgroundBrush{ _ClosePressedBackground };

        Windows::UI::Composition::CompositionVisualSurface _visualSurface{ nullptr };
        Windows::UI::Composition::SpriteVisual _spriteVisual{ nullptr };

        Windows::UI::Xaml::Controls::Canvas _captionButtons{};
        Windows::UI::Xaml::Controls::ContentPresenter _minimizeButton{ nullptr };
        Windows::UI::Xaml::Controls::ContentPresenter _maximizeButton{ nullptr };
        Windows::UI::Xaml::Controls::ContentPresenter _closeButton{ nullptr };

        // Core Members
        HWND _hWnd{};
        HWND _hWnd_Xaml_Island{};
        HWND _hWnd_TitleBar{};
        DWORD _styles{};
        int32_t _currentDpi{ USER_DEFAULT_SCREEN_DPI };

        Windows::UI::Xaml::Hosting::DesktopWindowXamlSource _windowXamlSource;
        Windows::UI::Composition::Desktop::DesktopWindowTarget _desktopWindowTarget{ nullptr };
        Windows::UI::Xaml::FrameworkElement _popupRoot{ nullptr };
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct Window : WindowT<Window, implementation::Window>
    {
    };
}
