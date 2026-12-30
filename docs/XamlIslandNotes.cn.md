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

实际推断和额外补充：Popup之所以主题色不匹配是因为在Popup本身的RequestedTheme和Popup.Child的RequestedTheme无法传递，导致在大部分情况下都会出现这个问题，因为通常不会显式设置Popup的RequestedTheme，它通常都是Default，
弹出的内容只有Popup.Child弹出，Popup本体不会弹出，相当于只是一个容器，无法让主题色跟随是因为在DesktopWindowXamlSource下还存在一个PopupRoot，所有弹出的Popup.Child都会挂在这个节点下，而这个PopupRoot的RequestedTheme始终都是Default，
而且既然只是Popup.Child挂在PopupRoot下，Popup本身的RequestedTheme其实不影响内部元素的主题，相当于无关，内部的控件的主题色都是继承自PopupRoot。另一个问题是Popup如果已经打开了，此时主题色改变，对应Popup本身的RequestedTheme/ActualTheme改变了，
那么此时弹出的内容的主题反而会跟随Popup本身的主题，以系统默认为浅色为例，Popup打开时，内部元素初始应该是浅色，打开后保持，内部页面主题色设置为深色，让RequestedTheme为Dark，那么此时，弹出的元素中的所有元素会切换为深色，但是只要一关闭再次打开Popup又变回浅色了，
这个机制可能是UWP内部Popup的逻辑，推断Popup打开时，UWP是不会管内部Child的主题的，但是如果Popup实际主题改变，对应原本页面视觉树上主题改变了，那么UWP内部可能会将这个新的主题色同步到已打开的Popup，同步的路径并不是显式设置RequestedTheme，可能是其他内部逻辑。

此外，另一个特殊的控件是TextBlock（或者是只显示字符串的ContentPresenter，其他类型暂时没测试），它的主题色(前景色)，是始终跟随到原本页面的视觉树中的，跟随Popup本身的RequestedTheme及其父元素，而不是跟随PopupRoot，这一点非常特殊，实验阶段经常会看见TextBlock的文字颜色与其他控件颜色不一致。
但是跟其他带有文字的控件又不一样，例如Button中的文字的主题色就是正常的。

尝试总结并推测Popup的规律：

1. 如果要显式设置/固定Popup弹出内容的主题色，应该显式地设置Popup本身的RequestedTheme以及Popup.Child的RequestedTheme。
2. Popup弹出的内容是Popup.Child，而没有带上Popup本身，但是弹出的内容的Parent属性指向的是Popup，实际在视觉树中的父元素是PopupRoot，Popup.Child直接挂在PopupRoot下。
3. Popup本身的RequestedTheme不会影响Popup.Child内部的主题色，如果Popup本身的RequestedTheme是Light，弹出的内容的主题色还是跟随PopupRoot的默认主题色（等同于跟随系统）。
4. Popup本身的RequestedTheme会影响部分文本元素的主题色(前景色)，如TextBlock/ContentPresenter，这些元素的主题色反而不跟随PopupRoot，只跟随原本页面上的主题色。
5. Popup弹出内容若已经打开，在保持打开的情况下，如果Popup本身的实际主题色发生改变，新的主题色会同步到已经打开的弹出内容中，但是如果立刻关闭再次重新打开Popup，主题色又会变回原来的样子，这里的同步可能是UWP内部的处理逻辑，因为弹出内容的RequestedTheme并没有被显式设置，而ActualTheme却改变了。
6. ToolTip本身也是Popup，它也会被挂在PopupRoot下，在Win11上，ToolTip每次弹出都会被显式设置RequestedTheme，所以主题色总是正确的。在Win10上，它的表现则与常规的Popup一致，需要额外的同步/修复逻辑。

这就带来了一种额外的思路，跟全局设置样式类似，并且比直接在全局样式设置附加属性更好，并且把整个应用的全局范围缩小到窗口级别，通过获取窗口的PopupRoot，然后每次保持PopupRoot的RequestedTheme主题同步，就可以保证窗口下所有的Popup弹出内容的主题可控。

---

## Xaml Island 自定义标题栏解决方案

### 内部子窗口

我们需要一个子窗口，在主窗口的内部，它的职责是承担标题栏的位置，并且需要接受消息，避免消息被下方Xaml Island直接吞掉。  
子窗口需要指定WS_EX_LAYERED样式，并且需要调用SetLayeredWindowAttributes设置为“不透明”。子窗口收到消息后传递给主窗口，这样主窗口中的WM_NCHITTEST等消息才能正常接受到。  

