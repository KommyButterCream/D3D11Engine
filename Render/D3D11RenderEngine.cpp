#include "D3D11RenderEngine.h"

#include <Windows.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <dwrite.h>

namespace D3D11Engine
{
	D3D11RenderEngine::~D3D11RenderEngine() noexcept
	{
		Shutdown();
	}

	HRESULT D3D11RenderEngine::Initialize(HWND window) noexcept
	{
		if (!IsWindow(window))
		{
			return E_INVALIDARG;
		}

		HRESULT result = m_device.Initialize({});

		if (FAILED(result))
		{
			return result;
		}

		result = m_d2d.Initialize(*m_device.GetDxgiDevice());

		if (SUCCEEDED(result))
		{
			result = m_swapChain.Initialize(m_device, window);
		}

		if (SUCCEEDED(result))
		{
			result = m_d2d.CreateTarget(*m_swapChain.GetBackBuffer());
		}

		if (FAILED(result))
		{
			Shutdown();
		}

		return result;
	}

	void D3D11RenderEngine::Shutdown() noexcept
	{
		if (!m_device.IsInitialized())
		{
			return;
		}

		m_d2d.Shutdown();
		m_device.GetImmediateContext()->ClearState();
		m_swapChain.Shutdown();
		m_device.Shutdown();
	}

	bool D3D11RenderEngine::IsReady() const noexcept
	{
		return m_swapChain.GetRenderTargetView() && m_d2d.HasTarget();
	}

	HRESULT D3D11RenderEngine::Resize(UINT width, UINT height) noexcept
	{
		if (!m_device.IsInitialized() || m_d2d.IsDrawing())
		{
			return E_UNEXPECTED;
		}

		if (width == 0 || height == 0 || (IsReady() && width == GetWidth() && height == GetHeight()))
		{
			return S_OK;
		}

		// 두 API의 백 버퍼 참조를 모두 끊는다. 실패 시에도 장치를 유지해 Resize를 재시도할 수 있다.
		m_device.GetImmediateContext()->OMSetRenderTargets(0, nullptr, nullptr);
		m_d2d.ReleaseTarget();

		const HRESULT result = m_swapChain.Resize(width, height);

		if (FAILED(result))
		{
			return result;
		}

		return m_d2d.CreateTarget(*m_swapChain.GetBackBuffer());
	}

	HRESULT D3D11RenderEngine::Clear(const float (&color)[4]) noexcept
	{
		if (!IsReady() || m_d2d.IsDrawing())
		{
			return E_UNEXPECTED;
		}

		m_device.GetImmediateContext()->ClearRenderTargetView(m_swapChain.GetRenderTargetView(), color);

		return S_OK;
	}

	HRESULT D3D11RenderEngine::BeginD3D() noexcept
	{
		if (!IsReady() || m_d2d.IsDrawing())
		{
			return E_UNEXPECTED;
		}

		ID3D11DeviceContext* context = m_device.GetImmediateContext();
		ID3D11RenderTargetView* target = m_swapChain.GetRenderTargetView();
		context->ClearState();
		context->OMSetRenderTargets(1, &target, nullptr);
		context->RSSetViewports(1, &m_swapChain.GetViewport());

		return S_OK;
	}

	HRESULT D3D11RenderEngine::BeginD2D() noexcept
	{
		if (!IsReady() || m_d2d.IsDrawing())
		{
			return E_UNEXPECTED;
		}

		m_device.GetImmediateContext()->OMSetRenderTargets(0, nullptr, nullptr);

		return m_d2d.BeginDraw();
	}

	HRESULT D3D11RenderEngine::EndD2D() noexcept
	{
		return m_d2d.EndDraw();
	}

	HRESULT D3D11RenderEngine::Present() noexcept
	{
		return IsReady() && !m_d2d.IsDrawing() ? m_swapChain.Present() : E_UNEXPECTED;
	}

	HRESULT D3D11RenderEngine::TestPresent() noexcept
	{
		return m_swapChain.TestPresent();
	}

	UINT D3D11RenderEngine::GetWidth() const noexcept
	{
		return static_cast<UINT>(m_swapChain.GetViewport().Width);
	}

	UINT D3D11RenderEngine::GetHeight() const noexcept
	{
		return static_cast<UINT>(m_swapChain.GetViewport().Height);
	}

	HWND D3D11RenderEngine::GetWindow() const noexcept
	{
		return m_swapChain.GetWindow();
	}

	HRESULT D3D11RenderEngine::GetDeviceRemovedReason() const noexcept
	{
		return m_device.GetDeviceRemovedReason();
	}

	HANDLE D3D11RenderEngine::GetFrameLatencyWaitableObject() const noexcept
	{
		return m_swapChain.GetFrameLatencyWaitableObject();
	}

	ID3D11Device* D3D11RenderEngine::GetDevice() const noexcept
	{
		return m_device.GetDevice();
	}

	ID3D11DeviceContext* D3D11RenderEngine::GetImmediateContext() const noexcept
	{
		return m_device.GetImmediateContext();
	}

	ID2D1DeviceContext* D3D11RenderEngine::GetD2DContext() const noexcept
	{
		return m_d2d.GetContext();
	}

	IDWriteFactory* D3D11RenderEngine::GetWriteFactory() const noexcept
	{
		return m_d2d.GetWriteFactory();
	}
}
