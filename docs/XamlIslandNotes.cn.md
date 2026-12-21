# Xaml Island 开发笔记

## UWP应用转Xaml Island
在C++/WinRT UWP应用中，将UWP界面转而制作成Xaml Island有两种方法。

第一种方法：将UWP应用转而生成.dll，参考[《在 C++ 桌面（Win32）应用中托管自定义 UWP XAML 控件》](https://learn.microsoft.com/zh-cn/windows/uwp/xaml-islands/host-custom-control-with-xaml-islands-cpp)。

第二种方法：将Xaml Island的核心组件制作为dll，在UWP应用中使用。

第三种方法：将UWP应用和Xaml Island所需的核心代码全部整合在一个项目中，此方法更加复杂。

以下是可能遇到的问题：
1. 修改项目文件。  
在项目文件中修改AppContainerApplication属性为false，DesktopCompatible属性为true，这一步必须，基本相当于脱离UWP应用的管控，我们需要独立使用Xaml Island来托管所有UWP内容。
2. 如果Xaml Island不想与主项目分离，则需要添加扩展SDK引用。  
添加对"WindowsDesktop"扩展SDK的引用，引入Windows.UI.Xaml.Hosting下所有有关Xaml Island的文件头，cppwinrt不会为UWP应用生成完整的投影，必须引入此SDK来生成完整的内容。如果是将Xaml Island核心组件打包成dll，那么主项目可以不使用此扩展SDK。
3. 更改App类的行为。  
在App类构造函数末尾加入Windows.UI.Xaml.Hosting.WindowsXamlManager的初始化，根据文档，调用后会立刻执行OnLaunched，  
参考：_windowXamlManager = winrt\::Windows\::UI\::Xaml\::Hosting\::WindowsXamlManager\::InitializeForCurrentThread();  
此外，在App类中创建窗口不要使用UWP自带的窗口，需要使用已经写好的Xaml Island Window类(不要继承自Windows.UI.Xaml.Window)。    
4. 替换默认的wWinMain。  
在App.h中加入DISABLE_XAML_GENERATED_MAIN的宏定义，用于禁止UWP程序生成自己的wWinMain方法，我们需要使用自己的wWinMain替代此方法，也可以通过额外的脚本替换掉UWP原本生成的入口点方法。  
新建main.cpp文件，或者直接将wWinMain的定义写在别处，wWinMain函数中，调用winrt::init_apartment初始化，随后创建App类，之后需要等待当前线程窗口的消息循环结束。  
参考代码：

        /// ------------------------------------------------
        /// --------------------main.cpp--------------------
        /// ------------------------------------------------
        #include "pch.h"
        #include "App.h"
        int CALLBACK wWinMain(In HINSTANCE hInstance, In_opt HINSTANCE hPrevInstance, In PWSTR lpCmdLine, In int nCmdShow)
        {
            winrt::init_apartment(winrt::apartment_type::single_threaded);
            auto app = winrt::make<winrt::BlankApp1::implementation::App>();
    
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0)
            {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            return 0;
        }

5. 如果将Xaml Island与主项目分离，那么Xaml Island中需要封装好Application类，并提供等待消息循环的函数。例如：

        /// ------------------------------------------------
        /// --------------------main.cpp--------------------
        /// ------------------------------------------------
        #include "pch.h"
        #include "App.h"
        int CALLBACK wWinMain(In HINSTANCE hInstance, In_opt HINSTANCE hPrevInstance, In PWSTR lpCmdLine, In int nCmdShow)
        {
            winrt::init_apartment(winrt::apartment_type::single_threaded);
            auto app = winrt::make<winrt::BlankApp1::implementation::App>();
    
            return app.RunMessageLoop();
        }

6. 应用程序清单。  
对于Xaml Island应用来说，你的应用程序清单需要包含最低18362的Windows版本：
    

        <?xml version="1.0" encoding="utf-8"?>
        <assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
            <assemblyIdentity version="1.0.0.0" name="MyApplication.app"/>
            <trustInfo xmlns="urn:schemas-microsoft-com:asm.v2">
              <security>
                <requestedPrivileges xmlns="urn:schemas-microsoft-com:asm.v3">
                  <!-- UAC 清单选项
                       如果想要更改 Windows 用户帐户控制级别，请使用
                       以下节点之一替换 requestedExecutionLevel 节点。

                  <requestedExecutionLevel  level="asInvoker" uiAccess="false" />
                  <requestedExecutionLevel  level="requireAdministrator" uiAccess="false" />
                  <requestedExecutionLevel  level="highestAvailable" uiAccess="false" />

                      指定 requestedExecutionLevel 元素将禁用文件和注册表虚拟化。
                      如果你的应用程序需要此虚拟化来实现向后兼容性，则移除此
                      元素。
                  -->
                  <requestedExecutionLevel level="asInvoker" uiAccess="false" />
                </requestedPrivileges>
              </security>
            </trustInfo>

            <compatibility xmlns="urn:schemas-microsoft-com:compatibility.v1">
                <application>
                    <!-- Windows 10 -->
                    <supportedOS Id="{8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a}" />

                    <!-- 启用 XAML Islands 的最低Windows版本 -->
                    <maxversiontested Id="10.0.18362.0" />
                    <maxversiontested Id="10.0.22000.0" />
                    <!-- ... -->
                </application>
            </compatibility>

            <application xmlns="urn:schemas-microsoft-com:asm.v3">
                <windowsSettings>
                    <dpiAwareness xmlns="http://schemas.microsoft.com/SMI/2016/WindowsSettings">PerMonitorV2</dpiAwareness>
                    <heapType xmlns="http://schemas.microsoft.com/SMI/2020/WindowsSettings">SegmentHeap</heapType>
                </windowsSettings>
            </application>
            
            <dependency>
              <dependentAssembly>
                <assemblyIdentity
                    type="win32"
                    name="Microsoft.Windows.Common-Controls"
                    version="6.0.0.0"
                    processorArchitecture="*"
                    publicKeyToken="6595b64144ccf1df"
                    language="*"
                  />
              </dependentAssembly>
            </dependency>
        </assembly>

---

## Windows.UI.Xaml.Hosting命名空间特别说明

### 扩展 SDK：WindowsDesktop

Windows.UI.Xaml.Hosting命名空间下存放有关于Xaml Island所需的关键API，而此命名空间在UWP应用下是无法正常生成完整的投影头文件的, 对于C++/WinRT，解决方案是引入一个 **扩展SDK**\: **WindowsDesktop**。  

> 对于项目内的 **引用**，**添加引用**，在 **Universal->扩展** 中可能无法找到此扩展SDK，通常你首先需要找到 **Windows Kits** 的目录，它通常存在于 **Windows Kits\10\Extension SDKs\WindowsDesktop\10.0.XXXXX.0\\**，
此目录下会存在 **DesignTime** 文件夹，内部含有一个 **WindowsDesktop.props**，此扩展SDK对应的位置，
如果不在"C:\Program Files (x86)\Windows Kits"目录下，将会引发一些问题，如果你遇到了这个问题而一直无法添加此扩展SDK，
你大概率需要通过创建一个"符号链接"(mklink)，将对应的路径 **"C:\Program Files (x86)\Windows Kits\10"**，链接到原本的 Windows SDK 的目录。  

> C#/UWP应用使用Xaml Island无需考虑此问题。

在.vcxproj项目文件中加入以下内容以引用"WindowsDesktop":

    <ItemGroup>
        <SDKReference Include="WindowsDesktop, Version=10.0.XXXXX.0" />
    </ItemGroup>

引用了此扩展SDK之后，cppwinrt能正常的生成所有投影头文件。

--- 

## 对WinUI2引用的特殊处理

对于Xaml Island UWP应用来说，使用 WinUI2 需要额外处理，包括需要从 Microsoft.UI.Xaml 的appx中提取 `Microsoft.UI.Xaml.dll` 和 `resources.pri` ，之后对pri资源文件进行整合和修剪。

其中对于 WinUI2 的 `resources.pri` 的资源，可以对其进行修剪处理，修剪过程：
1. 我们需要获取 `resources.pri` 之后，使用 `makepri.exe` 将其转储为XML文件。
2. 修剪过程主要是遍历XML下所有NamedResource节点，NamedResource的name字段包含的以下内容是我们需要修剪的内容 "compact", "Compact", "v1", "rs2", "rs3", "rs4", "rs5" 
也就是说，我们只需保留 `Win10 19H1` 和 `Win11 21H1` 的资源即可，将 `NamedResources` 下的 `Base64Value` 的值替换成 `IA==`，对应Base64的一个空格。

理论上我们可以合并多个Xaml Island程序的PRI资源，并只留一份WinUI2的资源，全部整合为一个PRI文件，随后将多个 Xaml Island 的exe文件放在同一目录，可以显著减少它们占用的总体积。

---

## Xaml Island 主题色不匹配解决方案

Xaml Island中部分弹出窗口的主题色不会跟当前程序匹配，它们默认会始终跟随系统颜色。  
已知的有：ContentDialog, ToolTip, ComboBox的弹出窗口, CommandBar的弹出窗口, NumberBox在SpinButtonPlacement属性为Compact下的调整数字按钮, AutoSuggestBox中显示所有搜索的项目（应该是所有的Popup在Xaml Island上都存在此类问题）。

其中：
1. ContentDialog需要在显示前手动指示RequestedTheme即可。
2. ToolTip的主题跟随机制在Win11上没有异常，所有ToolTip主题色不匹配的情况只会在Win10中出现。
3. ComboBox，以及其他拥有Popup的控件有些的Popup是直接在模板中的，有些则需要在Popup显示之后，通过XamlRoot获取所有打开的Popup来重新调整主题色。
4. 部分控件内部会处理自己的Popup的主题跟随，无需额外处理，如TeachingTip。

如果要在Xaml Island中自定义包含Popup的控件，建议在打开前手动设置Popup的RequestedTheme。

目前可行的解决方案有，所有可能包含Popup的控件中，添加ActualThemeChanged事件，主题色改变时也更改对应的Popup的主题色。 

由于Popup只在打开时可以获取，一种可行的方法是诸如注册ComboBox的DropDownOpened事件，在其中获取到Popup，另一种方案则是通过IControlProtected接口调用GetTemplateChild，直接获取Popup，还有一种方案则是手动实现例如ComboBox的派生类，在内部处理主题色逻辑。

ToolTip的逻辑更加复杂，如果控件本身通过ToolTipService.ToolTip附加属性设置的不是ToolTip控件，例如直接设置一个字符串，UWP会为这种情况创建一个临时的ToolTip对象并缓存，随后作为Popup的Child弹出，直到ToolTip被改变，才会创建新的ToolTip临时对象。如果ToolTip已经是ToollTip控件，则会直接将其作为Popup的Child。  

1. 对于这种情况，第一种方式是在根元素主题色改变时，向下遍历视觉树，查找出所有含有ToolTip附加属性的控件，并设置它们的RequestedTheme，
这种方法比较依赖视觉树，并且更加耗时，在ToolTip本身为字符串是要额外创建ToolTip控件并将字符串设置为其内容，因为这样才能设置RequestedTheme属性，在ToolTip可能更改，或者重置为空的情况下不好处理，除非再次手动遍历。
以NavigationView举例，NavigaitionView中的NavigationViewItem的ToolTip会在展开时被设置为空，收起时会重新设置为项的内容，还需要额外注册PaneOpened/PaneClosed事件。

2. 第二种思路是第一次通过视觉树遍历所有控件，检查每一个其中是否含有ToolTip，如果有就为这个含有ToolTip控件注册事件，每当主题改变就修改ToolTip的主题，但是这种方法比较依赖ToolTip控件的存在，并且本质还是依靠视觉树的遍历，
正常情况下，ToolTip很可能会被直接设置为字符串，此外，如果是在第一次遍历发现ToolTip不是控件，选择创建新的ToolTip控件，并将原来的内容放进ToolTip.Content里，则需要考虑ToolTip再次被修改为字符串的可能，事实上虽然这种情况会很少出现，例如NavigationView中的PaneToggleButton内部就是含有一个ToolTip控件，来反复设置内容。

3. 相对比较方便并且全面的方案则是通过设置附加属性，再通过自定义ToolTip控件的全局样式来实现，其中附加属性如果写在Setter中，则会触发异常，但是这个异常是可以忽略的，也可以直接在异常设置中忽略掉，不会影响正常的运行，
在附加属性更改的事件中，注册Loaded事件（第一次显示的ToolTip会先加载Loaded事件），加载后，获取了ToolTip实例之后，可以直接注册Opened事件，并在其中修改主题色。
假如不反感，也可以通过后台代码获取 `DefaultToolTipStyle` 样式，然后直接对其添加一个额外的Setter去设置附加属性，而不需要重新在Xaml中定义一遍样式。
对于ToolTip来说，没有相关的API能从已经打开的ToolTip去获取到那个**承载**它的控件，此时的ToolTip是作为弹出窗口存在的，一个折中的办法是设置一个全局的提供主题的控件，始终获取这个全局控件的主题给ToolTip。

---

## Xaml Island 自定义标题栏解决方案

### 内部子窗口

我们需要一个子窗口，在主窗口的内部，它的职责是承担标题栏的位置，并且需要接受消息，避免消息被下方Xaml Island直接吞掉。  
子窗口需要指定WS_EX_LAYERED样式，并且需要调用SetLayeredWindowAttributes设置为“不透明”。子窗口收到消息后传递给主窗口，这样主窗口中的WM_NCHITTEST等消息才能正常接受到。  

### 上边框解决方案

在WM_NCCALCSIZE中。先将客户端矩形交给DefWindowProc处理一次，然后将其中的上边框属性还原为旧的，就可以实现只保留上边框1像素的宽度。  
其中对于Win10，需要额外在上边框区域绘制一条黑线来显示系统自带的边框。并且Win10需要显式调用DwmExtendFrameIntoClientArea，将其上间距设置为AdjustWindowRect中获取的矩形的上边距的相反数。  
相当于传入一个正数，这一步是为了解决在Win10情况下窗口在非激活状态下上边框不会显示系统原生边框的情况。

    MARGINS m{};
    if (!_isMaximized)
    {
        RECT frame{};
        AdjustWindowRectExForDpi(&frame, _styles, FALSE, 0, _currentDpi);
        m.cyTopHeight = -frame.top;
    }
    DwmExtendFrameIntoClientArea(_hWnd, &m);

### 最小化/最大化/关闭

对于这三个按钮，可以直接在Xaml Island内定义，由于我们必须返回HTMINBUTTON/HTMAXBUTTON/HTCLOSE来支持Win11的贴靠布局，所以我们需要手动处理WM_(NC)MOUSEMOVE/WM_(NC)LBUTTONDOWN/WM_(NC)LBUTTONUP等这些消息，一一检测指针对应的位置在哪个按钮上，然后手动设置它们对应的按钮的样式。

### 自定义穿透区域

对于想要自定义的穿透区域，直接让鼠标透过标题栏，到达下方的Xaml Island，由于Xaml Island比较特殊，目前已知可行的解决办法只有通过SetWindowRgn函数来规定标题栏子窗口的区域，其他常见的办法都没有用。

---

## 平滑调整窗口大小解决方案

### EnableResizeLayoutSynchronization

> 该未公开的API需主动从user32.dll中加载，序号**2615**。

至少要在IDesktopWindowXamlSourceNative::AttachToWindow之后执行，参数是主窗口hWnd。

原型：

    void WINAPI EnableResizeLayoutSynchronization(HWND hWnd, BOOL enable);

### IFrameworkApplicationPrivate

> IFrameworkApplicationPrivate是一个未公开的接口，在Windows.UI.Xaml.dll中有定义，Windows.UI.Xaml.Application可支持此接口，  
Guid=**B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A**，继承于IInspectable。

Windows.UI.Xaml.pdb 符号文件中的结构原型：

    struct /*VFT*/ Windows::UI::Xaml::IFrameworkApplicationPrivate_vtbl
    {
        HRESULT (__fastcall *QueryInterface)(IUnknown *this, const _GUID *, void **);
        unsigned int (__fastcall *AddRef)(IUnknown *this);
        unsigned int (__fastcall *Release)(IUnknown *this);
        HRESULT (__fastcall *GetIids)(IInspectable *this, unsigned int *, _GUID **);
        HRESULT (__fastcall *GetRuntimeClassName)(IInspectable *this, HSTRING__ **);
        HRESULT (__fastcall *GetTrustLevel)(IInspectable *this, TrustLevel *);
        HRESULT (__fastcall *StartOnCurrentThread)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, Windows::UI::Xaml::IApplicationInitializationCallback *);
        HRESULT (__fastcall *CreateIsland)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, Windows::UI::Xaml::Hosting::IXamlIsland **);
        HRESULT (__fastcall *CreateIslandWithAppWindow)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, IInspectable *, Windows::UI::Xaml::Hosting::IXamlIsland **);
        HRESULT (__fastcall *CreateIslandWithContentBridge)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, IInspectable *, IInspectable *, Windows::UI::Xaml::Hosting::IXamlIsland **);
        HRESULT (__fastcall *RemoveIsland)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, Windows::UI::Xaml::Hosting::IXamlIsland *);
        HRESULT (__fastcall *SetSynchronizationWindow)(Windows::UI::Xaml::IFrameworkApplicationPrivate *this, unsigned __int64);
    };

