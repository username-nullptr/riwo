// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

(() => {
	"use strict";

	const controls = document.body.dataset;
	const sidebar = document.querySelector(".sidebar");
	if (sidebar) {
		// The active topic is already rendered. Upgrade the remaining topic
		// links before restoring open branches and measuring the sidebar.
		for (const item of sidebar.querySelectorAll("li[data-branch]")) {
			const links = window.riwoReferenceIndex?.[item.dataset.branch];
			if (!links) continue;
			const topic = item.querySelector("a");
			const branch = document.createElement("details");
			branch.dataset.branch = item.dataset.branch;
			delete item.dataset.branch;
			const summary = document.createElement("summary");
			summary.append(topic);
			const list = document.createElement("ul");
			for (const [url, label] of links) {
				const row = document.createElement("li");
				// Generated symbols inherit the topic's translation status.
				const link = topic.cloneNode(true);
				link.href = new URL(url, topic.href);
				link.firstChild.textContent = label;
				row.append(link);
				list.append(row);
			}
			branch.append(summary, list);
			item.append(branch);
		}

		// Both languages load this same asset. Separate installations and snapshots
		// have distinct asset URLs, even when their page versions match.
		const scope = "riwo.docs.tree:" + document.currentScript.src + ":" + sidebar.dataset.version;
		const nodes = [...sidebar.querySelectorAll("details[data-branch]")];
		const activePath = new Set(nodes.filter(node => node.open));
		const filePrefix = "riwo.docs.tree:";
		// Some browsers isolate storage for each file: URL. A tab-local name can
		// carry disclosure state across local pages without changing their URLs.
		const useFileTab = location.protocol === "file:" && (!window.name || window.name.startsWith(filePrefix));
		function readFileState() {
			if (!window.name.startsWith(filePrefix)) return {};
			try { return JSON.parse(window.name.slice(filePrefix.length)) || {}; }
			catch { return {}; }
		}
		function remember() {
			const open = nodes.filter(node => node.open).map(node => node.dataset.branch);
			const saved = { open, scrollTop: sidebar.scrollTop };
			try {
				if (useFileTab) {
					const state = readFileState();
					state[scope] = saved;
					window.name = filePrefix + JSON.stringify(state);
				} else {
					sessionStorage.setItem(scope, JSON.stringify(saved));
				}
			} catch { /* Native disclosures continue to work when storage is disabled. */ }
		}
		function restore() {
			let saved;
			try {
				saved = useFileTab ? readFileState()[scope] : JSON.parse(sessionStorage.getItem(scope));
			} catch { /* The generated HTML already exposes the current page. */ }
			// Older tabs stored just the array of expanded branches.
			const branches = Array.isArray(saved) ? saved : saved?.open;
			let pathWasOpen = false;
			if (Array.isArray(branches)) {
				const open = new Set(branches);
				pathWasOpen = [...activePath].every(node => open.has(node.dataset.branch));
				for (const node of nodes) node.open = activePath.has(node) || open.has(node.dataset.branch);
			}
			// Restore the height of the tree before setting its scroll position.
			if (Number.isFinite(saved?.scrollTop)) sidebar.scrollTop = saved.scrollTop;
			const current = sidebar.querySelector('a[aria-current="page"]');
			if (current && sidebar.scrollHeight > sidebar.clientHeight) {
				const bounds = sidebar.getBoundingClientRect();
				const link = current.getBoundingClientRect();
				// Keep edge clicks in place, but fully reveal a newly opened path.
				const visible = link.bottom > bounds.top && link.top < bounds.bottom;
				if (visible && pathWasOpen && Number.isFinite(saved?.scrollTop)) return;
				if (link.top < bounds.top) sidebar.scrollTop += link.top - bounds.top;
				else if (link.bottom > bounds.bottom) sidebar.scrollTop += link.bottom - bounds.bottom;
			}
		}
		restore();
		// The toggle event is deferred. Observe the attribute so an immediate
		// navigation carries the most recent keyboard or pointer interaction.
		const toggles = new MutationObserver(remember);
		for (const node of nodes) toggles.observe(node, { attributes: true, attributeFilter: ["open"] });
		// Local navigation can copy window.name before the old page receives pagehide.
		if (useFileTab) {
			document.addEventListener("click", event => {
				if (event.target.closest("a[href]")) remember();
			}, true);
		}
		window.addEventListener("pagehide", remember);
		window.addEventListener("pageshow", event => { if (event.persisted) restore(); });
	}
	const disclosures = Array.from(document.querySelectorAll(".topbar details"));
	for (const disclosure of disclosures) {
		disclosure.addEventListener("toggle", () => {
			if (disclosure.open) {
				for (const sibling of disclosures) {
					if (sibling !== disclosure) sibling.open = false;
				}
			}
		});
		disclosure.addEventListener("focusout", (event) => {
			if (!disclosure.contains(event.relatedTarget)) disclosure.open = false;
		});
		disclosure.addEventListener("keydown", (event) => {
			if (event.key === "Escape") {
				disclosure.open = false;
				disclosure.querySelector("summary").focus();
			}
		});
	}
	for (const panel of document.querySelectorAll("details[data-collapse-at]")) {
		const query = window.matchMedia("(max-width: " + panel.dataset.collapseAt + ")");
		const resize = () => { panel.open = !query.matches; };
		resize();
		query.addEventListener("change", resize);
	}
	// Translations share section IDs but have different paragraph heights. Carry
	// the offset within the current section only when following a language link.
	// A temporary fragment works with file: URLs and never reaches an HTTP server.
	function readingSections() {
		const sections = [{ id: "", start: 0 }];
		for (const heading of document.querySelectorAll("main :is(h2,h3,h4,section)[id]")) {
			const margin = parseFloat(getComputedStyle(heading).scrollMarginTop);
			sections.push({ id: heading.id, start: scrollY + heading.getBoundingClientRect().top - margin });
		}
		return sections;
	}
	function readingPosition() {
		const height = document.documentElement.scrollHeight;
		if (scrollY + innerHeight >= height - 2) return "bottom";
		const sections = readingSections();
		const index = sections.findLastIndex(section => section.start <= scrollY + 1);
		const { id, start } = sections[index];
		const end = sections[index + 1]?.start ?? height;
		const offset = Math.max(0, scrollY - start) / Math.max(1, end - start);
		const position = id + ":" + offset.toFixed(6);
		// A category can span hundreds of rows. Match the visible symbol by its
		// relative URL so a wrapped name or a different row height causes no drift.
		const category = document.getElementById(id)?.closest(".api-category");
		if (category) {
			const top = parseFloat(getComputedStyle(document.getElementById(id)).scrollMarginTop);
			for (const link of category.querySelectorAll(".api-index a")) {
				const rect = link.getBoundingClientRect();
				if (rect.bottom > top && rect.top < innerHeight)
					return position + ":" + encodeURIComponent(link.getAttribute("href")) + ":" + rect.top;
			}
		}
		return position;
	}
	const language = document.querySelector(".language");
	language?.addEventListener("click", event => {
		const link = event.target.closest("a[hreflang]");
		if (!link || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
		if (link.hasAttribute("aria-current")) {
			event.preventDefault();
			language.open = false;
		} else if (scrollY > 2 && !link.querySelector("small")) {
			event.preventDefault();
			const url = new URL(link.href);
			url.hash = "riwo-reading=" + readingPosition();
			location.assign(url);
		}
	});
	if (location.hash.startsWith("#riwo-reading=")) {
		window.addEventListener("pageshow", () => {
			const [id, offset, symbol, screenTop] = location.hash.slice("#riwo-reading=".length).split(":");
			const height = document.documentElement.scrollHeight;
			const sections = readingSections();
			const index = sections.findIndex(section => section.id === id);
			const url = new URL(location.href);
			url.hash = index > 0 ? id : "";
			history.replaceState(history.state, "", url);
			if (offset === undefined && id === "bottom") scrollTo(0, height);
			else if (index >= 0 && offset >= 0 && offset <= 1) {
				if (symbol && Number.isFinite(Number(screenTop))) {
					const link = Array.from(document.querySelectorAll(".api-index a"))
						.find(item => encodeURIComponent(item.getAttribute("href")) === symbol);
					if (link) {
						scrollBy(0, link.getBoundingClientRect().top - Number(screenTop));
						return;
					}
				}
				const start = sections[index].start;
				const end = sections[index + 1]?.start ?? height;
				scrollTo(0, start + offset * (end - start));
			}
		}, { once: true });
	}
	const contents = document.querySelector(".contents");
	if (contents) {
		const sections = Array.from(contents.querySelectorAll('a[href^="#"]'), link => ({
			link, heading: document.getElementById(link.hash.slice(1))
		})).filter(section => section.heading);
		const pinned = () => sections.find(section => section.link.hash === location.hash);
		let destination = pinned();
		let active;
		let pending = false;
		function mark(section) {
			if (!section || active === section) return;
			active?.link.removeAttribute("aria-current");
			active = section;
			active.link.setAttribute("aria-current", "location");
			const bounds = contents.getBoundingClientRect();
			const selected = active.link.getBoundingClientRect();
			if (contents.clientHeight < contents.scrollHeight && selected.height) {
				if (selected.top < bounds.top) contents.scrollTop += selected.top - bounds.top;
				if (selected.bottom > bounds.bottom) contents.scrollTop += selected.bottom - bounds.bottom;
			}
		}
		function update() {
			pending = false;
			if (!sections.length) return;
			const line = parseFloat(getComputedStyle(sections[0].heading).scrollMarginTop) + 2;
			const atEnd = window.scrollY > 0 &&
				window.scrollY + window.innerHeight >= document.documentElement.scrollHeight - 2;
			if (destination) {
				const top = destination.heading.getBoundingClientRect().top;
				// Several short sections at the end can share a scroll position.
				if (Math.abs(top - line) <= 5 || (atEnd && top >= line - 5 && top < innerHeight)) {
					mark(destination);
					return;
				}
				destination = undefined;
			}
			let current = sections[0];
			for (const section of sections) {
				if (!atEnd && section.heading.getBoundingClientRect().top > line) break;
				current = section;
			}
			mark(current);
		}
		function schedule() {
			if (pending) return;
			pending = true;
			requestAnimationFrame(update);
		}
		function followHash() {
			destination = pinned();
			mark(destination);
			schedule();
		}
		window.addEventListener("scroll", schedule, { passive: true });
		window.addEventListener("resize", schedule);
		window.addEventListener("hashchange", followHash);
		window.addEventListener("pageshow", followHash);
		// Clicking the address already in the URL does not emit hashchange.
		contents.addEventListener("click", event => {
			const link = event.target.closest("a");
			if (link && !event.ctrlKey && !event.metaKey && !event.shiftKey && !event.altKey) {
				destination = sections.find(section => section.link === link);
				mark(destination);
				schedule();
			}
		});
		schedule();
	}
	// Soft breaks leave the declaration's text and original line breaks intact for copying.
	function markSignatureBreaks(code) {
		const source = code.textContent;
		if (/^\s*#|R"/m.test(source)) return;

		const tokens = /\/\/[^\n]*|\/\*[\s\S]*?\*\/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\btemplate[ \t]*<|\b(?:decltype|sizeof|noexcept|requires|alignof)[ \t]*\(|[()[\]{}<>]|,[ \t]*| (?:=|and|or) +| (?=requires\b)/g;
		const pairs = { "(": ")", "[": "]", "{": "}", "<": ">" };
		const closing = [];
		const parts = document.createDocumentFragment();
		let parameterList = false;
		let start = 0;
		function breakAt(offset) {
			if (offset >= source.length || source[offset] === "\n") return;
			parts.append(source.slice(start, offset), document.createElement("wbr"));
			start = offset;
		}
		for (const match of source.matchAll(tokens)) {
			const token = match[0];
			if (/^["'/]/.test(token)) continue;
			const end = match.index + token.length;
			const open = token[token.length - 1];
			if (pairs[open]) {
				if (!closing.length) {
					parameterList = token === "(" || token.startsWith("template");
					if (token === "(" && !/[\s)]/.test(source[end])) {
						const lineStart = source.lastIndexOf("\n", match.index) + 1;
						if (/\S/.test(source.slice(lineStart, match.index))) breakAt(end);
					}
				}
				closing.push(pairs[open]);
			} else if (token === closing[closing.length - 1]) {
				closing.pop();
				if (closing.length) continue;
				if (token === "]" && source.slice(end - 2, end + 1) === "]] ") breakAt(end + 1);
				// Keep trailing qualifiers together, including the closing parenthesis.
				if (parameterList && token === ")" && !/[\s(]/.test(source[match.index - 1]) &&
					/^ (?:const|noexcept)\b/.test(source.slice(end))) breakAt(match.index);
			} else if (token.startsWith(",")) {
				// Keep nested template arguments, callbacks and braced defaults together.
				if (parameterList && closing.length === 1) breakAt(end);
			} else if (token.startsWith(" ")) {
				if (!closing.length && !/^(?:0|default|delete);/.test(source.slice(end))) breakAt(end);
			}
		}
		if (start) {
			parts.append(source.slice(start));
			code.replaceChildren(parts);
		}
	}

	const languages = { cpp: "C++", cmake: "CMake", sh: "Shell", powershell: "PowerShell" };
	for (const pre of document.querySelectorAll("pre")) {
		if (pre.closest(".api-index")) continue;
		const code = pre.querySelector("code");
		if (!code) continue;
		if (pre.classList.contains("api-signature")) markSignatureBreaks(code);
		const wrapper = document.createElement("div");
		wrapper.className = "code-block";
		const toolbar = document.createElement("div");
		toolbar.className = "code-tools";
		const language = Array.from(code.classList).find(name => name.startsWith("language-"))?.slice(9);
		if (language && language !== "text") toolbar.append(languages[language] || language);
		const button = document.createElement("button");
		button.type = "button";
		button.className = "copy";
		button.textContent = controls.copy;
		pre.before(wrapper);
		toolbar.append(button);
		wrapper.append(toolbar, pre);
		button.addEventListener("click", async () => {
			try {
				await navigator.clipboard.writeText(code.textContent);
				button.textContent = controls.copied;
			} catch {
				const range = document.createRange();
				range.selectNodeContents(code);
				const selection = window.getSelection();
				selection.removeAllRanges();
				selection.addRange(range);
				button.textContent = controls.copyFailed;
			}
			window.setTimeout(() => { button.textContent = controls.copy; }, 1800);
		});
	}

	const input = document.querySelector("[data-search-index]");
	if (!input) return;
	const form = input.closest("form");
	const results = document.getElementById("search-results");
	const feedback = document.getElementById("search-feedback");
	const indexUrl = new URL(input.dataset.searchIndex, document.baseURI);
	let entries = [];
	let ready = false;
	function close() {
		results.hidden = true;
		results.replaceChildren();
		feedback.textContent = "";
	}
	function search() {
		close();
		const query = input.value.trim().toLocaleLowerCase();
		if (!query || !ready) return;
		const words = query.split(/\s+/);
		const symbolQuery = query.replace(/\(\)$/, "");
		const containsWords = text => words.every(word => text.includes(word));
		const matches = [];
		for (const entry of entries) {
			const title = entry.title.toLocaleLowerCase();
			const pageTerms = (entry.module + " " + title).toLocaleLowerCase();
			let primaryMatch = false;
			for (const symbol of entry.symbols) {
				const name = symbol.name.toLocaleLowerCase();
				// A specialization may be spelled lock_free_queue<T, ...>::enqueue.
				// Also accept the owner as it appears in the module index.
				const ownerName = name.replace(/<[^<>]*>(?=::)/g, "");
				const leaf = name.slice(name.lastIndexOf(":") + 1);
				const terms = (symbol.id + " " + name + " " + symbol.signature).toLocaleLowerCase();
				const exact = name === symbolQuery || ownerName === symbolQuery || symbol.id.toLocaleLowerCase() === query;
				const short = leaf === symbolQuery;
				const matchesTerms = ownerName.includes(symbolQuery) ||
					(containsWords(terms + " " + pageTerms) && words.some(word => terms.includes(word)));
				if (!exact && !short && !matchesTerms) continue;
				if (symbol.primary) primaryMatch = true;
				const rank = exact || (short && symbol.primary) ? 0 : short ? 1 : name.includes(query) ? 3 : 4;
				matches.push({ entry, symbol, rank });
			}
			if (!primaryMatch && containsWords(pageTerms + " " + entry.text.toLocaleLowerCase())) {
				const rank = title === query ? 0 : containsWords(title) ? 2 : 5;
				matches.push({ entry, rank });
			}
		}
		matches.sort((a, b) => a.rank - b.rank);
		if (matches.length === 0) {
			feedback.textContent = input.dataset.empty;
			return;
		}
		for (const { entry, symbol } of matches.slice(0, 12)) {
			const row = document.createElement("li");
			const link = document.createElement("a");
			const url = new URL(entry.url, indexUrl);
			if (symbol && !symbol.primary) url.hash = symbol.anchor;
			link.href = url.href;
			link.textContent = symbol ? symbol.name : entry.title;
			if (symbol) {
				const signature = document.createElement("code");
				signature.className = "search-signature";
				signature.textContent = symbol.signature;
				markSignatureBreaks(signature);
				link.append(signature);
			}
			const meta = document.createElement("small");
			meta.textContent = [symbol && !symbol.primary ? entry.title : entry.module, entry.statusLabel]
				.filter(Boolean).join(" · ");
			link.append(meta);
			row.append(link);
			results.append(row);
		}
		results.hidden = false;
	}
	async function load() {
		try {
			if (window.location.protocol === "file:") {
				await new Promise((resolve, reject) => {
					const script = document.createElement("script");
					const localIndex = new URL(indexUrl);
					localIndex.pathname = localIndex.pathname.replace(/\.json$/, ".js");
					script.src = localIndex.href;
					script.onload = resolve;
					script.onerror = reject;
					document.head.append(script);
				});
				entries = window.riwoLocalSearch;
			} else {
				const response = await fetch(indexUrl);
				if (!response.ok) throw new Error(response.statusText);
				entries = await response.json();
			}
			ready = true;
			if (form.contains(document.activeElement)) search();
		} catch {
			input.disabled = true;
			input.placeholder = input.dataset.failed;
		}
	}
	input.addEventListener("input", search);
	input.addEventListener("focus", search);
	form.addEventListener("submit", event => {
		event.preventDefault();
		const first = results.querySelector("a");
		if (first) first.click();
	});
	form.addEventListener("focusout", event => {
		if (!form.contains(event.relatedTarget)) close();
	});
	form.addEventListener("keydown", event => {
		const links = Array.from(results.querySelectorAll("a"));
		const current = links.indexOf(document.activeElement);
		if (event.key === "Escape") {
			input.focus();
			close();
		} else if (event.key === "ArrowDown" && links.length) {
			event.preventDefault();
			links[Math.min(current + 1, links.length - 1)].focus();
		} else if (event.key === "ArrowUp" && current >= 0) {
			event.preventDefault();
			(current === 0 ? input : links[current - 1]).focus();
		}
	});
	load();
})();
