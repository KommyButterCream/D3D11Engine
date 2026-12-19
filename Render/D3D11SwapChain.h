#pragma once

#include <d3d11.h>
#include <dxgi1_3.h>
#include <wrl/client.h>

namespace D3D11Engine
{
	class D3D11Device;

	class D3D11SwapChain final
	{
	public:
		D3D11SwapChain() noexcept = default;
		~D3D11SwapChain() noexcept;

		D3D11SwapChain(const D3D11SwapChain&) = delete;
		D3D11SwapChain& operator=(const D3D11SwapChain&) = delete;
		D3D11SwapChain(D3D11SwapChain&&) = delete;
		D3D11SwapChain& operator=(D3D11SwapChain&&) = delete;

		[[nodiscard]] HRESULT Initialize(const D3D11Device& device, HWND window) noexcept;
		void Shutdown() noexcept;

		// 호출 전에 D3D 바인딩과 D2D 등 외부의 백 버퍼 참조를 해제한다.
		[[nodiscard]] HRESULT Resize(UINT width, UINT height) noexcept;
		[[nodiscard]] HRESULT Present() noexcept;
		[[nodiscard]] HRESULT TestPresent() noexcept;

		[[nodiscard]] HWND GetWindow() const noexcept;
		// 대기 핸들은 스왑 체인이 소유한다. 종료 전에 대기를 끝낸다.
		[[nodiscard]] HANDLE GetFrameLatencyWaitableObject() const noexcept;

		// 백 버퍼와 뷰는 다음 Resize 또는 Shutdown 전까지만 빌린다.
		[[nodiscard]] ID3D11Texture2D* GetBackBuffer() const noexcept;
		[[nodiscard]] ID3D11RenderTargetView* GetRenderTargetView() const noexcept;
		[[nodiscard]] const D3D11_VIEWPORT& GetViewport() const noexcept;

	private:
		[[nodiscard]] HRESULT CreateRenderTarget() noexcept;
		void ReleaseRenderTarget() noexcept;

		HWND m_window = nullptr;
		Microsoft::WRL::ComPtr<IDXGISwapChain2> m_swapChain;
		HANDLE m_frameLatencyWaitableObject = nullptr;
		Microsoft::WRL::ComPtr<ID3D11Texture2D> m_backBuffer;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_renderTargetView;
		D3D11_VIEWPORT m_viewport{};
	};
}