在C++中可声明为：

    DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
    {
        STDMETHOD(StartOnCurrentThread)(void* callback) PURE;
        STDMETHOD(CreateIsland)(void** island) PURE;
        STDMETHOD(CreateIslandWithAppWindow)(void* app_window, void** island) PURE;
        STDMETHOD(CreateIslandWithContentBridge)(void* owner, void* content_bridge, void** island) PURE;
        STDMETHOD(RemoveIsland)(void* island) PURE;
        STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
    };

或者是这样，因为其他的接口用不上：

    DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
    {
        STDMETHOD(Reversed3)() PURE;
        STDMETHOD(Reversed4)() PURE;
        STDMETHOD(Reversed5)() PURE;
        STDMETHOD(Reversed6)() PURE;
        STDMETHOD(Reversed7)() PURE;
        STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
    };

对于C#：
    
    [GeneratedComInterface, Guid("B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")]
    partial interface IFrameworkApplicationPrivate
    {
        void Reserved0();
        void Reserved1();
        void Reserved2(); // Fill IInspectable vtable
        void Reserved3();
        void Reserved4();
        void Reserved5();
        void Reserved6();
        void Reserved7();
    
        [PreserveSig]
        HRESULT SetSynchronizationWindow(HWND hwnd);
    }

其中：SetSynchronizationWindow方法在VTable的第六个位置，对于C#来说，还需要额外包含IInspectable的VTable。  
注意：IFrameworkApplicationPrivate::SetSynchronizationWindow 应该在WM_SIZE中处理。若在App类中的OnLaunched创建和初始化窗口，可能导致此方法失效。

