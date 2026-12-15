// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

(() => {
	"use strict";

	const themeKey = "riwo.docs.theme";
	const languageKey = "riwo.docs.language";
	const root = document.documentElement;
	let select;

	function apply(value) {
		root.dataset.theme = value === "light" ? "light" : "dark";
		if (select) select.value = root.dataset.theme;
	}

	// This script runs in the head, before the stylesheet is painted.
	try {
		apply(localStorage.getItem(themeKey));
		const language = localStorage.getItem(languageKey);
		if (language && language !== root.lang) {
			const alternate = [...document.querySelectorAll('link[rel="alternate"][hreflang]')]
				.find(link => link.hreflang === language);
			if (alternate) {
				const url = new URL(alternate.href);
				url.search = location.search;
				url.hash = location.hash;
				location.replace(url);
				return;
			}
		}
	} catch {
		// The generated page already has a default theme and language.
	}

	document.addEventListener("DOMContentLoaded", () => {
		const languageMenu = document.querySelector(".language");
		// Save the choice before the reading-position handler can navigate.
		languageMenu?.addEventListener("click", event => {
			const link = event.target.closest("a[hreflang]");
			if (!link || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
			try {
				localStorage.setItem(languageKey, link.hreflang);
			} catch {
				// The language link still works when storage is unavailable.
			}
		}, { capture: true });

		const control = document.querySelector(".theme-control");
		select = control?.querySelector("select");
		if (!select) return;
		select.value = root.dataset.theme;
		control.hidden = false;
		select.addEventListener("change", () => {
			apply(select.value);
			try {
				localStorage.setItem(themeKey, select.value);
			} catch {
				// Storage may be unavailable in a local or private browser session.
			}
		});
	});

	window.addEventListener("storage", event => {
		if (event.key === themeKey || event.key === null) apply(event.newValue);
	});
})();
