#include "pch.h"
#include "MainWindow.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

using namespace winrt;
using namespace Windows::UI::Xaml;

namespace winrt::NewIslandCpp::implementation
{
    MainWindow::MainWindow()
    {
        InitializeComponent();
    }
}