### WM_SIZE 中的处理流程

1. 通过SetWindowPos更新Xaml Island对应的子窗口句柄的大小。
2. 必须调用**SendMessage/PostMessage**，对窗口句柄对应的**CoreWindow->ICoreWindowInterop**中获取的hWnd发送WM_SIZE消息。
3. 补充第二条，必须调用**PostMessage**而不是**SendMessage**，否则ContentDialog无法在窗口**最大化/恢复**的时候调整到正确的位置。

例如：

    PostMessage(corehWnd, WM_SIZE, wParam, lParam);
    app.try_as<IFrameworkApplicationPrivate>()->SetSynchronizationWindow(hWnd);

缺任何一步都无法实现最终的效果，使用IFrameworkApplicationPrivate::SetSynchronizationWindow可以几乎完全消除窗口调整大小带来的延迟效果，只有极小概率（真的很小）仅会在窗口边缘会出现短暂的闪烁情况，而且大多出现在第一次启动且系统比较卡顿的情况下才会明显看出，但窗口内包含的所有元素不会因为边缘闪烁而导致位置出现抖动。

### 一个复现率极其低的问题

作者曾在自己的电脑上发现，系统运行的某个时间之后，窗口的平滑调整大小这一组私有API全部失效，窗口完全无法平滑的调整大小，反而是极其的卡顿，随后发现同类软件Magpie也出现类似问题，不会在拖动下卡顿的 Visual Studio 也出现了一样的问题，
一开始以为是私有API失效了，尝试对Windows.UI.Xaml.dll的新版和旧版进行逆向，但是并没有发现明显差异，但是随后进一步发现，所有UWP应用都出现了一样的问题，经过重启后所有问题都恢复了，说明这一次事故可能只是简单的显卡驱动的渲染异常，
这些私有API并没有失效，虽然这是一次极其不常见的事故，但是也证明了一件事，UWP应用，同类应用Magpie，甚至是Visual Studio，它们实现的平滑调整窗口大小的视觉效果，应该使用的是同一套的接口，共同指向的底层可能是由DirectX实现的调整窗口大小强制同步。

