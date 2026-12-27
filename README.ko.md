# D3D11Engine

[English](README.md) · **한국어**

![C++20](https://img.shields.io/badge/C%2B%2B20-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Windows x64](https://img.shields.io/badge/Windows%20x64-07689F?style=flat-square)
![Direct3D 11](https://img.shields.io/badge/Direct3D%2011-107C41?style=flat-square)
![Direct2D](https://img.shields.io/badge/Direct2D-107C41?style=flat-square)
![DirectWrite](https://img.shields.io/badge/DirectWrite-107C41?style=flat-square)
[![MIT License](https://img.shields.io/badge/License-MIT-238636?style=flat-square)](LICENSE.txt)

D3D11Engine은 Direct3D 11 장치를 관리하고 Windows 창에 렌더링하는 C++20 정적 라이브러리입니다. 같은 렌더 타깃에 Direct2D 도형과 DirectWrite 텍스트를 그릴 수 있습니다.

## 주요 기능과 API

| API | 역할 |
|---|---|
| [D3D11Device](Device/D3D11Device.h) | 어댑터를 선택하고 즉시 컨텍스트의 접근 방식을 설정합니다. |
| [D3D11RenderEngine](Render/D3D11RenderEngine.h) | 창을 초기화하고 렌더 타깃 크기를 조절하며 프레임을 표시합니다. |
| [D2DRenderContext](Direct2D/D2DRenderContext.h) | Direct3D 표면 위에 2D 도형과 텍스트를 그립니다. |

## 요구 사항

- Windows 10 또는 11 x64 및 Windows SDK
- Visual Studio 2026의 **C++를 사용한 데스크톱 개발** 워크로드, C++20 및 MSVC v145
- 렌더링 또는 캡처 시 Direct3D 11을 지원하는 그래픽 장치
- 별도 외부 SDK 설치나 사용자 환경변수 설정은 필요하지 않습니다.

## 빌드

저장소 루트에서 **VS 2026용 개발자 PowerShell**을 열어 [D3D11Engine.slnx](D3D11Engine.slnx)을 빌드합니다.

```powershell
msbuild D3D11Engine.slnx /p:Configuration=Release /p:Platform=x64 /p:PreferredToolArchitecture=x64
```

**빌드 결과** · `bin/x64/Release/D3D11Engine.lib`

디버그 빌드는 명령과 출력 경로에서 `Release`를 `Debug`로 바꾸세요.

## 사용 방법

`D3D11Engine.lib`를 링크합니다. 유효한 `HWND`로 `D3D11RenderEngine::Initialize`를 호출하고 `HRESULT`를 확인하세요. `BeginD3D`로 3D 렌더링을 시작합니다. 오버레이를 그릴 때는 `BeginD2D`와 `EndD2D`를 짝지어 호출한 뒤 `Present`로 표시합니다. 창 크기 변경은 `Resize`에 전달하고 `Shutdown` 전에 작업 스레드를 종료합니다.

## 관련 프로젝트

[HoloLink](https://github.com/KommyButterCream/HoloLink) · [SessionDevice.cpp](https://github.com/KommyButterCream/HoloLink/blob/main/src/HoloLink.Runtime/SessionDevice.cpp)

HoloLink에서 스트리밍 세션용 장치를 생성하는 과정을 확인할 수 있습니다.

## 라이선스

[MIT](LICENSE.txt) · Copyright (c) 2026 RYLYNN
