// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_API_REVIEW_H
#define RIWO_DOC_TOOLS_NATIVE_API_REVIEW_H

#include "contract.h"

namespace docs
{

// Attach editorial disposition to source-derived candidates without publishing them.
class api_review
{
public:
	api_review(const fs::path &source, const json &headers, bool check_coverage);
	~api_review() = default;

	[[nodiscard]] const std::string &group(const std::string &path) const;
	void classify(const json &header, json::array_t &rows);

	void verify(bool require_complete) const;
	[[nodiscard]] std::string coverage_summary() const;
	[[nodiscard]] std::string coverage_report(const documentation_contract &contract) const;

private:
	using candidate_key_t = std::tuple <
		std::string, std::string, std::string, std::string, std::vector<std::string>
	>;

	struct decision
	{
		json record {};
		bool matched = false;
	};

	struct reviewed_header
	{
		std::size_t batch {};
		std::map<candidate_key_t, decision> decisions {};
	};

	struct disposition_batch
	{
		std::string file {};
		std::size_t expected {};
		std::size_t counted = 0;
	};

	struct component_coverage
	{
		std::size_t headers = 0;
		std::size_t candidates = 0;
		std::size_t indexed = 0;
		std::size_t documented_under = 0;
		std::size_t aliases = 0;
		std::size_t excluded = 0;
		std::size_t pending = 0;
	};

private:
	[[nodiscard]] static candidate_key_t candidate_key(const json &row);

	void load_dispositions(const fs::path &directory,
		const std::map<std::string, std::string> &public_headers
	);
	void check_dispositions (
		const std::string &path, const json::array_t &rows, component_coverage &coverage
	);

private:
	json m_policy {};
	json m_manifest {};

	std::map<std::string, std::vector<const json*>> m_entities_by_header {};
	std::map<std::string, const json*> m_entities_by_id {};

	std::map<std::pair<std::string, std::string>, const json*> m_aliases {};
	std::set<std::pair<std::string, std::string>> m_matched_aliases {};

	bool m_check_coverage = false;

	std::vector<disposition_batch> m_batches {};
	std::map<std::string, reviewed_header> m_reviewed_headers {};
	std::map<std::string, component_coverage> m_coverage {};

	std::size_t m_pending_headers = 0;
	std::size_t m_pending_candidates = 0;
	std::size_t m_pending_without_entry = 0;
};

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_API_REVIEW_H