---

## 窗口背景问题 (System Backdrop)

若要实现窗口背景，最轻量的办法是通过 DwmSetWindowAttribute 函数实现，属性选择 DWMWA_SYSTEMBACKDROP_TYPE，也就是使用系统预设的 Acrylic, Mica/MicaAlt，
亚克力背景是系统默认提供的，可以尝试使用 SetWindowCompositionAttribute 更改（待测试）。 

仅使用 DwmSetWindowAttribute 已经可以让窗口带上 Acrylic/Mica 背景，但是Xaml Island窗口的内部本质是不透明的，不仅是需要为窗口指定 WS_EX_NOREDIRECTIONBITMAP，还需要让内层的Xaml Island手动改为透明，公开接口是 IXamlSourceTransparency。

    DECLARE_INTERFACE_IID_(IXamlSourceTransparency, IInspectable, "06636c29-5a17-458d-8ea2-2422d997a922")
    {
        virtual bool get_IsBackgroundTransparent() PURE;
        virtual void set_IsBackgroundTransparent(bool value) PURE;
    };

> 窗口内部的元素可能加载较慢，可以对内部的元素注册Loaded方法，等待内部元素加载完成，再显示窗口。

实现这个接口的对象是 `Windows.UI.Xaml.Window.Current` ，从此对象获取此接口，然后调用 `set_IsBackgroundTransparent` 设置为 true 即可。
此方法会控制当前线程上的所有窗口背景均变成透明，与其类似的一个API是WinUI2中的 `Microsoft.UI.Xaml.Controls.BackdropMaterial.ApplyToRootOrPageBackground` 附加属性，也可以起到让Xaml Island变透明的效果，但是它需要额外传入一个控件，
通常是直接传入Page对象，如果是一个Button对象，整个窗口还是会全部透明，而那个Button自身的背景色也会变得透明。

