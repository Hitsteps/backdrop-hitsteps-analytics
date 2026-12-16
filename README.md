Hitsteps Analytics for Backdrop CMS
===================================

Hitsteps Analytics adds the standard Hitsteps tracking tag to your public
pages and nothing else. Visitors, referrers, pages and goals appear in your
Hitsteps dashboard, with no visitor data stored on your own server.

Requirements
------------

- Backdrop CMS 1.x
- A [Hitsteps account](https://www.hitsteps.com): the tracking tag is only
  added with a valid tracking code from your account.

Installation
------------

- Install this module using the official Backdrop CMS instructions at
  https://docs.backdropcms.org/documentation/extend-with-modules.

- Visit the settings page under Administration > Configuration > System >
  Hitsteps Analytics (admin/config/system/hitsteps-analytics), paste your
  Hitsteps tracking code (or the full tracking snippet) and enable it.

Tracking notes
--------------

- The tag is added to public HTML pages only. Admin pages, user pages, error
  pages (403, 404 and other errors), non-HTML responses (JSON, AJAX and file
  downloads) and the paths you list under Excluded paths are never tagged.
- With Backdrop's anonymous page cache enabled, the cached page includes the
  tag; no extra configuration is needed.
- The module does not detect a Hitsteps tag added another way (theme, manual
  paste or another module). Enable it only once per site.

Issues
------

Bugs and feature requests should be reported in [the Issue Queue][issues].

[issues]: https://github.com/Hitsteps/backdrop-hitsteps-analytics/issues

Current Maintainers
-------------------

- [sanarena](https://github.com/sanarena).
- Seeking additional maintainers.

Credits
-------

- Hitsteps: module development and maintenance.

License
-------

This project is GPL v2 software.
See the LICENSE.txt file in this directory for complete text.

AI assistance
-------------

This module was developed with the assistance of AI, in line with the
Backdrop AI policy (https://backdropcms.org/ai-policy).
