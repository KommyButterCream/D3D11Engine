#include "D3D11Device.h"

#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

#include <utility> // for std::move

#pragma comment(lib, "d3d11.lib")

namespace D3D11Engine
{
	D3D11Device::~D3D11Device() noexcept
	{
		Shutdown();
	}

	HRESULT D3D11Device::Initialize(const D3D11DeviceConfig& config) noexcept
	{
		if (IsInitialized())
		{
			return E_UNEXPECTED;
		}

		if (config.m_maxFeatureLevel != D3D_FEATURE_LEVEL_11_0 && config.m_maxFeatureLevel != D3D_FEATURE_LEVEL_11_1)
		{
			return E_INVALIDARG;
		}

		if (config.m_contextAccess != ContextAccess::SingleThread &&
		    config.m_contextAccess != ContextAccess::Serialized)
		{
			return E_INVALIDARG;
		}

		const D3D_DRIVER_TYPE driverType = config.m_adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE;
		const D3D_FEATURE_LEVEL levels[] = { config.m_maxFeatureLevel, D3D_FEATURE_LEVEL_11_0 };
		const UINT levelCount = config.m_maxFeatureLevel == D3D_FEATURE_LEVEL_11_1 ? 2u : 1u;
		UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

		if (config.m_enableDebugLayer)
		{
			flags |= D3D11_CREATE_DEVICE_DEBUG;
		}

		Microsoft::WRL::ComPtr<ID3D11Device> device;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;

		// 캡처와 코덱이 선택한 GPU를 유지하도록 실패 시 WARP로 자동 전환하지 않는다.
		HRESULT result = D3D11CreateDevice(
		    config.m_adapter,
		    driverType,
		    nullptr,
		    flags,
		    levels,
		    levelCount,
		    D3D11_SDK_VERSION,
		    device.GetAddressOf(),
		    nullptr,
		    context.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
		result = device.As(&dxgiDevice);

		if (FAILED(result))
		{
			return result;
		}

		Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
		result = dxgiDevice->GetAdapter(adapter.GetAddressOf());

		if (FAILED(result))
		{
			return result;
		}

		// 중간 실패 시 같은 객체로 바로 재시도할 수 있도록 모든 조회가 끝난 뒤 소유권을 옮긴다.
		m_contextGate.SetEnabled(config.m_contextAccess == ContextAccess::Serialized);
		m_device = std::move(device);
		m_context = std::move(context);
		m_dxgiDevice = std::move(dxgiDevice);
		m_adapter = std::move(adapter);

		return S_OK;
	}

	void D3D11Device::Shutdown() noexcept
	{
		if (!IsInitialized())
		{
			return;
		}

		// 소유자가 렌더링 상태와 자원을 먼저 정리한다. Flush는 GPU 완료를 기다리지 않는다.
		m_context->Flush();
		m_adapter.Reset();
		m_dxgiDevice.Reset();
		m_context.Reset();
		m_device.Reset();
		m_contextGate.SetEnabled(false);
	}

	bool D3D11Device::IsInitialized() const noexcept
	{
		return m_device != nullptr;
	}

	HRESULT D3D11Device::GetDeviceRemovedReason() const noexcept
	{
		return m_device ? m_device->GetDeviceRemovedReason() : E_UNEXPECTED;
	}

	ID3D11Device* D3D11Device::GetDevice() const noexcept
	{
		return m_device.Get();
	}

	ID3D11DeviceContext* D3D11Device::GetImmediateContext() const noexcept
	{
		return m_context.Get();
	}

	IDXGIDevice* D3D11Device::GetDxgiDevice() const noexcept
	{
		return m_dxgiDevice.Get();
	}

	IDXGIAdapter* D3D11Device::GetAdapter() const noexcept
	{
		return m_adapter.Get();
	}

	ID3D11ImmediateContextGate* D3D11Device::GetImmediateContextGate() noexcept
	{
		return m_contextGate.IsEnabled() ? &m_contextGate : nullptr;
	}
}