---

## 其他问题

### 未记录的问题，关于(C++/CX)

\#error: collection.h requires the /ZW compiler option.  
编译器错误的生成/包含了C++/CX语法的文件，你可能需要删除所有文件重新生成。正常情况下不应该出现此错误，可能是因为创建的不是C++/WinRT UWP桌面应用。

### App 类的注意事项

应用程序对应的App类比较特殊，不要直接写在IDL中声明，如果声明了也不要写构造函数，保持UWP默认的样子即可，可以在IDL中声明继承于哪个类，App.h中不需要声明App的工厂，使用make来创建实例。

C#/UWP应用使用Xaml Island无需考虑此问题。

### overridable 可覆盖的方法

基类中定义可覆盖的方法需要标记为virtual虚函数。

调用可覆盖的方法时，若在lambda表达式中，需要捕获this，随后调用overridable()方法，再调用虚方法。

    auto lambda = [this](auto const& sender, ...)
    {
        overridable().OnSomething(args...);
    };

### WindowsXamlManager 初始化时机

WindowsXamlManager::InitializeForCurrentThread() 出于未知的原因，不能直接在Application派生类的构造函数中调用，派生类需要准备一个类似InitializeXamlManager的方法，
最准确的说，在相同的模块中调用是没有问题的，必须在Application构造函数完成后调用，如果要跨模块调用，则似乎不能在主程序exe以外的dll中调用，
例如直接在Windows.UI.Xaml.Applicaiton的派生类构造函数内调用此方法，并且此派生类是在dll中而不是在主程序的exe中则会引发异常，也不能在OnLaunched方法中调用，必须先调用此方法才会执行Application的OnLaunched方法。
最安全的办法是始终等待Application类构造完成，再调用此方法。

