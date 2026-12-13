# Changelog

## 1.0.0 - 2026-12-03

- Initial module: configurable Hitsteps tracking tag for Backdrop CMS.
- Settings page at admin/config/system/hitsteps-analytics (permission:
  administer hitsteps analytics).
- Tracking code normalized to 32 hex characters; empty or invalid codes fail
  closed and emit nothing.
- Tag added to successful public HTML GET/HEAD responses only. Admin routes
  are excluded unconditionally (no setting can re-enable tracking there), as
  are user routes (`/user`, `/user/*`), error pages (404, access denied and
  any real 4xx/5xx status), redirects, JSON/file/AJAX responses and configured
  excluded paths.
- Ajax responses are marked uncacheable so a tag-less response is never stored
  in Backdrop's page cache; the tag is emitted for HEAD too so the cached copy
  always carries it (the platform suppresses the HEAD body itself). Warm-cache
  reads: Backdrop serves the anonymous page cache in the
  BACKDROP_BOOTSTRAP_PAGE_CACHE phase before any module hook runs, so an XHR on
  a plain-GET-warmed URL receives the platform's shared cached page (with the
  tag) unless the required settings.php guard is installed. On sites with the
  anonymous cache enabled the guard is a documented site-owner installation
  step (README install step 6; tests/settings-guard.php in the repo): it
  matches the module's own X-Requested-With XMLHttpRequest check and calls
  backdrop_page_is_cacheable(FALSE) before the cache bootstrap, so warm AJAX
  reads are served freshly with zero tags and the tag-free response is never
  stored over the tagged public copy. The module never writes to settings.php;
  removal on uninstall is documented (strip the BEGIN/END marker block).
- Deduplicates an existing executable Hitsteps tracking tag (canonical
  hitsteps.dev/code or legacy edgecdnplus.com/code loader) from the theme or
  another plugin. Inert markup never counts as an installed tag: non-JavaScript
  types (application/json, application/ld+json, text/template, text/plain,
  text/html), escaped `<pre>`/`<code>` samples, plain mentions of the tracking
  URL, and a literal `src="https://hitsteps.dev/code…"` inside a quoted
  data attribute value are all ignored (real attributes are parsed; supported
  types are the classic JavaScript MIME types and `module`).
- No visitor data stored locally; GPL-2.0-or-later.
