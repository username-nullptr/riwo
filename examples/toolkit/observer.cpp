// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/observer.h>
#include <iostream>

int main()
{
	// docs:begin toolkit.observer.trigger
	using observer_t = riwo::toolkit::observer<void(int)>;
	constexpr std::uint64_t observer_id = 1001;

	auto receiver = observer_t::make(observer_id);
	receiver->on_triggered<0>([](int value)
	{
		std::cout << "Observer received " << value << '\n';
		riwo::exit();
	});

	riwo::post([] {
		observer_t::trigger<0>(observer_id, 42);
	});
	// docs:end toolkit.observer.trigger
	return riwo::exec();
}