> 此问题只会出现在Xaml Island组件是由C++/WinRT编写的情况下，如果Xaml Island的组件和主项目全部都是C#，似乎不会出现这个问题。

### ContentDialog 注意事项

在Xaml Island中调用ContentDialog时，必须在调用ShowAsync()之前，需要设置ContentDialog的XamlRoot属性，否则ContentDialog将无法显示。 
ContentDialog的样式建议显式设置Style属性而不是直接使用默认Style，不显式设置Style的时候，进入动画可能会消失。

显示ContentDialog之前，最好手动设置RequestedTheme，跟主页面保持一致，否则会默认使用系统主题。

    ContentDialog dialog;
    dialog.XamlRoot(this->XamlRoot());
    dialog.RequestedTheme(this->RequestedTheme());
    dialog.ShowAsync();

### 标题栏深色模式

可以由 DwmSetWindowAttribute 设置。 
根据文档，在 Build 18985 之前的版本 DWMWA_USE_IMMERSIVE_DARK_MODE 的值为19而非20。

### TeachingTip 的使用注意

在WinUI2 Xaml Island中，尽量不要使用TeachingTip控件，在Visual Studio的调试状态下，将TeachingTip的IsOpen更改为true会直接导致崩溃，如果不调试直接运行则不会出现这个错误。  
导致崩溃出现的原因是来自 WinRT originate error - 0x80073D54 : '该进程没有程序包标识符。'，也就是说可能是由于应用未打包出现的错误。  
但是这个崩溃是可以忽略的，在调试状态下直接"继续"就可以忽略这个错误，并能够接着往下运行，也可以直接设置Visual Studio的异常设置，暂时取消掉winrt::hresult_error。  
C#应用不会出现此崩溃。

此外，TeachingTip在Xaml Island中显示的时候，有概率第一帧会先完整显示一次，随后才是从小到大逐渐变化的动画出现，会有造成一个相当明显的卡顿感。  
如果需要修复此问题，一个解决方案是注册Loading事件（TeachingTip没有Opening/Opened [Preview]），然后获取已经打开的Popup，找到TeachingTip对应的那个Popup，先将其设置为不可见，再让动画结束时再重新设置为可见。

关于TeachingTip的另一个问题，如果在TeachingTip显示后关闭它，Xaml Island会自动将焦点赋给第一个控件，例如如果标题栏上方有一个AutoSuggestBox，那么每次关闭TeachingTip，AutoSuggestBox都会收到焦点。   
对于AutoSuggestBox这样的文本框很明显，如果是Button这样的，它们不会显示出别的样式，但是按下Tab键会直接从下一个控件开始，因为此时Tab焦点已经就在这个Button上。  
一个解决方案是在Closed事件中调用::SetFocus(hWnd);并传入主窗口的句柄，如果传入的是NULL，则按下Tab键会没反应，此时焦点不在窗口内。

TeachingTip的源码中有相关的代码，TeachingTip的Popup是内部创建的，而不在模板中，只能在Popup打开的时候尝试获取其引用，这一点与现有代码一致。 
如果从整体看，设置元素焦点是TeachingTip内部的逻辑，那么外部也可以不用额外添加设置焦点的逻辑。

