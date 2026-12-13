# Security

The Hitsteps Analytics module adds the standard Hitsteps asynchronous tracking
tag to public HTML pages. It stores no visitor data and exposes no private
data outside the configured tracking destination.

## Scope

- The module only injects a script tag; it does not add any own endpoints,
  database tables, cookie handling or admin user surface.
- The settings page is gated by the `administer hitsteps analytics`
  permission, which by default is granted to administrators only.
- The tracking code is validated to a strict 32-hex form before it is emitted,
  so the tag URL cannot be turned into an arbitrary script origin.

## Reporting

Report security issues privately through the Hitsteps support page
(<https://www.hitsteps.com/support.php>). Do not open a public issue with
security details until a maintainer for this module is listed.
