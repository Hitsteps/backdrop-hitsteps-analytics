# Hitsteps Analytics for Backdrop CMS

Add Hitsteps visitor analytics to your Backdrop site in a couple of minutes.

The module adds the Hitsteps asynchronous tracking tag to your public pages and
leaves the rest of your site alone. All visitor analytics (visitors, referring
sites, pages, goals, session recordings and heatmaps on your plan) appear in
your Hitsteps dashboard, with no visitor data stored on your own server.

## Requirements

- Backdrop CMS 1.x (PHP 7.3 or newer)
- A [Hitsteps account](https://www.hitsteps.com/register.php?utm_source=backdrop&utm_medium=module&utm_campaign=backdrop_module)

A Hitsteps account is required before the tag can emit: the module tracks only
with a valid 32-character tracking code from a Hitsteps account and stays fully
inert (no tag, no requests) until one is saved and tracking is enabled. The tag
itself is the standard asynchronous Hitsteps loader; visitor data is handled on
Hitsteps' side under the account's agreement.

## Install

1. Download the `hitsteps_analytics-1.0.0.zip` archive.
2. Extract the `hitsteps_analytics` folder into your site's `modules/`
   directory.
3. On the Administration page, go to Modules, find Hitsteps Analytics and
   enable it.
4. Go to **Configuration → System → Hitsteps Analytics** and paste your
   Hitsteps tracking code (or the full tracking snippet) from your Hitsteps
   account.
5. Tick **Enable Hitsteps Analytics** and save.
6. **Required when the anonymous page cache is enabled** (Configuration →
   System → Performance → "Cache pages for anonymous users"): install the
   warm-cache AJAX guard described in the next section. Without it, an
   `XMLHttpRequest` on a warmed public URL receives the platform's cached page
   (with the tag).

The tracking tag is only added once you save a valid tracking code and switch
the module on. Until then nothing is added to any page.

## Tag-free AJAX on websites with the page cache (required when caching on)

This companion step is **required for sites that run with Backdrop's anonymous
page cache enabled** (Configuration → System → Performance → "Cache pages for
anonymous users"). With the cache on, a warmed public URL is served straight
from the platform cache in the `BACKDROP_BOOTSTRAP_PAGE_CACHE` phase — before
any module hook runs — so an `XMLHttpRequest` on that URL receives the same
cached public page as everyone else (with the tag). The tag is inert unless
the XHR caller injects the response's `responseText` into the DOM as executable
markup, but sites that want tag-free HTML on warmed AJAX reads install this
request-only guard in `settings.php`, directly after the opening `<?php`:

```php
// BEGIN_HITSTEPS_ANALYTICS_WARM_CACHE_GUARD
if (isset($_SERVER['HTTP_X_REQUESTED_WITH'])
  && strtolower(trim($_SERVER['HTTP_X_REQUESTED_WITH'])) === 'xmlhttprequest') {
  backdrop_page_is_cacheable(FALSE);
}
// END_HITSTEPS_ANALYTICS_WARM_CACHE_GUARD
```

The check matches the module's own `XMLHttpRequest` test exactly. Marking the
request uncacheable before the cache bootstrap means Backdrop delivers warm
AJAX reads freshly (zero tags) and never stores that tag-free response over the
tagged public copy; ordinary GET/HEAD caching and the tagged cached page are
untouched. This step is performed by the site owner only (it is install step 6
above, required when the anonymous page cache is enabled) — the module itself
never writes to `settings.php` or any other site setting. On uninstall, remove
the same lines again (marked by the BEGIN/END comments); no other cleanup is
needed.

## What gets the tag

The tag is added to successful public HTML pages only:

- Admin pages (`/admin`, `/admin/*`) are always excluded — there is no setting
  that re-enables tracking there, and they are marked uncacheable so a tag-less
  admin copy can never be stored in Backdrop's page cache.
- User login, registration and profile pages (`/user`, `/user/*`) and error
  pages (404, access denied, any real 4xx/5xx response, including pages that
  set their own HTTP 500) are never tracked.
- JSON, AJAX and file responses are never modified. An XMLHttpRequest that
  renders public HTML gets zero tags, and its (tag-less) response is marked
  uncacheable so it can never be stored and later served as the public copy.
  Warm-cache reads on sites with the anonymous page cache: Backdrop serves the
  cached public page in the `BACKDROP_BOOTSTRAP_PAGE_CACHE` phase, before any
  module hook runs, so an XHR on a URL that a plain GET has already cached
  receives the platform's shared cached page (with the tag) unless the
  `settings.php` guard from "Tag-free AJAX on websites with the page cache"
  (install step 6, required when caching is on) is installed, which bypasses
  the cache for XHR requests (zero tags, and the tag-free response is never
  stored). The tag is inert to the XHR caller
  unless the response's `responseText` is injected into the DOM as executable
  markup. With the tag served for GET and HEAD, ordinary public pages always
  have exactly one loader and every other excluded response has zero.
- Paths listed under "Excluded paths" are skipped; a trailing `*` excludes a
  matching prefix.
- If the page already carries an executable Hitsteps tracking tag (from the
  theme, the canonical `hitsteps.dev/code` loader, or the legacy
  `edgecdnplus.com/code` loader), the module does not add a second one. Only
  real attributes and supported JavaScript types count: an inert payload type
  (`application/json`, `application/ld+json`, `text/template`, `text/plain`,
  `text/html`, …) never counts as an installed tag even when its `src` names a
  Hitsteps URL, and a literal `src="https://hitsteps.dev/code?code=…"` that
  appears inside a quoted data attribute value is parsed as that attribute's
  text — both still receive the real loader. Escaped `<pre>`/`<code>` samples
  and plain prose that merely mentions the tracking URL are inert too.

The tag is emitted for GET and HEAD requests so that the copy stored in
Backdrop's page cache always carries it; the platform itself suppresses the
HEAD response body. It loads asynchronously, so it never blocks your page, and
it respects all browser and site settings for tracking scripts.

## Pause tracking

Return to the settings page, clear the "Enable Hitsteps Analytics" checkbox
and save. The tag stops being added to new page loads immediately.

## Uninstall

Go to Modules, and for Hitsteps Analytics use **Uninstall**. The module's
settings are removed from configuration; no other Backdrop settings are
touched. You can then delete the `hitsteps_analytics` module folder. If you
installed the warm-cache AJAX guard in `settings.php` (mandatory only when the
anonymous page cache is enabled, install step 6), remove those lines too (they
are bounded by the `BEGIN_HITSTEPS_ANALYTICS_WARM_CACHE_GUARD` /
`END_HITSTEPS_ANALYTICS_WARM_CACHE_GUARD` comments) — the module never edits
`settings.php`, so this is the only cleanup that step needs.

## Privacy

The module stores nothing on your server. It only adds the standard Hitsteps
tracking tag, so all data handling follows your Hitsteps agreement and the
tracking-script settings of your site.

## Maintainers

- Hitsteps — module owner and maintainer. Website: <https://www.hitsteps.com>.
  Support: <https://www.hitsteps.com/support.php>.

## Credits

- Hitsteps — development, testing and maintenance of this module.

## AI assistance

This module was developed with the assistance of AI, in line with the
[Backdrop AI policy](https://backdropcms.org/ai-policy).

## Support

Hitsteps help: <https://www.hitsteps.com/support.php>

## About this package

License: GPL-2.0-or-later. See LICENSE.txt. Changes are recorded in
CHANGELOG.md. Report issues privately through the Hitsteps support page rather
than the public Backdrop issue queue until a maintainer for this module is
listed there.
