#pragma once

#include "../Device/D3D11Device.h"
#include "../Direct2D/D2DRenderContext.h"
#include "D3D11SwapChain.h"

#include <d2d1_1.h>
#include <d3d11.h>
#include <dwrite.h>

namespace D3D11Engine
{
	// 하나의 창에 출력한다. 초기화부터 종료까지 같은 렌더 스레드에서 호출한다.
	class D3D11RenderEngine final
	{
	public:
		D3D11RenderEngine() noexcept = default;
		~D3D11RenderEngine() noexcept;

		D3D11RenderEngine(const D3D11RenderEngine&) = delete;
		D3D11RenderEngine& operator=(const D3D11RenderEngine&) = delete;
		D3D11RenderEngine(D3D11RenderEngine&&) = delete;
		D3D11RenderEngine& operator=(D3D11RenderEngine&&) = delete;

		[[nodiscard]] HRESULT Initialize(HWND window) noexcept;
		void Shutdown() noexcept;
		[[nodiscard]] bool IsReady() const noexcept;
		[[nodiscard]] HRESULT Resize(UINT width, UINT height) noexcept;

		[[nodiscard]] HRESULT Clear(const float (&color)[4]) noexcept;
		[[nodiscard]] HRESULT BeginD3D() noexcept;
		// BeginD2D 성공 후 그리기 중 오류가 발생해도 EndD2D를 한 번 호출한다.
		[[nodiscard]] HRESULT BeginD2D() noexcept;
		[[nodiscard]] HRESULT EndD2D() noexcept;
		[[nodiscard]] HRESULT Present() noexcept;
		[[nodiscard]] HRESULT TestPresent() noexcept;

		[[nodiscard]] UINT GetWidth() const noexcept;
		[[nodiscard]] UINT GetHeight() const noexcept;
		[[nodiscard]] HWND GetWindow() const noexcept;
		[[nodiscard]] HRESULT GetDeviceRemovedReason() const noexcept;

		// 반환된 핸들과 포인터는 비소유 참조다. 종료 전에 대기와 사용을 끝낸다.
		[[nodiscard]] HANDLE GetFrameLatencyWaitableObject() const noexcept;
		[[nodiscard]] ID3D11Device* GetDevice() const noexcept;
		[[nodiscard]] ID3D11DeviceContext* GetImmediateContext() const noexcept;
		[[nodiscard]] ID2D1DeviceContext* GetD2DContext() const noexcept;
		[[nodiscard]] IDWriteFactory* GetWriteFactory() const noexcept;

	private:
		D3D11Device m_device;
		D3D11SwapChain m_swapChain;
		D2DRenderContext m_d2d;
	};
}
