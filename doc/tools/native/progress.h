// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_PROGRESS_H
#define RIWO_DOC_TOOLS_NATIVE_PROGRESS_H

#include <chrono>
#include <iostream>

namespace docs
{

[[nodiscard]] inline auto elapsed_ms()
{
	using namespace std::chrono;
	static const auto start = steady_clock::now();
	return duration_cast<milliseconds>(steady_clock::now() - start).count();
}

template<class... Args>
void report_progress(const Args &...args)
{
	std::cout << "[riwo.docs +" << elapsed_ms() << " ms] ";
	(std::cout << ... << args) << std::endl;
}

class progress_counter
{
	using clock_t = std::chrono::steady_clock;

public:
	progress_counter(std::string label, std::size_t total);
	void advance(std::string_view item, std::size_t count = 1);

private:
	std::string m_label {};
	std::size_t m_total {};
	std::size_t m_done = 0;
	clock_t::time_point m_last = clock_t::now();
};

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_PROGRESS_H
