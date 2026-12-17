// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_MEMORY_STORE_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_MEMORY_STORE_H

#include <riwo/msgbus/topic_state/store.h>

namespace riwo::msgbus::topic_state::detail
{

class RIWO_DECL_HIDDEN memory_store final : public store
{
	RIWO_DISABLE_COPY_MOVE(memory_store)

public:
	memory_store();
	~memory_store() override;

	[[nodiscard]] sys_expected<optional<record_t>> load() override;
	[[nodiscard]] sys_expected<void> replace(std::span<const std::byte> record) override;

	[[nodiscard]] bool has_record() const noexcept;
	void replace_owned(record_t record) noexcept;

private:
	optional<record_t> m_record {};
};

} //namespace riwo::msgbus::topic_state::detail


#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_MEMORY_STORE_H