### 上边框解决方案

在WM_NCCALCSIZE中。先将客户端矩形交给DefWindowProc处理一次，然后将其中的上边框属性还原为旧的，就可以实现只保留上边框1像素的宽度。  
其中对于Win10，需要额外在上边框区域绘制一条黑线来显示系统自带的边框。并且Win10需要显式调用DwmExtendFrameIntoClientArea，将其上间距设置为AdjustWindowRect中获取的矩形的上边距的相反数。  
相当于传入一个正数，这一步是为了解决在Win10情况下窗口在非激活状态下上边框不会显示系统原生边框的情况。（此段参考来自Magpie）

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

### 边框位置确定

对于右上角三个按钮，WM_NCHITTEST 的返回表示当前确定的是那块区域，返回的值会是HTMINBUTTON/HTMAXBUTTON/HTCLOSE，对于其他区域，通常需要返回HTCAPTION或者HTTOP，
HTTOPLEFT和HTTOPRIGHT可以由系统自动判断，它们在左边框和右边框之外被系统判定，所以WM_NCHITTEST可以不用考虑HTTOPLEFT和HTTOPRIGHT，所以更推荐的办法是只判断点的相对坐标小于边框长度返回HTTOP，而不考虑左上角和右上角，
对于右上角三个按钮，鼠标在三个按钮的区域内，也可能被判定到HTTOP，可能出现鼠标虽然在三个按钮内，但是只要让鼠标比较靠近上边框，WM_NCHITTEST 返回结果是HTTOP（UWP使用的为这种方法），
所以推荐对于三个按钮的区域，不额外判断是否是HTTOP，仅推荐鼠标被包含在上边框内，才返回HTTOP。

### 窗口边框内部机制的判断（补充上边框解决方案）

WM_NCCALCSIZE中通过更改矩形来"确定"客户区的位置，矩形的初始大小是"窗口区"，也就是GetWindowRect得到的结果，左下右三边会存在一个隐形的区域，属于非客户区，用于拖动窗口。而要处理的就是对这个矩形修改，"修改后"的矩形就是"客户区"的绝对坐标。

对于窗口的边框，在Win10和Win11的性质都非常不一样：

对于 Win11:

如果窗口设置了 WS_EX_NOREDIRECTIONBITMAP 样式，并且窗口内部没有渲染元素（带标题栏默认情况），DWM 是会自动在"客户区"的左、下、右三个方向上扩展一个像素的边框（通过WM_NCCALCSIZE去掉标题栏，上边框也有一样的情况），但是这里应该属于 DWM "强行插手"，
因为内层这一像素的额外边框是属于**客户区**的，而外面一像素的边框是属于非客户区的。此外，内层客户区的边框宽度不受DPI的值影响，外层边框会受DPI影响。

上边框是不属于非客户区的，以 WS_EX_NOREDIRECTIONBITMAP 且窗口内没有渲染元素为例，上边框都是属于客户区的，也就是从整体上看，内部一圈的1px边框都是客户区范围，上边框的所有部分都是客户区的，
所以这就出现一个现象，上边框根本不是我们绘制的，是系统自动绘制在客户区的，我们实际拥有的客户区，实际上是一个凹形，左下右系统都留了1像素（默认DPI）的边框，并算在非客户区内，而系统把上边框绘制在了客户区内部，所以我们对客户区的处理，要主动避开这一像素。

为了去掉标题栏，在WM_NCCALCSIZE中，通常在顶部留给非客户区的长度会设置为0，也就是原矩形和新矩形的top字段相等。对于Win11，可以预留0以外的长度，但是如果设置成1这样的值，跟预留高度0没有任何区别，上边框整体还是属于客户区。

对于 Win10:

第一个重要区别就是Win10的边框宽度不受DPI影响，它始终为1像素。此外，Win10不会出现客户区内被 DWM "强行插手"，出现额外绘制1px边框的情况。

Win10中处理WM_NCCALSIZE时，预留给上边框的空间只能为0，如果预留1这样的值，系统会强行绘制最小高度的标题栏，标题栏就无法去除了，所以为了统一Win10和Win11，预留0都是最好的选择。

