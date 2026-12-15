// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "progress.h"

namespace docs
{

progress_counter::progress_counter(std::string label, std::size_t total) :
	m_label(std::move(label)), m_total(total)
{
	if( m_total == 0 )
		report_progress(m_label, " (none)");
	else
		report_progress(m_label, " 0/", m_total, " (0%)");
}

void progress_counter::advance(std::string_view item, std::size_t count)
{
	if( count == 0 )
		return ;

	m_done += count;
	auto now = clock_t::now();

	if( m_done != m_total and now - m_last < std::chrono::seconds(2) )
		return ;

	report_progress(m_label, " ", m_done, "/",
		m_total, " (", m_done * 100 / m_total, "%) ", item
	);
	m_last = now;
}

} // namespace docs
