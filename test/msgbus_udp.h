// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TEST_MSGBUS_UDP_H
#define RIWO_TEST_MSGBUS_UDP_H

#include <riwo/msgbus/backend/udp.h>
#include <initializer_list>

namespace riwo::test
{

inline riwo::msgbus::udp::config local_udp_config(riwo::msgbus::udp::config options = {},
	[[maybe_unused]] std::initializer_list<asio::ip::udp::socket *> senders = {})
{
#if defined(__ANDROID__) || defined(__FreeBSD__)
	// The host may have no default multicast route. Keep the backend and
	// independent packet senders on the same local interface.
	options.interface = asio::ip::address_v4::loopback();
	for(auto *sender : senders)
		sender->set_option(asio::ip::multicast::outbound_interface(*options.interface));
#endif
	return options;
}

} //namespace riwo::test

#endif //RIWO_TEST_MSGBUS_UDP_H
