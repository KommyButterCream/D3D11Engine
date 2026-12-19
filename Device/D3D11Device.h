#pragma once

#include "D3D11ImmediateContextGate.h"
#include "ID3D11ImmediateContextGate.h"

#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

namespace D3D11Engine
{
	enum class ContextAccess
	{
		SingleThread,
		Serialized
	};

	struct D3D11DeviceConfig
	{
		// Initialize 호출 중에만 빌린다. nullptr이면 기본 하드웨어를 선택한다.
		IDXGIAdapter* m_adapter = nullptr;
		D3D_FEATURE_LEVEL m_maxFeatureLevel = D3D_FEATURE_LEVEL_11_0;
		ContextAccess m_contextAccess = ContextAccess::SingleThread;
		bool m_enableDebugLayer = false;
	};

	class D3D11Device final
	{
	public:
		D3D11Device() noexcept = default;
		~D3D11Device() noexcept;

		D3D11Device(const D3D11Device&) = delete;
		D3D11Device& operator=(const D3D11Device&) = delete;
		D3D11Device(D3D11Device&&) = delete;
		D3D11Device& operator=(D3D11Device&&) = delete;

		// 초기화와 종료는 소유자가 직렬화한다. 종료 전에 모든 사용자와 워커를 정리한다.
		[[nodiscard]] HRESULT Initialize(const D3D11DeviceConfig& config) noexcept;
		void Shutdown() noexcept;

		// 생성 여부와 GPU 장치 손실 여부는 별도로 확인한다.
		[[nodiscard]] bool IsInitialized() const noexcept;
		[[nodiscard]] HRESULT GetDeviceRemovedReason() const noexcept;

		// 모든 반환 포인터는 비소유 참조다. Shutdown 전에 사용을 끝낸다.
		[[nodiscard]] ID3D11Device* GetDevice() const noexcept;
		[[nodiscard]] ID3D11DeviceContext* GetImmediateContext() const noexcept;
		[[nodiscard]] IDXGIDevice* GetDxgiDevice() const noexcept;
		[[nodiscard]] IDXGIAdapter* GetAdapter() const noexcept;

		// SingleThread에서는 nullptr을 반환한다. Serialized에서는 같은 컨텍스트의 모든 사용자가 공유한다.
		[[nodiscard]] ID3D11ImmediateContextGate* GetImmediateContextGate() noexcept;

	private:
		D3D11ImmediateContextGate m_contextGate;
		Microsoft::WRL::ComPtr<ID3D11Device> m_device;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_context;
		Microsoft::WRL::ComPtr<IDXGIDevice> m_dxgiDevice;
		Microsoft::WRL::ComPtr<IDXGIAdapter> m_adapter;
	};
}
