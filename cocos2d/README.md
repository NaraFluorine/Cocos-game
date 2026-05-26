<img src="http://www.cocos2d-x.org/attachments/801/cocos2dx_portrait.png" width=200>


cocos2d-x
=========

|Win32|Others|
| ----|------|
[![Build status](https://ci.appveyor.com/api/projects/status/nlgirox464j6ldg5/branch/v3?svg=true)](https://ci.appveyor.com/project/minggo/cocos2d-x/branch/v3)|[![Build Status](https://travis-ci.org/cocos2d/cocos2d-x.svg?branch=v3)](https://travis-ci.org/cocos2d/cocos2d-x)


[cocos2d-x][1] is a multi-platform framework for building 2d games, interactive books, demos and other graphical applications.
It is based on [cocos2d-iphone][2], but instead of using Objective-C, it uses C++.
It works on iOS, Android, OS X, Windows, Linux and Web platforms.

**Cocos2d-x Framework Architecture**:

![](docs/framework_architecture.jpg "")

cocos2d-x is:

  * Fast
  * Free
  * Easy to use
  * Community supported

Git user attention
-----------------------

1. Clone the repo from GitHub.

         $ git clone https://github.com/cocos2d/cocos2d-x.git

2. After cloning the repo, please execute `download-deps.py` to download and install dependencies.

         $ cd cocos2d-x
         cocos2d-x $ python download-deps.py

3. After running `download-deps.py`.

         cocos2d-x $ git submodule update --init

Download stable versions
-----------------------

* [Cocos2d-x stable versions](http://www.cocos2d-x.org/download)
* [Cocos2d-JS Lite version](http://www.cocos2d-x.org/filecenter/jsbuilder)

How to start a new game
-----------------------

1. Download the code from [cocos2d download site][4] or clone this repo (instructions above)
2. Run `setup.py`
3. Run the `cocos` script

Example:

    $ cd cocos2d-x
    $ ./setup.py
    $ source FILE_TO_SAVE_SYSTEM_VARIABLE
    $ cocos new MyGame -p com.your_company.mygame -l cpp -d NEW_PROJECTS_DIR
    $ cd NEW_PROJECTS_DIR/MyGame

You can also create a JS project or Lua project with `-l js` or `-l lua`.

### Build and run a new project for Android ###

Cocos2d-x supports Android Studio. Simple open the `proj.android` directory from within the Android Studio environment. More information can be found in our [documentation](http://www.cocos2d-x.org/docs/cocos2d-x/en/installation/Android-Studio.html).
   
### Build and run a new project for iOS ###

    $ cocos run -p ios

### Build and run a new project for OSX ###

    $ cocos run -p mac

### Build and run a new project for Linux ###

If you never run cocos2d-x on Linux, you need to install all dependencies by the
script in **cocos2d/build/install-deps-linux.sh**

    $ cd cocos2d-x/build
    $ ./install-deps-linux.sh

Then

    $ cd NEW_PROJECTS_DIR/MyGame
    $ cocos run -p linux

Run

    $ bin/MyGame

### Build and run new project for win32 ###

    $ cocos run -p win32

### Build and run new project for web ###

Only JS project can be published to web platforms, so you will need to create a JS project first:

    $ cocos new -l js WebGame

Then you can run your game in a web browser:

    $ cocos run -p web

Or you can publish your game to `publish/html5/` folder:

    $ cocos run -p web -m release [--advanced]

Using CMake
--------------------------------

Cocos2d-x supports CMake, a cross-platform build system. Example usage:

    $ cd cocos2d-x
    $ mkdir cmake-build && cd cmake-build
    $ cmake ..

* [Detail CMake Guide](cmake/README.md)

Documentations and samples
-------------
* [All Docs in a single place!](http://cocos2d-x.org/docs/)
* [Online API Reference](http://cocos2d-x.org/docs/api-ref/index.html) _Note that Cocos2d-x, Cocos2d-JS and Cocos Creator have different API set_
* [Programmers Guide](http://cocos2d-x.org/docs/programmers-guide/2/index.html)
* [Latest Release Note](https://github.com/cocos2d/cocos2d-x/blob/v3/docs/RELEASE_NOTES.md)
* [Changelog](https://github.com/cocos2d/cocos2d-x/blob/v3/CHANGELOG)

Main features
-------------
   * Scene management (workflow)
   * Transitions between scenes
   * Sprites and Sprite Sheets
   * Effects: Lens, Ripple, Waves, Liquid, etc.
   * Actions (behaviours):
     * Transformation Actions: Move, Rotate, Scale, Fade, Tint, etc.
     * Composable actions: Sequence, Spawn, Repeat, Reverse
     * Ease Actions: Exp, Sin, Cubic, Elastic, etc.
     * Misc actions: CallFunc, OrbitCamera, Follow, Tween
   * Basic menus and buttons
   * Integrated with physics engines: [Box2d][5] and [Chipmunk][6]
   * Particle system
   * Skeleton Animations: [Spine][7] and Armature support
   * Fonts:
     * Fast font rendering using Fixed and Variable width fonts
     * Support for .ttf fonts
   * Tile Map support: Orthogonal, Isometric and Hexagonal
   * Parallax scrolling
   * Motion Streak
   * Render To Texture
   * Touch/Accelerometer on mobile devices
   * Touch/Mouse/Keyboard on desktop
   * Sound Engine support (CocosDenshion library) based on OpenAL
   * Integrated Slow motion/Fast forward
   * Fast and compressed textures: PVR compressed and uncompressed textures, ETC1 compressed textures, and more
   * Resolution Independent
   * Language: C++, with Lua and JavaScript bindings
   * Open Source Commercial Friendly(MIT): Compatible with open and closed source projects
   * OpenGL ES 2.0 (mobile) / OpenGL 2.1 (desktop) based

Build Requirements
------------------

* Mac OS X 10.7+, Xcode 8+
* or Ubuntu 14.04+, CMake 3.1+
* or Windows 7+, VS 2015
* Python 2.7.5+(NOT Python 3)
* NDK r16+ is required to build Android games
* Android Studio 3.0.0+ to build Android games(tested with 3.0.0)
* JRE or JDK 1.6+ is required for web publishing

Runtime Requirements
--------------------
  * iOS 8.0+ for iPhone / iPad games
  * Android 3.0.0+ for Android
  * OS X v10.9+ for Mac games
  * Windows 7+ for Win games
  * Modern browsers and IE 9+ for web games

Running Tests
--------------------

Select the test you want from Xcode Scheme chooser.

* Cocos Console

```
// Enter cpp test folder
cd tests/cpp-tests
// Or enter js test folder
cd tests/js-tests
// Or enter lua test folder
cd tests/lua-tests

// Compile or run test case
cocos compile -p ios|mac|android|win32|win8_1|metro|web -m debug|release
cocos run -p ios|mac|android|win32|win8_1|metro|web -m debug|release
```

* For OS X / iOS

```
$ cd cocos2d-x/build
$ open cocos2d_tests.xcodeproj
```

* For Linux

```
$ cd cocos2d-x/build
$ ./install-deps-linux.sh
$ mkdir linux-build
$ cd linux-build
$ cmake ../..
```

Run Samples

```
$ bin/Debug/cpp-empty-test/cpp-empty-test
or
$ bin/Debug/lua-empty-test/lua-empty-test
```

> You may meet building errors when building libGLFW.so. It is because libGL.so directs to an error target, you should make it to direct to a correct one. `install-deps-linux.sh` only has to be run once.

* For Windows

Open the `cocos2d-x/build/cocos2d-win32.sln`

* For Android

```
$ cd cocos2d-x/build
$ python ./android-build.py cpp-empty-test -p 14
$ adb install ../tests/cpp-empty-test/proj.android/bin/CppEmptyTest-debug.apk
```

Then click item on Android device to run tests. Available value of `-p` is the API level, cocos2d-x supports from level 14.

Or you can import the project located at `tests/cpp-empty-test/proj.android` using Android Studio 3.0.0+.

Learning Resources
--------------------------------

* [Programmers Guide](http://cocos2d-x.org/docs/programmers-guide/2/index.html)
* [Sonar Systems Videos](https://www.youtube.com/user/sonarsystemslimited/search?query=cocos2d-x)
* [Android Fundamentals](https://developer.android.com/guide/components/fundamentals.html)
* [Make School Tutorials](https://www.makeschool.com/tutorials/)
* [Games From Scratch](http://www.gamefromscratch.com/page/Cocos2d-x-CPP-Game-Programming-Tutorial-Series.aspx)
* [Cocos2d sample games](https://github.com/cocos2d/cocos2d-x-samples)

Spreading the word!
--------------------------------
You can help us spread the word about cocos2d-x! We would surely appreciate it!

* Talk about us on Facebook! Our [Facebook Page](https://www.facebook.com/cocos2dx/)
* Tweet, Tweet! Our [Twitter](https://twitter.com/cocos2dx)
* Read our [Blog](http://blog.cocos2d-x.org/) and promote it on your social media.
* Become a [Regional Coordinator](http://discuss.cocos2d-x.org/t/we-need-regional-coordinators/24104)

See what we are planning!
--------------------------------
You can see exactly what we are planning to do with the Cocos family of products.

* [Cocos2d-x roadmap](https://trello.com/b/Np6obnuE/cocos2d-x-roadmap)

Where to get help
--------------------------------

* [English Forums](http://discuss.cocos2d-x.org)
* [中文社区](http://forum.cocos.com/c/cocos2d-x)
* [Bug Tracker](https://github.com/cocos2d/cocos2d-x/issues)
* [API Reference](http://cocos2d-x.org/docs/api-ref/index.html).
* [Latest Release Note](https://github.com/cocos2d/cocos2d-x/blob/v3/docs/RELEASE_NOTES.md)
* [Changelog](https://github.com/cocos2d/cocos2d-x/blob/v3/CHANGELOG)
* IRC. We are in [Freenode](https://webchat.freenode.net/) in the _#cocos2d_ channel
* `cpp-tests` project. This project is our basis for testing. Use this project to
learn how we implement the functionality of the engine. This project is located in
__cocos2d-x_root/build.__

Contributing to the Project
--------------------------------

Cocos2d-x is licensed under the [MIT License](https://opensource.org/licenses/MIT). We welcome participation!

Did you find a bug? Do you have feature request? Do you want to merge a feature?

  * [contributing to cocos2d-x][8]

Contact us
----------

   * Forum: [http://discuss.cocos2d-x.org][9]
   * Twitter: [http://www.twitter.com/cocos2dx][10]
   * Weibo: [http://t.sina.com.cn/cocos2dx][11]

[1]: http://www.cocos2d-x.org "cocos2d-x"
[2]: http://www.cocos2d-iphone.org "cocos2d for iPhone"
[3]: http://www.cocos2d-x.org/projects/cocos2d-x/wiki/Download
[4]: http://www.cocos2d-x.org/download/version#Cocos2d-x
[5]: http://www.box2d.org "Box2D"
[6]: http://www.chipmunk-physics.net "Chipmunk2D"
[7]: http://esotericsoftware.com/ "http://esotericsoftware.com/"
[8]: https://github.com/cocos2d/cocos2d-x/blob/v3/CONTRIBUTING.md
[9]: http://discuss.cocos2d-x.org "http://discuss.cocos2d-x.org"
[10]: http://www.twitter.com/cocos2dx "http://www.twitter.com/cocos2dx"
[11]: http://t.sina.com.cn/cocos2dx "http://t.sina.com.cn/cocos2dx"





这是将您提供的 `README.md` 文件翻译成中文的版本：

---

<img src="http://www.cocos2d-x.org/attachments/801/cocos2dx_portrait.png" width=200>


cocos2d-x
=========

|Win32|其他平台|
| ----|------|
[![构建状态](https://ci.appveyor.com/api/projects/status/nlgirox464j6ldg5/branch/v3?svg=true)](https://ci.appveyor.com/project/minggo/cocos2d-x/branch/v3)|[![构建状态](https://travis-ci.org/cocos2d/cocos2d-x.svg?branch=v3)](https://travis-ci.org/cocos2d/cocos2d-x)


[cocos2d-x][1] 是一个用于构建2D游戏、交互式书籍、演示程序和其他图形化应用程序的多平台框架。
它基于 [cocos2d-iphone][2]，但使用 C++ 而非 Objective-C。
它可以在 iOS、Android、OS X、Windows、Linux 和 Web 平台上运行。

**Cocos2d-x 框架架构**：

![](docs/framework_architecture.jpg "")

cocos2d-x 是：

  * 快速的
  * 免费的
  * 易于使用的
  * 社区支持的

Git 用户须知
-----------------------

1. 从 GitHub 克隆仓库。

         $ git clone https://github.com/cocos2d/cocos2d-x.git

2. 克隆仓库后，请执行 `download-deps.py` 来下载并安装依赖项。

         $ cd cocos2d-x
         cocos2d-x $ python download-deps.py

3. 运行 `download-deps.py` 之后。

         cocos2d-x $ git submodule update --init

下载稳定版本
-----------------------

* [Cocos2d-x 稳定版本](http://www.cocos2d-x.org/download)
* [Cocos2d-JS Lite 版本](http://www.cocos2d-x.org/filecenter/jsbuilder)

如何开始一个新游戏
-----------------------

1. 从 [cocos2d 下载站点][4] 下载代码或克隆此仓库（见上方说明）
2. 运行 `setup.py`
3. 运行 `cocos` 脚本

示例:

    $ cd cocos2d-x
    $ ./setup.py
    $ source FILE_TO_SAVE_SYSTEM_VARIABLE
    $ cocos new MyGame -p com.your_company.mygame -l cpp -d NEW_PROJECTS_DIR
    $ cd NEW_PROJECTS_DIR/MyGame

你也可以使用 `-l js` 或 `-l lua` 来创建 JS 项目或 Lua 项目。

### 为 Android 构建并运行新项目 ###

Cocos2d-x 支持 Android Studio。只需在 Android Studio 环境中打开 `proj.android` 目录即可。更多信息请参考我们的[文档](http://www.cocos2d-x.org/docs/cocos2d-x/en/installation/Android-Studio.html)。

### 为 iOS 构建并运行新项目 ###

    $ cocos run -p ios

### 为 OSX 构建并运行新项目 ###

    $ cocos run -p mac

### 为 Linux 构建并运行新项目 ###

如果你从未在 Linux 上运行过 cocos2d-x，你需要使用位于 **cocos2d/build/install-deps-linux.sh** 的脚本安装所有依赖项。

    $ cd cocos2d-x/build
    $ ./install-deps-linux.sh

然后

    $ cd NEW_PROJECTS_DIR/MyGame
    $ cocos run -p linux

运行

    $ bin/MyGame

### 为 win32 构建并运行新项目 ###

    $ cocos run -p win32

### 为 Web 构建并运行新项目 ###

只有 JS 项目可以发布到 Web 平台，因此你需要先创建一个 JS 项目：

    $ cocos new -l js WebGame

然后你可以在 Web 浏览器中运行你的游戏：

    $ cocos run -p web

或者你可以将游戏发布到 `publish/html5/` 文件夹：

    $ cocos run -p web -m release [--advanced]

使用 CMake
--------------------------------

Cocos2d-x 支持 CMake，一个跨平台的构建系统。使用示例：

    $ cd cocos2d-x
    $ mkdir cmake-build && cd cmake-build
    $ cmake ..

* [CMake 详细指南](cmake/README.md)

文档和示例
-------------
* [所有文档集中地！](http://cocos2d-x.org/docs/)
* [在线 API 参考](http://cocos2d-x.org/docs/api-ref/index.html) _请注意，Cocos2d-x、Cocos2d-JS 和 Cocos Creator 拥有不同的 API 集_
* [程序员指南](http://cocos2d-x.org/docs/programmers-guide/2/index.html)
* [最新发布说明](https://github.com/cocos2d/cocos2d-x/blob/v3/docs/RELEASE_NOTES.md)
* [变更日志](https://github.com/cocos2d/cocos2d-x/blob/v3/CHANGELOG)

主要特性
-------------
   * 场景管理（工作流）
   * 场景之间的转场效果
   * 精灵和精灵表单
   * 特效：镜头、波纹、波浪、液体等
   * 动作（行为）：
     * 变换动作：移动、旋转、缩放、淡入淡出、着色等
     * 可组合动作：序列、并行动作、重复、反转
     * 缓动动作：指数、正弦、立方、弹性等
     * 其他动作：回调函数、轨道摄像机、跟随、补间动画
   * 基础菜单和按钮
   * 集成物理引擎：[Box2d][5] 和 [Chipmunk][6]
   * 粒子系统
   * 骨骼动画：[Spine][7] 和 骨骼动画支持
   * 字体：
     * 使用等宽和变宽字体的快速字体渲染
     * 支持 .ttf 字体
   * 瓦片地图支持：正交、等距和六边形
   * 视差滚动
   * 拖尾效果
   * 渲染到纹理
   * 移动设备上的触摸/加速度计
   * 桌面设备上的触摸/鼠标/键盘
   * 基于 OpenAL 的音效引擎支持（CocosDenshion 库）
   * 集成慢动作/快进功能
   * 快速且压缩的纹理：PVR 压缩和未压缩纹理、ETC1 压缩纹理等
   * 分辨率独立性
   * 语言：C++，带有 Lua 和 JavaScript 绑定
   * 开源且商业友好（MIT 许可证）：兼容开源和闭源项目
   * 基于 OpenGL ES 2.0（移动端）/ OpenGL 2.1（桌面端）

构建要求
------------------

* Mac OS X 10.7+, Xcode 8+
* 或 Ubuntu 14.04+, CMake 3.1+
* 或 Windows 7+, VS 2015
* Python 2.7.5+ (不支持 Python 3)
* 构建 Android 游戏需要 NDK r16+
* 构建 Android 游戏需要 Android Studio 3.0.0+ (已在 3.0.0 测试)
* Web 发布需要 JRE 或 JDK 1.6+

运行环境要求
--------------------
  * iPhone / iPad 游戏需要 iOS 8.0+
  * Android 游戏需要 Android 3.0.0+
  * Mac 游戏需要 OS X v10.9+
  * Windows 游戏需要 Windows 7+
  * Web 游戏需要现代浏览器和 IE 9+

运行测试
--------------------

从 Xcode Scheme 选择器中选择你想要运行的测试。

* Cocos 控制台

```
// 进入 cpp 测试文件夹
cd tests/cpp-tests
// 或进入 js 测试文件夹
cd tests/js-tests
// 或进入 lua 测试文件夹
cd tests/lua-tests

// 编译或运行测试用例
cocos compile -p ios|mac|android|win32|win8_1|metro|web -m debug|release
cocos run -p ios|mac|android|win32|win8_1|metro|web -m debug|release
```

* 对于 OS X / iOS

```
$ cd cocos2d-x/build
$ open cocos2d_tests.xcodeproj
```

* 对于 Linux

```
$ cd cocos2d-x/build
$ ./install-deps-linux.sh
$ mkdir linux-build
$ cd linux-build
$ cmake ../..
```

运行示例

```
$ bin/Debug/cpp-empty-test/cpp-empty-test
或
$ bin/Debug/lua-empty-test/lua-empty-test
```

> 构建 libGLFW.so 时可能遇到构建错误。这通常是因为 libGL.so 指向了错误的目标，你应该让它指向正确的目标。`install-deps-linux.sh` 只需运行一次。

* 对于 Windows

打开 `cocos2d-x/build/cocos2d-win32.sln`

* 对于 Android

```
$ cd cocos2d-x/build
$ python ./android-build.py cpp-empty-test -p 14
$ adb install ../tests/cpp-empty-test/proj.android/bin/CppEmptyTest-debug.apk
```

然后在 Android 设备上点击项目以运行测试。`-p` 的有效值是 API 级别，cocos2d-x 支持从 level 14 开始。

或者你也可以使用 Android Studio 3.0.0+ 导入位于 `tests/cpp-empty-test/proj.android` 的项目。

学习资源
--------------------------------

* [程序员指南](http://cocos2d-x.org/docs/programmers-guide/2/index.html)
* [Sonar Systems 视频](https://www.youtube.com/user/sonarsystemslimited/search?query=cocos2d-x)
* [Android 基础](https://developer.android.com/guide/components/fundamentals.html)
* [Make School 教程](https://www.makeschool.com/tutorials/)
* [Games From Scratch](http://www.gamefromscratch.com/page/Cocos2d-x-CPP-Game-Programming-Tutorial-Series.aspx)
* [Cocos2d 示例游戏](https://github.com/cocos2d/cocos2d-x-samples)

传播消息！
--------------------------------
你可以帮助我们传播关于 cocos2d-x 的消息！我们将不胜感激！

* 在 Facebook 上谈论我们！我们的 [Facebook 页面](https://www.facebook.com/cocos2dx/)
* 发推文，发推文！我们的 [Twitter](https://twitter.com/cocos2dx)
* 阅读我们的 [博客](http://blog.cocos2d-x.org/) 并在你的社交媒体上推广。
* 成为 [区域协调员](http://discuss.cocos2d-x.org/t/we-need-regional-coordinators/24104)

看看我们正在计划什么！
--------------------------------
你可以详细了解我们计划在 Cocos 系列产品中做什么。

* [Cocos2d-x 路线图](https://trello.com/b/Np6obnuE/cocos2d-x-roadmap)

从哪里获得帮助
--------------------------------

* [英文论坛](http://discuss.cocos2d-x.org)
* [中文社区](http://forum.cocos.com/c/cocos2d-x)
* [Bug 追踪器](https://github.com/cocos2d/cocos2d-x/issues)
* [API 参考](http://cocos2d-x.org/docs/api-ref/index.html)
* [最新发布说明](https://github.com/cocos2d/cocos2d-x/blob/v3/docs/RELEASE_NOTES.md)
* [变更日志](https://github.com/cocos2d/cocos2d-x/blob/v3/CHANGELOG)
* IRC。我们在 [Freenode](https://webchat.freenode.net/) 的 _#cocos2d_ 频道
* `cpp-tests` 项目。这个项目是我们用于测试的基础。使用这个项目来学习我们如何实现引擎的功能。这个项目位于 __cocos2d-x_root/build.__

为项目做贡献
--------------------------------

Cocos2d-x 基于 [MIT 许可证](https://opensource.org/licenses/MIT) 授权。我们欢迎参与！

你发现了 Bug 吗？你有功能需求吗？你想合并一个新功能吗？

  * [为 cocos2d-x 做贡献][8]

联系我们
----------

   * 论坛: [http://discuss.cocos2d-x.org][9]
   * Twitter: [http://www.twitter.com/cocos2dx][10]
   * 微博: [http://t.sina.com.cn/cocos2dx][11]

[1]: http://www.cocos2d-x.org "cocos2d-x"
[2]: http://www.cocos2d-iphone.org "cocos2d for iPhone"
[3]: http://www.cocos2d-x.org/projects/cocos2d-x/wiki/Download
[4]: http://www.cocos2d-x.org/download/version#Cocos2d-x
[5]: http://www.box2d.org "Box2D"
[6]: http://www.chipmunk-physics.net "Chipmunk2D"
[7]: http://esotericsoftware.com/ "http://esotericsoftware.com/"
[8]: https://github.com/cocos2d/cocos2d-x/blob/v3/CONTRIBUTING.md
[9]: http://discuss.cocos2d-x.org "http://discuss.cocos2d-x.org"
[10]: http://www.twitter.com/cocos2dx "http://www.twitter.com/cocos2dx"
[11]: http://t.sina.com.cn/cocos2dx "http://t.sina.com.cn/cocos2dx"