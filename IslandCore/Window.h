#pragma once
#include "Window.g.h"
#include "IslandHelper.h"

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

        bool ExtendsContentIntoTitleBar();
        void ExtendsContentIntoTitleBar(bool value);
        IslandCore::TitleBarHeightOption TitleBarHeightOption();
        void TitleBarHeightOption(IslandCore::TitleBarHeightOption const& value);
        void SetTitleBar(Windows::UI::Xaml::UIElement const& titleBar);
        Windows::Foundation::Collections::IVector<winrt::Windows::UI::Xaml::UIElement> PassthroughElements();
        void RecomputeDragRegions();

        winrt::IslandCore::WindowBackdropType WindowBackdropType();
        void WindowBackdropType(winrt::IslandCore::WindowBackdropType const& value);

        void Move(int32_t x, int32_t y);
        void Resize(int32_t width, int32_t height);
        void SetPosition(int32_t x, int32_t y, int32_t width, int32_t height);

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
        void OnActivatedChanged(WPARAM activated);
        bool OnClosing();
        void OnClosed();
        void OnCleanWindowResources();
        void OnClosedFromApplication(IInspectable const& sender, IInspectable const& args);
        void OnSizeChanged(int width, int height);
        #pragma endregion

        void SetXamlIslandSize(int width, int height) const;
        void OnContentActualThemeChanged(Windows::UI::Xaml::FrameworkElement const& sender, IInspectable const& args);
        void OnReloadCaptionForegroundResources(bool isLight);
        void OnReloadCaptionAccentColorResourcesWithoutDispatcher();
        void OnSystemColorValuesChanged(Windows::UI::ViewManagement::UISettings const& sender, Windows::Foundation::IInspectable const& e);
        void UpdateExtendsContentIntoTitleBar();
        void UpdateWindowPosition() const;
        void UpdateExtendedFrameSize() const;
        void UpdateWindowTitleBarSize() const;
        void UpdateWindowTitleBarRegions(int width, int height) const;
        void OnTitleBarElementSizeChanged(IInspectable const& sender, Windows::UI::Xaml::SizeChangedEventArgs const& args);
        void OnTitleBarPassthroughElementsChanged(Windows::Foundation::Collections::IObservableVector<Windows::UI::Xaml::UIElement> const& sender, Windows::Foundation::Collections::IVectorChangedEventArgs const& args);

        uint32_t GetTitleBarHeight() const;

		// Message handler for the window
        LRESULT OnNcCalcSize(WPARAM wParam, LPARAM lParam);
        LRESULT OnNcHitTest(POINT pt);

        LRESULT WindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
        LRESULT WindowTitleProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

        template <bool _IsTitleBar> static LRESULT __stdcall WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

        double _MinWidth{};
        double _MinHeight{};
        double _MaxWidth{ std::numeric_limits<double>::infinity() };
        double _MaxHeight{ std::numeric_limits<double>::infinity() };
        winrt::IslandCore::WindowBackdropType _WindowBackdropType{ winrt::IslandCore::WindowBackdropType::None };

        bool _ExtendsContentIntoTitleBar{ false };
        IslandCore::TitleBarHeightOption _TitleBarHeightOption{ IslandCore::TitleBarHeightOption::Standard };
        uint32_t _titleBarMinHeight{ 32 };

        winrt::event_token _ClosedFromApplication{};
        winrt::event_token _TitleBarElementSizeChangedEvent{};
        Windows::Foundation::Collections::IObservableVector<winrt::Windows::UI::Xaml::UIElement> _PassthroughElements{ single_threaded_observable_vector<winrt::Windows::UI::Xaml::UIElement>() };

        Windows::System::DispatcherQueue _dispatcher{ nullptr };
        winrt::event_token _ContentActualThemeChangedEvent{};
        winrt::event_token _ColorValuesChangedEvent{};
        Windows::UI::Xaml::UIElement _titleBarElement{ nullptr };
        Windows::UI::Xaml::Controls::Grid _rootContainer{};
        Windows::UI::Xaml::Controls::ContentPresenter _contentPresenter{};

        // Caption Buttons
        inline static constexpr uint32_t _CaptionButtonWidth = 46;
        void UpdateCaptionButtons();
        void TryInitializeCaptionButtons();
        bool TryGetButtonForPoint(POINT point, int clientWidth, LRESULT& button) const;

        void SetCaptionNormalStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaptionMinMaxPointerOverStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaptionClosePointerOverStyle();

        void SetCaptionMinMaxPressedStyle(Windows::UI::Xaml::Controls::ContentPresenter const& button);
        void SetCaptionClosePressedStyle();

        void SetCaptionMaximized();
        void SetCaptionActivated();
        void SetCaptionNormal();

        void SetCaptionPointerOverOrNormal(bool cond, LRESULT button);
        void SetCaptionPressedOrNormal(bool cond, LRESULT button);

        void SetCaptionPointerOver(LRESULT button);
        void SetCaptionPressed(LRESULT button);
        void SetCaptionReleased();
        void SetCaptionReleased(LRESULT button);

        bool _isActivated{ true };
        bool _isMaximized{ false };
        bool _isTracking{ false };
        bool _isNormal{ false };
        std::optional<LRESULT> _pressedButton{};
        Windows::UI::Xaml::Media::SolidColorBrush _transparentBrush{ nullptr };
        Windows::UI::Xaml::Media::SolidColorBrush _accentBrush{};
        Windows::UI::Xaml::Media::SolidColorBrush _accentLight1Brush{};

        static constexpr Windows::UI::Color _LightForeground{ 0xe4, 0, 0, 0 };
        static constexpr Windows::UI::Color _LightPointerOverForeground{ 0xff, 0, 0, 0 };
        static constexpr Windows::UI::Color _LightPressedForeground{ 0x9e, 0, 0, 0 };

        static constexpr Windows::UI::Color _DarkForeground{ 0xff, 0xff, 0xff, 0xff };
        static constexpr Windows::UI::Color _DarkPointerOverForeground = _DarkForeground;
        static constexpr Windows::UI::Color _DarkPressedForeground{ 0xc5, 0xff, 0xff, 0xff };

        Windows::UI::Xaml::Media::SolidColorBrush _foregroundBrush{};
        Windows::UI::Xaml::Media::SolidColorBrush _foregroundPointerOverBrush{};
        Windows::UI::Xaml::Media::SolidColorBrush _foregroundPressedBrush{};

        Windows::UI::Xaml::Media::SolidColorBrush _closeForegroundPointerOverBrush{ _DarkForeground };
        Windows::UI::Xaml::Media::SolidColorBrush _closeForegroundPressedBrush{ _DarkPressedForeground };

        Windows::UI::Xaml::Media::SolidColorBrush _closeBrush{ Windows::UI::Color{ 0xff, 0xc4, 0x2b, 0x1c } };
        Windows::UI::Xaml::Media::SolidColorBrush _closePressedBrush{ Windows::UI::Color{ 0xff, 0xb3, 0x27, 0x1c } };

        Windows::UI::Xaml::Controls::Canvas _captionButtons{};
        Windows::UI::Xaml::Controls::ContentPresenter _minimizeButton{ nullptr };
        Windows::UI::Xaml::Controls::ContentPresenter _maximizeButton{ nullptr };
        Windows::UI::Xaml::Controls::ContentPresenter _closeButton{ nullptr };

        // Core Members
        HWND _hWnd;
        HWND _hWnd_Xaml_Island;
        HWND _hWnd_TitleBar;
        HWND _hWnd_Core;
        DWORD _styles{};
        UINT _currentDpi{ 0 };

        //IFrameworkApplicationPrivate* _interface{ nullptr };
        winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource _windowXamlSource;
    };
}
namespace winrt::IslandCore::factory_implementation
{
    struct Window : WindowT<Window, implementation::Window>
    {
    };
}
