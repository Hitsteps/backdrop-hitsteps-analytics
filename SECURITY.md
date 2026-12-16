# Security

The Hitsteps Analytics module adds the standard Hitsteps asynchronous tracking
tag to public HTML pages. It stores no visitor data and exposes no private
data outside the configured tracking destination.

## Scope

- The module adds one script tag and one settings page. It adds no own
  endpoints, database tables or cookie handling.
- The settings page is gated by the `administer hitsteps analytics`
  permission, which by default is granted to administrators only.
- The tracking code is validated to a strict 32-hex form before it is emitted,
  so the tag URL cannot be turned into an arbitrary script origin.

## Reporting

Report security issues to the Backdrop Security Team
(<security@backdropcms.org>) and to the module maintainers listed in the
"Current Maintainers" section of README.md. Do not open a public issue with
security details until the report is resolved.
