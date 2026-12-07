// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_ATOMIC_ENDPOINT_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_ATOMIC_ENDPOINT_H

namespace riwo::msgbus::topic_state::detail
{

template <typename Endpoint>
class RIWO_MSGBUS_TAPI atomic_endpoint
{
	using pointer_t = std::shared_ptr<const Endpoint>;

public:
	[[nodiscard]] pointer_t load() const noexcept
	{
#if defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
		return m_value.load();
#else //
		return std::atomic_load(&m_value);
#endif //
	}

	bool compare_exchange_weak(pointer_t &expected, const pointer_t &desired) noexcept
	{
#if defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
		return m_value.compare_exchange_weak(expected, desired);
#else //
		return std::atomic_compare_exchange_weak(&m_value, &expected, desired);
#endif //
	}

private:
#if defined(__cpp_lib_atomic_shared_ptr) && __cpp_lib_atomic_shared_ptr >= 201711L
	std::atomic<pointer_t> m_value {};
#else //
	pointer_t m_value {};
#endif //
};

} //namespace riwo::msgbus::topic_state::detail


#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_ATOMIC_ENDPOINT_H
