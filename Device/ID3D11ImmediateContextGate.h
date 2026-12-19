#pragma once

class ID3D11ImmediateContextGate
{
public:
	virtual ~ID3D11ImmediateContextGate() = default;

	// 비활성 상태에서만 false를 반환한다. 획득한 스레드가 한 번만 해제한다.
	virtual bool Enter() = 0;
	virtual void Leave() = 0;
	virtual bool IsEnabled() const = 0;
};

// 같은 컨텍스트의 명령 묶음만 보호한다. GPU 완료 대기와 외부 콜백은 범위 밖에서 처리한다.
class D3D11ImmediateContextGuard
{
public:
	explicit D3D11ImmediateContextGuard(ID3D11ImmediateContextGate* gate)
	    : m_gate(gate)
	    , m_entered(m_gate && m_gate->Enter())
	{
	}

	~D3D11ImmediateContextGuard() noexcept
	{
		if (m_entered)
		{
			m_gate->Leave();
		}
	}

	D3D11ImmediateContextGuard(const D3D11ImmediateContextGuard&) = delete;
	D3D11ImmediateContextGuard& operator=(const D3D11ImmediateContextGuard&) = delete;

private:
	ID3D11ImmediateContextGate* m_gate = nullptr;
	bool m_entered = false;
};
