// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

(() => {
	"use strict";

	// Render only text nodes. Code, links and copy operations retain the exact
	// spelling and whitespace emitted by the native documentation generator.
	const cpp = /(?<comment>\/\/[^\n]*|\/\*[\s\S]*?(?:\*\/|$))|(?<string>(?:u8|[LuU])?R"(?<delimiter>[^\s()\\]{0,16})\([\s\S]*?\)\k<delimiter>"|"(?:\\[\s\S]|[^"\\\n])*"|'(?:\\[\s\S]|[^'\\\n])*')|(?<directive>^[ \t]*#[ \t]*[a-zA-Z_]\w*)|(?<number>\b(?:0[xX][\da-fA-F']+|0[bB][01']+|\d[\d']*(?:\.\d+)?(?:[eE][+-]?\d+)?)\w*)|(?<type>\b(?:auto|bool|char|double|float|int|long|short|signed|unsigned|void|size_t|u?int(?:8|16|32|64)_t)\b)|(?<keyword>\b(?:alignas|alignof|break|case|catch|class|co_await|co_return|co_yield|concept|const|consteval|constexpr|constinit|continue|decltype|default|delete|do|else|enum|explicit|extern|false|for|friend|if|inline|mutable|namespace|new|noexcept|nullptr|operator|override|private|protected|public|requires|return|static|static_assert|static_cast|struct|switch|template|this|throw|true|try|typename|union|using|virtual|volatile|while)\b)|(?<function>\b[a-zA-Z_]\w*(?=\s*\())/gm;
	const config = /(?<comment>#[^\n]*)|(?<string>"(?:\\.|[^"\\\n])*"|'[^'\n]*')|(?<type>\bRIWO_[A-Z0-9_]+)|(?<keyword>\b(?:ON|OFF|AUTO|REQUIRED|COMPONENTS|PRIVATE|PUBLIC|CONFIG|BUNDLED|EXTERNAL|BOOST)\b)|(?<variable>\$\{[^}\n]+\}|\$[A-Za-z_]\w*)|(?<function>\b[a-zA-Z_]\w*(?=\s*\())|(?<directive>(?:^|(?<=\s))--?[\w-]+)/gm;
	for (const code of document.querySelectorAll("code")) {
		if (!code.closest("pre, .api-index")) {
			const value = code.textContent;
			if (/^(?:-D)?RIWO_[A-Z0-9_]+(?:=\S+)?$/.test(value)) code.classList.add("config-name");
			else if (/^(ON|OFF|AUTO|BUNDLED|EXTERNAL|BOOST)$/.test(value)) code.classList.add("config-value");
			continue;
		}
		const language = Array.from(code.classList).find(name => name.startsWith("language-"))?.slice(9);
		const pattern = language === "cpp" ? cpp : ["cmake", "sh", "powershell"].includes(language) ? config : null;
		if (!pattern) continue;
		const walker = document.createTreeWalker(code, NodeFilter.SHOW_TEXT);
		const nodes = [];
		while (walker.nextNode()) nodes.push(walker.currentNode);
		for (const node of nodes) {
			const source = node.data;
			const runs = document.createDocumentFragment();
			let pos = 0;
			for (const match of source.matchAll(pattern)) {
				const token = document.createElement("span");
				const category = Object.keys(match.groups).find(key => match.groups[key] !== undefined);
				token.className = "token-" + category;
				token.textContent = match[0];
				runs.append(source.slice(pos, match.index), token);
				pos = match.index + match[0].length;
			}
			if (pos) {
				runs.append(source.slice(pos));
				node.replaceWith(runs);
			}
		}
	}
})();
