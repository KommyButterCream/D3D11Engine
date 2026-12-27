# D3D11Engine

**English** · [한국어](README.ko.md)

![C++20](https://img.shields.io/badge/C%2B%2B20-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Windows x64](https://img.shields.io/badge/Windows%20x64-07689F?style=flat-square)
![Direct3D 11](https://img.shields.io/badge/Direct3D%2011-107C41?style=flat-square)
![Direct2D](https://img.shields.io/badge/Direct2D-107C41?style=flat-square)
![DirectWrite](https://img.shields.io/badge/DirectWrite-107C41?style=flat-square)
[![MIT License](https://img.shields.io/badge/License-MIT-238636?style=flat-square)](LICENSE.txt)

D3D11Engine is a C++20 static library for managing Direct3D 11 devices and rendering to a Windows desktop window. It supports Direct2D drawing and DirectWrite text on the same render target.

## Features and API

| API | Purpose |
|---|---|
| [D3D11Device](Device/D3D11Device.h) | Choose an adapter and configure immediate context access. |
| [D3D11RenderEngine](Render/D3D11RenderEngine.h) | Initialize a window, resize the render target and present frames. |
| [D2DRenderContext](Direct2D/D2DRenderContext.h) | Draw 2D content and text over a Direct3D surface. |

## Requirements

- Windows 10 or 11 x64 and the Windows SDK
- Visual Studio 2026 with **Desktop development with C++**, C++20 and MSVC v145
- A Direct3D 11 capable graphics device for rendering or capture
- No additional third-party SDK or custom environment variable is required.

## Build

From the repository root, build [D3D11Engine.slnx](D3D11Engine.slnx) in **Developer PowerShell for VS 2026**.

```powershell
msbuild D3D11Engine.slnx /p:Configuration=Release /p:Platform=x64 /p:PreferredToolArchitecture=x64
```

**Output** · `bin/x64/Release/D3D11Engine.lib`

For a debug build, replace `Release` with `Debug` in the command and output path.

## Integration

Link `D3D11Engine.lib`. Call `D3D11RenderEngine::Initialize` with a valid `HWND` and check the `HRESULT`. Begin the 3D pass with `BeginD3D`. For an overlay, pair `BeginD2D` with `EndD2D` before `Present`. Forward size changes to `Resize` and stop workers before `Shutdown`.

## Related project

[HoloLink](https://github.com/KommyButterCream/HoloLink) · [SessionDevice.cpp](https://github.com/KommyButterCream/HoloLink/blob/main/src/HoloLink.Runtime/SessionDevice.cpp)

See how HoloLink creates a device for a streaming session.

## License

[MIT](LICENSE.txt) · Copyright (c) 2026 RYLYNN