Win10中拥有的客户区本质上还是一个凹形，相比Win11来说，Win11的行为是在客户端内绘制上边框，但是这个上边框绘制的行为跟其他边框是一致，颜色变化都一致，而Win10中不一样且更复杂，Win10中如果直接效仿Win11中的逻辑，系统依然会把"上边框"绘制到客户区，但是这一个1px的上边框有些不一样，
如果是激活状态，它可以完美呈现，但是如果是非激活状态，或者没有勾选**在标题栏和窗口边框上显示强调色**，这个假上边框默认是白色的，跟其他边框的颜色是不一致的，并且不建议试图自己绘制边框。这里的白色也很值得判断，因为它就是Win10上默认窗口的标题栏的非激活颜色，
所以推断是因为未知的原因，上1px的标题栏被截断，只留下白色部分，而非原生上边框最上1像素的边框，那个边框才是跟其他边框都同步变化的。

这个问题的解决办法也非常巧妙，让系统重新把原生的标题栏强行塞入客户区，这样对于客户区来说，最上面那1px的上边框，就是系统原生的上边框，我们只需要像Win11中处理的那样，避开这一像素就可以了。

关键函数是：**DwmExtendFrameIntoClientArea**。 这是用于扩展非客户区的函数，传入参数是句柄即MARGINS结构体的指针，左、下、右扩展的长度都可以跟系统建议的一致，使用**AdjustWindowRectExForDpi**获取系统推荐值，重点在上边框，将MARGINS的cyTopHeight成员字段设置成**2**。
实测数值2是影响最小的。如果设置成1，上边框会直接消失，变成彻底的凹形，设置的数值大了，虽说没有多少影响，但是会让多余的内容绘制到客户区，所以2也是代价最小的值，只会有一条白线绘制到客户区，而最上面那1px的边框，就是需要的原生边框。
此后就能正常像Win11中处理，避开这一像素，但是需要留意Win10中的边框是不受DPI影响的，所以它的高度始终为1。

此外，这个默认的"白色"上边框既然大概率就是原生标题栏的一部分，那么它应该是可通过相关的 dwmapi 以及 uxtheme 函数设置成深色主题，例如设置 DWMWA_USE_IMMERSIVE_DARK_MODE 属性，实测确实如此。

Win10和Win11处理的共同点是上边框都是完全属于客户区的，都要避开上边框的像素给系统处理。

### 边框颜色动态更新

Windows 个性化设置中有一个选项是 **在标题栏和窗口边框上显示强调色** ，在Win10的设置中是 **在以下区域显示主题色** - **标题栏和窗口边框** ，如果勾选了这个选项，那么标题栏和边框的颜色会跟随系统主题色变化而变化，如果没有勾选，那么标题栏和边框的颜色始终是灰色的。
UWP应用都有一个共同点，运行时如果通过设置更改这个选项，那么会立即应用到自己扩展的标题栏上，而在自己绘制的标题栏上，我们需要手动处理这个选项，也就是当此选项改变时，更新自己绘制的标题栏按钮。

当这个选项改变时，系统会发送 **WM_SETTINGSCHANGE** 消息，wParam=0，lParam=L"ImmersiveColorSet" ，lParam指向的字符串可能是内部使用的，因为根据文档wParam应该对应SystemParametersInfo的uiAction参数，但是这里为0，我们可以在窗口中选择处理这个消息，
要获取此选项的值时，最推荐的办法是直接读取注册表，这个值在注册表中的路径为 **HKEY_CURRENT_USER\Software\Microsoft\Windows\DWM** 下的 **ColorPrevalence** 键，类型是 **REG_DWORD** ，如果值为 **1** ，说明勾选了这个选项，为 **0** 则没有勾选这个选项。

使用注册表是最推荐的办法，因为这个设置的选项对应的注册表位置是公开的，而且我们只需要获取其开关状态而不是具体的颜色值，并且这个值没有办法通过SystemParametersInfo获取。  
也有其他未公开的办法获取此值，但是都不推荐。

> 同类型的设置 **在"开始"和任务栏上显示重点颜色** ，也在注册表中，位置是 **HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Themes\Personalize** ，下的 **ColorPrevalence** 键。

| 模块 | 序号 | 入口点 |
| :---: | :---: | :---: |
| dwmapi.dll | 127 | DwmGetColorizationParameters |
| uxtheme.dll | 94 | GetImmersiveColorSetCount |
| uxtheme.dll | 95 | GetImmersiveColorFromColorSetEx |
| uxtheme.dll | 96 | GetImmersiveColorTypeFromName |
| uxtheme.dll | 98 | GetImmersiveUserColorSetPreference |

