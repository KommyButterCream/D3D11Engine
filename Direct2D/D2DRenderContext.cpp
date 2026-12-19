#include "D2DRenderContext.h"

#include <d2d1_1.h>
#include <d3d11.h>
#include <dwrite.h>
#include <dxgi.h>
#include <wrl/client.h>

#include <utility> // for std::move

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")

namespace D3D11Engine
{
	D2DRenderContext::~D2DRenderContext() noexcept
	{
		Shutdown();
	}

	HRESULT D2DRenderContext::Initialize(IDXGIDevice& device) noexcept
	{
		if (m_context)
		{
			return E_UNEXPECTED;
		}

		Microsoft::WRL::ComPtr<ID2D1Factory1> factory;
		const D2D1_FACTORY_OPTIONS options{};
		HRESULT result = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, options, factory.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<ID2D1Device> d2dDevice;
		result = factory->CreateDevice(&device, d2dDevice.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<ID2D1DeviceContext> context;
		result = d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, context.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<IDWriteFactory> writeFactory;
		result = DWriteCreateFactory(
		    DWRITE_FACTORY_TYPE_SHARED,
		    __uuidof(IDWriteFactory),
		    reinterpret_cast<IUnknown**>(writeFactory.GetAddressOf()));

		if (FAILED(result))
		{
			return result;
		}

		m_factory = std::move(factory);
		m_device = std::move(d2dDevice);
		m_context = std::move(context);
		m_writeFactory = std::move(writeFactory);

		return S_OK;
	}

	void D2DRenderContext::Shutdown() noexcept
	{
		ReleaseTarget();
		m_context.Reset();
		m_device.Reset();
		m_factory.Reset();
		m_writeFactory.Reset();
	}

	HRESULT D2DRenderContext::CreateTarget(ID3D11Texture2D& backBuffer) noexcept
	{
		if (!m_context || m_target)
		{
			return E_UNEXPECTED;
		}

		Microsoft::WRL::ComPtr<IDXGISurface> surface;
		HRESULT result = backBuffer.QueryInterface(IID_PPV_ARGS(surface.GetAddressOf()));

		if (FAILED(result))
		{
			return result;
		}

		D2D1_BITMAP_PROPERTIES1 properties{};
		properties.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
		properties.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;
		properties.dpiX = 96.0f;
		properties.dpiY = 96.0f;
		properties.bitmapOptions = D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW;

		result = m_context->CreateBitmapFromDxgiSurface(surface.Get(), &properties, m_target.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		m_context->SetDpi(96.0f, 96.0f);
		m_context->SetTarget(m_target.Get());

		return S_OK;
	}

	void D2DRenderContext::ReleaseTarget() noexcept
	{
		if (m_drawing)
		{
			(void)EndDraw();
		}

		if (m_context)
		{
			m_context->SetTarget(nullptr);
		}

		m_target.Reset();
	}

	bool D2DRenderContext::HasTarget() const noexcept
	{
		return m_target != nullptr;
	}

	HRESULT D2DRenderContext::BeginDraw() noexcept
	{
		if (!m_target || m_drawing)
		{
			return E_UNEXPECTED;
		}

		// 앞선 그리기 코드가 바꾼 좌표계와 합성 상태를 초기화한다.
		constexpr D2D1_MATRIX_3X2_F identity{ 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
		m_context->SetTarget(m_target.Get());
		m_context->SetDpi(96.0f, 96.0f);
		m_context->SetUnitMode(D2D1_UNIT_MODE_DIPS);
		m_context->SetTransform(identity);
		m_context->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
		m_context->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
		m_context->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
		m_context->BeginDraw();
		m_drawing = true;

		return S_OK;
	}

	HRESULT D2DRenderContext::EndDraw() noexcept
	{
		if (!m_drawing)
		{
			return E_UNEXPECTED;
		}

		m_drawing = false;

		return m_context->EndDraw();
	}

	bool D2DRenderContext::IsDrawing() const noexcept
	{
		return m_drawing;
	}

	ID2D1DeviceContext* D2DRenderContext::GetContext() const noexcept
	{
		return m_context.Get();
	}

	IDWriteFactory* D2DRenderContext::GetWriteFactory() const noexcept
	{
		return m_writeFactory.Get();
	}
}