打开时：会判断 IsLightDismissEnabled 属性的值，如果为true，则会设置焦点为内部的第一个可聚焦的元素（从模板元素Container的子元素开始查找）。  
关闭时：会判断关闭原因，如果是通过关闭按钮关闭的，会设置先前的元素为焦点。 

实际情况跟源代码中的逻辑有些不一样。

| 平台 | IsLightDismissEnabled | TeachingTip 内有可聚焦控件 | 自动设置焦点到内部控件 | 关闭后焦点 |
| :---: | :---: | :---: | :---: | :---: |
| Xaml Island | False | - | - | 转移到根元素 |
| Xaml Island | True | 无 | - | 恢复 |
| Xaml Island | True | 有，不手动设置焦点 | False | 恢复 |
| Xaml Island | True | 有，且手动设置焦点 | False | 转移到根元素 |
| WinUI3 | False | - | - | 转移到根元素 |
| WinUI3 | True | 无 | - | 恢复 |
| WinUI3 | True | 有 | True | 转移到根元素 |

总结这些结果有一个规律，只要焦点转移到了TeachingTip的Popupp内部（内部可聚焦控件，也包括点击关闭按钮那一刻），那么关闭时就会转移到根元素，如果没有设置焦点到内部Popup，焦点会恢复。  
> WinUI3 会额外给内部的可聚焦控件设置焦点，Xaml Island则不会。

### Xaml Island 中的Popup位置处理

应该在WM_SIZE WM_MOVING中重新调整Popup的位置，通常需要通过XamlRoot遍历所有Popup，更改CompositeMode属性。

    auto compositeMode = popup.CompositeMode();
    popup.CompositeMode(compositeMode == Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver
        ? Windows::UI::Xaml::Media::ElementCompositeMode::MinBlend
        : Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver);
    popup.CompositeMode(compositeMode);

### Xaml Island 资源字典引用

通常，在 App.xaml 中，最好只添加一个XamlControlsResources，并且最好使用第二代版本的控件，可以避免一些异常。  
如果需要在App.xaml中添加其他资源字典，最好的办法是在App的OnLaunched或派生方法中，手动在Resources.MergedDictionaries中添加资源字典。  
使用上面的方法的前提是要添加的资源字典同时引用了WinUI2中定义的样式和资源，不然会引发崩溃。如果资源字典中没有引用WinUI2中的样式，可以直接在App.xaml中包含。

URI语法："ms-appx:///ProjectName/FilePath.xaml"，示例："ms-appx:///BlankApp1/Styles.xaml"。

### Xaml Island 的PRI资源

对于项目下的(.resw)资源文件，可以使用以下结构，与UWP的结构一致

    /Strings
        /en-US
            /Resources.resw
        /zh-CN
            /Resources.resw
        /...

对于在代码中引用资源，需要获取ResourceLoader。
其中对于获取ResourceLoader必须指定name参数，格式为项目名再加上文件名（不带扩展名）：

    winrt::Windows::ApplicationModel::Resources::ResourceLoader::GetForCurrentView(L"BlankApp1/Resources");

对于PRI资源，我们可以Xbf文件嵌入到PRI文件中，在项目的PropertyGroup中加入以下内容：

    <DisableEmbeddedXbf>false</DisableEmbeddedXbf>

通常来说，建议将所有PRI资源统一合并进 `resources.pri`，即我们只保留一个PRI文件，可能需要的MSBuild代码：

    <!-- 将引用的 pri 合并进 resources.pri -->
    <Target Name="ComputeInputPriFiles" BeforeTargets="_GenerateProjectPriConfigurationFiles">
        <ItemGroup>
            <_PriFile Include="@(PackagingOutputs)" Condition="'%(Extension)' == '.pri' And ('%(Filename)%(Extension)' != '$(ProjectPriFileName)')" />
        </ItemGroup>
    </Target>

此外，`resources.pri` 中 `App.xbf` 文件必须位于 Files 的根节点，否则程序将无法运行，可能需要的MSBuild代码：

    <!-- https://github.com/microsoft/terminal/blob/a2bb3136bb52c253060aa281396dbd12316b33a6/src/cascadia/TerminalApp/TerminalAppLib.vcxproj#L458 -->
    <Target Name="PlaceAppXbfAtRootOfResourceTree" AfterTargets="GetPackagingOutputs">
        <ItemGroup>
            <_RelocatedAppXamlData Include="@(PackagingOutputs)" Condition="'%(Filename)' == 'App' and ('%(Extension)' == '.xaml' or '%(Extension)' == '.xbf')" />
            <PackagingOutputs Remove="@(_RelocatedAppXamlData)" />
            <PackagingOutputs Include="@(_RelocatedAppXamlData)">
                <TargetPath>%(Filename)%(Extension)</TargetPath>
            </PackagingOutputs>
        </ItemGroup>
    </Target>