---

## Xaml Island 中的资源处理及 MSBuild 自动化

### Xaml Island 资源字典引用

通常，在 App.xaml 中，最好只添加一个XamlControlsResources，并且最好使用第二代版本的控件，可以避免一些异常，也能提供更好的性能。  
如果需要在App.xaml中添加其他资源字典，最好的办法是在App的OnLaunched或派生方法中，手动在Resources.MergedDictionaries中添加资源字典。  
使用上面的方法的前提是要添加的资源字典同时引用了WinUI2中定义的样式和资源，不然可能会引发崩溃。如果资源字典中没有引用WinUI2中的样式，可以直接在App.xaml中包含。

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

    DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, ::IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
    {
        STDMETHOD(StartOnCurrentThread)(void* callback) PURE;
        STDMETHOD(CreateIsland)(void** island) PURE;
        STDMETHOD(CreateIslandWithAppWindow)(void* appWindow, void** island) PURE;
        STDMETHOD(CreateIslandWithContentBridge)(void* owner, void* contentBridge, void** island) PURE;
        STDMETHOD(RemoveIsland)(void* island) PURE;
        STDMETHOD(SetSynchronizationWindow)(HWND hwnd) PURE;
    };

或者是这样，因为其他的接口用不上：

    DECLARE_INTERFACE_IID_(IFrameworkApplicationPrivate, ::IInspectable, "B3AB45D8-6A4E-4E76-A00D-32D4643A9F1A")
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

### 多窗口情况

多窗口实现调整大小同步会比较复杂，核心关键点在于，想要让当前窗口调整大小的时候同步，必要条件是这个窗口必须是CoreWindow的父窗口，但是我们只有一个CoreWindow实例，所以要反复设置CoreWindow为其他窗口的子窗口，不同的窗口之间可以复用IFrameworkApplicationPrivate接口，
此外每个窗口都要调用EnableResizeLayoutSynchronization开启同步，一个简单的思路是在每个窗口激活的时候将其设置为CoreWindow的父窗口，并且此外需要额外注意，窗口销毁前必须要转移CoreWindow的父窗口，不能在WM_DESTROY中处理，必须在DestroyWindow之前转移，如果不转移，或者转移的时机晚了，CoreWindow会连同父窗口一起销毁。

通常可以存储所有窗口的集合，一个窗口销毁后，立刻将CoreWindow设置为其中任意一个窗口为子窗口，随后会转移到那个新激活的窗口，另一种方式是销毁前直接将CoreWindow的父窗口设置成nullptr（等同于桌面窗口），实测这种方式可行，再次激活其他窗口时CoreWindow也会成为那个窗口的子窗口，
这么做通常可以省去维护一个集合的工作，CoreWindow在全程序内都不能被意外销毁，若CoreWindow销毁，剩下的所有Xaml Island界面会直接停止绘制，此时拖动窗口也不会有新的内容绘制。

    SetParent(corehWnd, nullptr);
    DestroyWindow(hWnd);

### 其他影响

有的时候显卡渲染可能出现异常，让窗口调整大小时内容呈现异常，窗口内容不会刷新，但是出现的概率很小，这种情况出现后，使用了这类窗口同步的API，包括UWP应用，甚至Visual Studio，原本的帧同步都会失效。

---

## 窗口背景问题 (System Backdrop)

若要实现窗口背景，最轻量的办法是通过 DwmSetWindowAttribute 函数实现，属性选择 DWMWA_SYSTEMBACKDROP_TYPE，也就是使用系统预设的 Acrylic, Mica/MicaAlt，
亚克力背景是系统默认提供的，可以尝试使用 SetWindowCompositionAttribute 更改（待测试）。 

仅使用 DwmSetWindowAttribute 已经可以让窗口带上 Acrylic/Mica 背景，但是Xaml Island窗口的内部本质是不透明的，不仅是需要为窗口指定 WS_EX_NOREDIRECTIONBITMAP，还需要让内层的Xaml Island手动改为透明，公开接口是 IXamlSourceTransparency。

    DECLARE_INTERFACE_IID_(IXamlSourceTransparency, ::IInspectable, "06636c29-5a17-458d-8ea2-2422d997a922")
    {
        virtual bool get_IsBackgroundTransparent() PURE;
        virtual void set_IsBackgroundTransparent(bool value) PURE;
    };

