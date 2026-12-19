#include "D3D11SwapChain.h"

#include "../Device/D3D11Device.h"

#include <Windows.h>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <wrl/client.h>

#include <utility> // for std::move

#pragma comment(lib, "user32.lib")

namespace D3D11Engine
{
	D3D11SwapChain::~D3D11SwapChain() noexcept
	{
		Shutdown();
	}

	HRESULT D3D11SwapChain::Initialize(const D3D11Device& device, HWND window) noexcept
	{
		if (!device.IsInitialized() || !IsWindow(window))
		{
			return E_INVALIDARG;
		}

		if (m_swapChain)
		{
			return E_UNEXPECTED;
		}

		Microsoft::WRL::ComPtr<IDXGIFactory2> factory;
		HRESULT result = device.GetAdapter()->GetParent(IID_PPV_ARGS(factory.GetAddressOf()));

		if (FAILED(result))
		{
			return result;
		}

		DXGI_SWAP_CHAIN_DESC1 description{};
		description.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		description.SampleDesc.Count = 1;
		description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		description.BufferCount = 2;
		description.Scaling = DXGI_SCALING_STRETCH;
		description.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		description.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
		description.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;

		Microsoft::WRL::ComPtr<IDXGISwapChain1> chain;
		result = factory->CreateSwapChainForHwnd(
		    device.GetDevice(),
		    window,
		    &description,
		    nullptr,
		    nullptr,
		    chain.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<IDXGISwapChain2> swapChain;
		result = chain.As(&swapChain);

		if (FAILED(result))
		{
			return result;
		}

		result = swapChain->SetMaximumFrameLatency(1);

		if (FAILED(result))
		{
			return result;
		}

		result = factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER);

		if (FAILED(result))
		{
			return result;
		}

		const HANDLE waitableObject = swapChain->GetFrameLatencyWaitableObject();

		if (waitableObject == nullptr)
		{
			return E_FAIL;
		}

		m_window = window;
		m_swapChain = std::move(swapChain);
		m_frameLatencyWaitableObject = waitableObject;

		result = CreateRenderTarget();

		if (FAILED(result))
		{
			Shutdown();
		}

		return result;
	}

	void D3D11SwapChain::Shutdown() noexcept
	{
		ReleaseRenderTarget();

		if (m_frameLatencyWaitableObject != nullptr)
		{
			CloseHandle(m_frameLatencyWaitableObject);
			m_frameLatencyWaitableObject = nullptr;
		}

		m_swapChain.Reset();
		m_window = nullptr;
	}

	HRESULT D3D11SwapChain::Resize(UINT width, UINT height) noexcept
	{
		if (!m_swapChain)
		{
			return E_UNEXPECTED;
		}

		if (width == 0 || height == 0)
		{
			return S_OK;
		}

		ReleaseRenderTarget();

		const HRESULT result = m_swapChain->ResizeBuffers(
		    0,
		    width,
		    height,
		    DXGI_FORMAT_UNKNOWN,
		    DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT);

		if (FAILED(result))
		{
			return result;
		}

		return CreateRenderTarget();
	}

	HRESULT D3D11SwapChain::Present() noexcept
	{
		return m_renderTargetView ? m_swapChain->Present(1, 0) : E_UNEXPECTED;
	}

	HRESULT D3D11SwapChain::TestPresent() noexcept
	{
		return m_swapChain ? m_swapChain->Present(0, DXGI_PRESENT_TEST) : E_UNEXPECTED;
	}

	HWND D3D11SwapChain::GetWindow() const noexcept
	{
		return m_window;
	}

	HANDLE D3D11SwapChain::GetFrameLatencyWaitableObject() const noexcept
	{
		return m_frameLatencyWaitableObject;
	}

	ID3D11Texture2D* D3D11SwapChain::GetBackBuffer() const noexcept
	{
		return m_backBuffer.Get();
	}

	ID3D11RenderTargetView* D3D11SwapChain::GetRenderTargetView() const noexcept
	{
		return m_renderTargetView.Get();
	}

	const D3D11_VIEWPORT& D3D11SwapChain::GetViewport() const noexcept
	{
		return m_viewport;
	}

	HRESULT D3D11SwapChain::CreateRenderTarget() noexcept
	{
		Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
		HRESULT result = m_swapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf()));

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<ID3D11Device> device;
		backBuffer->GetDevice(device.GetAddressOf());
		result = device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_renderTargetView.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		D3D11_TEXTURE2D_DESC description{};
		backBuffer->GetDesc(&description);
		m_backBuffer = std::move(backBuffer);
		m_viewport.Width = static_cast<float>(description.Width);
		m_viewport.Height = static_cast<float>(description.Height);
		m_viewport.MaxDepth = 1.0f;

		return S_OK;
	}

	void D3D11SwapChain::ReleaseRenderTarget() noexcept
	{
		m_renderTargetView.Reset();
		m_backBuffer.Reset();
		m_viewport = {};
	}
}
