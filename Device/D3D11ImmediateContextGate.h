#pragma once

#include "ID3D11ImmediateContextGate.h"

#include <atomic> // for std::atomic_bool
#include <mutex> // for std::mutex

namespace D3D11Engine
{
	class D3D11Device;

	class D3D11ImmediateContextGate final : public ID3D11ImmediateContextGate
	{
	public:
		bool Enter() override
		{
			if (!IsEnabled())
			{
				return false;
			}

			// 잠금은 호출자의 D3D11ImmediateContextGuard가 소멸할 때까지 유지한다.
			m_mutex.lock();

			return true;
		}

		void Leave() noexcept override
		{
			m_mutex.unlock();
		}

		[[nodiscard]] bool IsEnabled() const noexcept override
		{
			return m_enabled.load();
		}

	private:
		friend class D3D11Device;

		// 장치를 공개하기 전과 모든 사용자가 종료한 뒤에만 변경한다.
		void SetEnabled(bool enabled) noexcept
		{
			m_enabled.store(enabled);
		}

		std::mutex m_mutex;
		std::atomic_bool m_enabled{ false };
	};
}