> 窗口内部的元素可能加载较慢，可以对内部的元素注册Loaded方法，等待内部元素加载完成，再显示窗口。

实现这个接口的对象是 `Windows.UI.Xaml.Window.Current` ，从此对象获取此接口，然后调用 `set_IsBackgroundTransparent` 设置为 true 即可。
此方法会控制当前线程上的所有窗口背景均变成透明，与其类似的一个API是WinUI2中的 `Microsoft.UI.Xaml.Controls.BackdropMaterial.ApplyToRootOrPageBackground` 附加属性，也可以起到让Xaml Island变透明的效果，但是它需要额外传入一个控件，
通常是直接传入Page对象，如果是一个Button对象，整个窗口还是会全部透明，而那个Button自身的背景色也会变得透明。

SetWindowCompositionAttribute 函数的使用必须谨慎考虑，会严重破坏窗口调整大小的同步效果，让拖拽出现明显延迟，Microsoft的官方文档不推荐使用此API的原因是声称 **存在效率问题** ，这个问题确实是存在的。
所以几乎不会使用 SetWindowCompositionAttribute 函数自定义窗口的背景，而使用 DwmSetWindowAttribute 函数本身只能设置系统预设的 Acrylic/Mica/MicaAlt，无法自定义颜色。其中Acrylic的配色也无法自己更改。

所以如果要使用 Acrylic，最推荐的办法只有 UWP 本身的 AcrylicBrush 是最稳定的办法，因为另一方面，DWMWA_SYSTEMBACKDROP_TYPE 属性值在 22621 及以上版本才会支持，低版本的系统不支持这个属性值。

使用 Mica 材料则只能通过 DwmSetWindowAttribute 设置，又因为 DWMWA_SYSTEMBACKDROP_TYPE 只在 22621 及以上版本才会支持，这就导致 22000-22621 这个中间段的 Win11 没有可靠路径最轻量的使用 Mica。

Windows App SDK 提供了非常自由的Acrylic/Mica材料，可自定义颜色和其他属性，但相对的也要引入运行时，所以想要尽可能 **轻量** 的使用 Acrylic/Mica，只能使用系统预设，也就是设置 DWMWA_SYSTEMBACKDROP_TYPE 值。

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

> 此问题只会出现在Xaml Island组件是由C++/WinRT编写的情况下，如果Xaml Island的组件和主项目全部都是C#，**似乎**不会出现这个问题。

### ContentDialog 注意事项

在Xaml Island中调用ContentDialog时，必须在调用ShowAsync()之前，需要设置ContentDialog的XamlRoot属性，否则ContentDialog将无法显示。 
ContentDialog的样式建议显式设置Style属性而不是直接使用默认Style，不显式设置Style的时候，进入动画可能会消失。

显示ContentDialog之前，最好手动设置RequestedTheme，跟主页面保持一致，否则会默认使用系统主题。

    ContentDialog dialog;
    dialog.XamlRoot(this->XamlRoot());
    dialog.RequestedTheme(this->RequestedTheme());
    dialog.ShowAsync();

### 标题栏深色模式

可以由 DwmSetWindowAttribute 设置属性 DWMWA_USE_IMMERSIVE_DARK_MODE。 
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

### Xaml Island 中的DPI处理问题

DPI动态更新时，XAML Island 本身的布局可能不一定会完全更新，DPI更改后，Xaml Island内部元素"看上去"可能已经布局完成了，但是此时是存在整体都轻微模糊的阶段，部分矩形周围可能出现模糊，并且这个现象后续会消失，
可能调整窗口大小的时候整体模糊消失，也可能过一段时间就自然消失了，往后，如果此时极其轻微的拖动窗口，调整即使1像素的大小，
整个XAML布局都可能再次出现微调，一些元素可能出现大约1像素的微调。此外在有的情况下，部分控件一直都不会意识到自己的布局错了，有时可通过一次**最大化**更新状态，例如以下代码：

    <Grid>
        <Grid.ColumnDefinitions>
            <ColumnDefinition Width="Auto" />
            <ColumnDefinition Width="Auto" />
            <ColumnDefinition Width="Auto" />
        </Grid.ColumnDefinitions>
    
        <Rectangle Width="46" Height="32" Opacity="0.6" Fill="Red" />
        <Rectangle Grid.Column="1" Width="46" Height="32" Opacity="0.6" Fill="Green" />
        <Rectangle Grid.Column="2" Width="46" Height="32" Opacity="0.6" Fill="Blue" />
    </Grid>

