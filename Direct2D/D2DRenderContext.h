#pragma once

#include <d2d1_1.h>
#include <d3d11.h>
#include <dwrite.h>
#include <dxgi.h>
#include <wrl/client.h>

namespace D3D11Engine
{
	// 한 렌더 스레드에서 사용한다. 크기가 바뀌어도 장치와 글꼴 팩터리는 유지한다.
	class D2DRenderContext final
	{
	public:
		D2DRenderContext() noexcept = default;
		~D2DRenderContext() noexcept;

		D2DRenderContext(const D2DRenderContext&) = delete;
		D2DRenderContext& operator=(const D2DRenderContext&) = delete;
		D2DRenderContext(D2DRenderContext&&) = delete;
		D2DRenderContext& operator=(D2DRenderContext&&) = delete;

		[[nodiscard]] HRESULT Initialize(IDXGIDevice& device) noexcept;
		void Shutdown() noexcept;

		[[nodiscard]] HRESULT CreateTarget(ID3D11Texture2D& backBuffer) noexcept;
		void ReleaseTarget() noexcept;
		[[nodiscard]] bool HasTarget() const noexcept;

		[[nodiscard]] HRESULT BeginDraw() noexcept;
		[[nodiscard]] HRESULT EndDraw() noexcept;
		[[nodiscard]] bool IsDrawing() const noexcept;

		[[nodiscard]] ID2D1DeviceContext* GetContext() const noexcept;
		[[nodiscard]] IDWriteFactory* GetWriteFactory() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID2D1Factory1> m_factory;
		Microsoft::WRL::ComPtr<ID2D1Device> m_device;
		Microsoft::WRL::ComPtr<ID2D1DeviceContext> m_context;
		Microsoft::WRL::ComPtr<ID2D1Bitmap1> m_target;
		Microsoft::WRL::ComPtr<IDWriteFactory> m_writeFactory;
		bool m_drawing = false;
	};
}
