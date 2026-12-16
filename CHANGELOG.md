# Changelog

## 1.0.0 - 2026-12-03

- Initial module: configurable Hitsteps tracking tag for Backdrop CMS.
- Settings page at admin/config/system/hitsteps-analytics (permission:
  administer hitsteps analytics).
- The settings field accepts the complete tracking snippet paste or the bare
  code and normalizes it to 32 hex characters; empty or invalid codes fail
  closed and emit nothing.
- The tag is added through Backdrop's normal page rendering (backdrop_add_js,
  external script with the async attribute, in the page head), so Backdrop's
  anonymous page cache stores the tagged page and no settings.php step is
  needed.
- The tag is added to public HTML pages only. Admin routes (Backdrop's
  admin-path map plus the admin/ prefix) are excluded unconditionally, as are
  user routes (`/user`, `/user/*`), error pages (404, access denied and any
  real 4xx/5xx status), redirects, non-HTML responses (AJAX, JSON and file
  deliveries never render the page) and configured excluded paths.
- The module does not detect a Hitsteps tag added another way (theme, manual
  paste or another module); enable it only once per site.
- No visitor data stored locally; GPL v2.