对于输出目录下的 Xbf Xaml 文件，由于我们已经不需要它们了，前提是选择了将Xbf嵌入进PRI，可以通过以下MSBuild代码，将它们从输出目录下移除：

    <!-- 移除 XBF XAML 文件 -->
    <Target Name="RemoveXamlAndXbfFilesFromLocalCopy" AfterTargets="AddProcessedXamlFilesToCopyLocal">
        <ItemGroup>
            <_XamlFileItemsToRemoveFromAllChild Include="@(_AllChildProjectItemsWithTargetPath)" Condition="'%(Extension)' == '.xaml' or '%(Extension)' == '.xbf'">
                <CopyToOutputDirectory>Never</CopyToOutputDirectory>
            </_XamlFileItemsToRemoveFromAllChild>

            <_AllChildProjectItemsWithTargetPath Remove="@(_XamlFileItemsToRemoveFromAllChild)" />
            <_AllChildProjectItemsWithTargetPath Include="@(_XamlFileItemsToRemoveFromAllChild)" />
        </ItemGroup>
    </Target>

也可以移除掉 WinUI 的用于AcrylicBrush的噪音图片：

    <!-- 移除 WinUI 的噪音文件 -->
    <Target Name="RemoveWinUIAssets" AfterTargets="AddPriPayloadFilesToCopyToOutputDirectoryItems">
        <ItemGroup>
            <_AllChildProjectItemsWithTargetPath Remove="@(_AllChildProjectItemsWithTargetPath)" Condition="$([System.String]::new('%(TargetPath)').StartsWith('Microsoft.UI.Xaml\'))" />
        </ItemGroup>
    </Target>

### Content的内容的注意

在窗口初始化的初步阶段，获取Content之后需要判断是否为nullptr，如果不为空，在某些情况下，需要进一步判断XamlRoot是否为空。

### C#/UWP 使用Xaml Island注意

在C++/WinRT中，我们通过自己定义WinMain函数来实现消息循环，在C#中，我们需要使用 `[STAThread]` 特性来对应C++/WinRT中的 `winrt::init_apartment(winrt::apartment_type::single_threaded);`

    public static class Program
    {
        [global::System.CodeDom.Compiler.GeneratedCodeAttribute("Microsoft.Windows.UI.Xaml.Build.Tasks", " 10.0.26100.8249")]
        [global::System.Diagnostics.DebuggerNonUserCodeAttribute()]
        [global::System.STAThread]
        static int Main(string[] args)
        {
            App app = new();
            return app.RunMessageLoop();
        }
    }

此外，C#需要额外添加同步上下文的初始化，这部分操作建议在Application的OnLaunched方法中完成，C++/WinRT则无需额外操作。

    var context = new DispatcherQueueSynchronizationContext(DispatcherQueue.GetForCurrentThread());
    SynchronizationContext.SetSynchronizationContext(context);

### 应用程序关闭逻辑以及窗口生命周期管理

窗口的生命周期管理也需要额外注意，对于整个应用程序，由于主线程在执行完Application类的启动后去等待消息循环，让主线程，也就是整个程序正常退出的方法是通过 PostQuitMessage 实现。 
较平衡的处理方式是不维护所有窗口的引用计数，而是存储所有窗口的计数，创建Xaml Island窗口后，Application内增加计数器，由计数器负责控制应用程序的生命周期，归零时调用 PostQuitMessage。 
另一种情况是应用程序没有创建任何窗口，例如根据命令行参数执行特定操作，本身就不需要创建窗口，在这种情况下，Application类应该判断并考虑跳过消息循环，直接正常退出进程。 

Xaml Island 窗口类的设计应当考虑一个问题，如果是在栈上创建的 Xaml Island 窗口类对象，脱离作用域后，这个窗口是否应该被自动销毁并释放资源。

    {
        Window window;
        window.Title(L"Title");
    }

通常来说建议选择不会自动销毁，也就是说，Xaml Island 窗口类在创建对象的时候，可以尝试向一个地方"注册"自身的引用，这样即使是在栈上创建的窗口，由于引用注册到全局位置，脱离作用域也不会被销毁。 
所以这说明更好的办法是用Application类或者其他全局管理的类存储所有窗口的引用，并且在尝试关闭整个应用程序时，全局管理类同时应该也处理每个窗口的关闭。 

最好的办法是直接注册事件，而不是注册所有窗口的引用，事件也可以保持引用，获取其所有窗口的对象场景并不多，而且那样需要格外注意生命周期问题。 
通用的思路是窗口创建先注册事件，窗口进入关闭逻辑时，释放相关的资源，并从全局中移除注册的事件。