如果将系统缩放从100%更新到125%，对应DPI从96改为120，那么绿色矩形和蓝色矩形之间会出现一条颜色不一样的竖线，这是因为蓝色矩形的布局不正确，向左偏移了一格，跟绿色矩形重叠了。
这是因为宽度为46的矩形，在125%的缩放下，实际宽度应该为46.4，因为46会缩放到57.5，需要对齐到58 (46.4 * 1.25)，所以正常来说，蓝色矩形的偏移量应该是92.8，但是此时的偏移量并没有改变，还是旧值92，
92会在125%的情况下缩放到115，而正常情况应该是92.8，应该被缩放到116，恰好偏差1像素，导致蓝色区域向左偏移1像素与绿色区域重叠。

不知道是否是只有 Xaml Island 存在此问题，WinUI3对于DPI的处理在某些情况下是单纯的缩放，窗口整体都很模糊。

### Xaml Island 中的Popup位置处理

应该在WM_SIZE WM_MOVING中重新调整Popup的位置，通常需要通过XamlRoot遍历所有Popup，更改CompositeMode属性。

    auto compositeMode = popup.CompositeMode();
    popup.CompositeMode(compositeMode == Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver
        ? Windows::UI::Xaml::Media::ElementCompositeMode::MinBlend
        : Windows::UI::Xaml::Media::ElementCompositeMode::SourceOver);
    popup.CompositeMode(compositeMode);

### Content的内容的注意

在窗口初始化的初步阶段，获取Content之后需要判断是否为nullptr，如果不为空，在初始化阶段时，如果要使用XamlRoot，还需要进一步判断XamlRoot属性是否为空。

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

窗口在创建的时候会出现一个现象，WM_GETMINMAXINFO 消息会在 WM_NCCREATE 之前出现，这一个 WM_GETMINMAXINFO 基本没办法处理，因为此时没有还没有收到创建窗口传入的自定义参数（通常是对象指针）。

Xaml Island 窗口类的设计应当考虑一个问题，如果是在栈上创建的 Xaml Island 窗口类对象，脱离作用域后，这个窗口是否应该被自动销毁并释放资源。

    {
        Window window;
        window.Title(L"Title");
        window.Activate();
    }

通常来说建议选择不会自动销毁，也就是说，Xaml Island 窗口类在创建对象的时候，可以尝试向一个地方"注册"自身的引用，这样即使是在栈上创建的窗口，由于引用注册到全局位置，脱离作用域也不会被销毁。 
所以这说明更好的办法是用Application类或者其他全局管理的类存储所有窗口的引用，并且在尝试关闭整个应用程序时，全局管理类同时应该也处理每个窗口的关闭。 

可以考虑直接注册带强引用的事件，而不是注册所有窗口对象的引用，事件也可以保持强引用，获取其所有窗口的对象场景并不多，而且那样需要格外注意生命周期问题。 
通用的思路是窗口创建先注册事件，窗口进入关闭逻辑时，释放相关的资源，并从全局中移除注册的事件（这一步建议最后，因为可能是最后一个强引用，此后不能再对this解引用）。 

不要在 WM_DESTROY 中释放XAML相关的资源，例如关闭 DesktopWindowXamlSource 对象，否则在此期间窗口可能重复收到一条或多条 WM_ACTIVATE 消息，出现此现象的原因还未知，WM_DESTROY 消息强烈建议直接交给系统处理。 
如果释放 XAML 资源在 DestroyWindow 前面，通常能避免出现多次 WM_ACTIVATE，一个例外是在此之前调用ShowWindow隐藏窗口，会导致系统"有概率地"发出 WM_ACTIVATE 消息，这里的"有概率"是一个完全不确定的因素，应当避免它。 
如果释放 XAML 资源在 DestroyWindow 后面，可能会出现引发两次 Windows.UI.dll 的内部HRESULT错误，实测多次没有出现明显内存泄露等原因，可以推断通常影响不大，是推荐的一种办法。

由于在 DestroyWindow 的过程中释放 XAML 资源，一个严重的问题是这几乎每次都会导致重复收到 WM_ACTIVATE，这与前面提及的"在窗口激活时设置成CoreWindow的父窗口"需要**特别**注意，若处理不当会直接让CoreWindow挂在即将销毁的窗口下，导致后续所有窗口都处于假死状态。