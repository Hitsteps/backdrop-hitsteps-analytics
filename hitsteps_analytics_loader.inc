<?php

/**
 * @file
 * Hitsteps Analytics loader logic.
 *
 * Pure PHP with no Backdrop dependency: tracking-code validation and the
 * canonical loader URL. Empty or invalid codes fail closed and emit nothing.
 * The code contract is the Hitsteps tracking snippet: the canonical tag URL
 * is https://hitsteps.dev/code?code=<32-hex>.
 */

const HITSTEPS_ANALYTICS_SCRIPT_HOST = 'hitsteps.dev';

/**
 * Accept a pasted tracking snippet or <script> tag, the 37-char site code
 * (md5 + 5-char suffix) or the 32-hex form. Returns the 32 lowercase hex
 * chars, or NULL (empty/invalid fail closed and emit nothing).
 */
function hitsteps_analytics_normalize_code($input) {
  if (!is_scalar($input)) {
    return NULL;
  }
  $input = trim((string) $input);
  if ($input === '') {
    return NULL;
  }
  if (preg_match('/[?&](?:amp;)?code=([A-Za-z0-9]+)/', $input, $m)) {
    $input = $m[1];
  }
  if (!preg_match('/^([A-Fa-f0-9]{32})[A-Za-z0-9]{0,5}$/', $input, $m)) {
    return NULL;
  }
  return strtolower($m[1]);
}

/**
 * The canonical loader URL for a normalized 32-hex tracking code.
 */
function hitsteps_analytics_loader_url($code) {
  return 'https://' . HITSTEPS_ANALYTICS_SCRIPT_HOST . '/code?code=' . $code;
}
