<?php

/**
 * @file
 * Hitsteps Analytics loader logic.
 *
 * Pure PHP with no Backdrop dependency so tests/run-unit.php can exercise it
 * with plain PHP. The code contract and the loader tag are the same as the
 * Hitsteps Plesk extension (integrations/plesk/ext/hitsteps/plib/library/Code.php)
 * and the Craft plugin (integrations/craftcms Loader): the current tag URL is
 * https://hitsteps.dev/code?code=<32-hex>; older executable loaders that still
 * count as "already tracked" are edgecdnplus.com/code, white-label
 * <sub>.hitsteps.com/code and the legacy hitsteps.com/track.php variants.
 */

const HITSTEPS_ANALYTICS_SCRIPT_HOST = 'hitsteps.dev';
const HITSTEPS_ANALYTICS_LEGACY_SCRIPT_HOST = 'edgecdnplus.com';

/**
 * A Hitsteps loader path: hitsteps.dev/code or edgecdnplus.com/code, or code.js
 * (today's tag, the earlier tag and the dashboard's advanced tracker),
 * <sub>.hitsteps.com/code (white-label hosts), or a legacy hitsteps.com
 * track.php / track.js.php / track.min.js.php. The tracker-manifest.json or
 * tracking-code pages and hitsteps.dev/codes.js are not.
 */
const HITSTEPS_ANALYTICS_LOADER_PATH = '(?:(?:(?:edgecdnplus|hitsteps)\\.com|hitsteps\\.dev)/code(?:\\.js)?(?![\\w.-])'
  . '|hitsteps\\.com/track(?:\\.min)?(?:\\.js)?\\.php(?![\\w.-]))';

/** A src/data-src value that loads Hitsteps: the URL itself starts with the loader host. */
const HITSTEPS_ANALYTICS_SRC_LOADER = '~^\\s*(?:https?:)?//(?:[a-z0-9-]+\\.)*' . HITSTEPS_ANALYTICS_LOADER_PATH . '~i';

/**
 * A loader inside inline script code. No "//" is required right before the
 * host: the classic snippets build the URL as protocol + '//' + host +
 * 'edgecdnplus.com/code...'.
 */
const HITSTEPS_ANALYTICS_INLINE_LOADER = '~(?<![\\w.-])(?:[a-z0-9-]+\\.)*' . HITSTEPS_ANALYTICS_LOADER_PATH . '~i';

/** The attributes of a start tag (quoted values may contain ">"). */
const HITSTEPS_ANALYTICS_TAG_ATTRS = '(?:[^>"\']++|"[^"]*+"|\'[^\']*+\')*+';

/**
 * The next token that matters: a comment start, the start tag of an element
 * whose content is text rather than tags (script, style, textarea, title, ...),
 * an <img> tag, any other element start tag (so a "<script" inside a quoted
 * attribute value is consumed as attribute text, never loader markup), or
 * </head>. Groups: 1 raw-text element name, 2 its attributes, 3 img
 * attributes, 4 other element name, 5 its attributes.
 */
const HITSTEPS_ANALYTICS_TOKEN = '~<!--'
  . '|<(script|style|textarea|title|xmp|template|noembed|noframes)\\b(' . HITSTEPS_ANALYTICS_TAG_ATTRS . ')>'
  . '|<img\\b(' . HITSTEPS_ANALYTICS_TAG_ATTRS . ')>'
  . '|<([a-zA-Z][a-zA-Z0-9:-]*)\\b(' . HITSTEPS_ANALYTICS_TAG_ATTRS . ')>'
  . '|</head\\s*>~i';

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

/** The canonical asynchronous loader tag. */
function hitsteps_analytics_script_tag($code) {
  return '<script src="https://' . HITSTEPS_ANALYTICS_SCRIPT_HOST . '/code?code=' . $code . '" async></script>';
}

/**
 * Parse the attribute text of a start tag (everything between the tag name and
 * the closing ">") into name => value pairs, following the HTML tokenizer:
 * a name ends at whitespace / "=" / "/" / ">", a value is a double-quoted,
 * single-quoted or unquoted run, and a quoted value may contain "=", ">", "/"
 * or even a full 'src="…"' without ending the attribute. So a literal
 * src="https://hitsteps.dev/code?code=…" inside a data-* example attribute can
 * never be mistaken for the tag's own src. The lower-cased name maps to the raw
 * (still entity-encoded) value; a valueless attribute maps to NULL.
 *
 * @return array<string, ?string>
 */
function _hitsteps_analytics_parse_attrs($text) {
  $attrs = array();
  $len = strlen($text);
  $i = 0;
  while ($i < $len) {
    while ($i < $len && ctype_space($text[$i])) {
      $i++;
    }
    if ($i >= $len) {
      break;
    }
    if (strpbrk($text[$i], "<>/=") !== FALSE) {
      $i++;
      continue;
    }
    $name = '';
    while ($i < $len && !ctype_space($text[$i]) && $text[$i] !== '=' && $text[$i] !== '/' && $text[$i] !== '>') {
      $name .= $text[$i++];
    }
    if ($name === '') {
      $i++;
      continue;
    }
    while ($i < $len && ctype_space($text[$i])) {
      $i++;
    }
    $value = NULL;
    if ($i < $len && $text[$i] === '=') {
      $i++;
      while ($i < $len && ctype_space($text[$i])) {
        $i++;
      }
      if (($i < $len && $text[$i] === '"') || ($i < $len && $text[$i] === "'")) {
        $quote = $text[$i++];
        $start = $i;
        $end = strpos($text, $quote, $i);
        if ($end === FALSE) {
          $value = substr($text, $start);
          $i = $len;
        }
        else {
          $value = substr($text, $start, $end - $start);
          $i = $end + 1;
        }
      }
      else {
        $start = $i;
        while ($i < $len && !ctype_space($text[$i]) && $text[$i] !== '>') {
          $i++;
        }
        $value = rtrim(substr($text, $start, $i - $start), '/');
      }
    }
    $attrs[strtolower($name)] = $value;
  }
  return $attrs;
}

/**
 * True when the tag's own src (or consent-manager data-src) attribute holds a
 * loader URL. Only the real attributes count: a literal src="…" that appears
 * inside a different attribute's quoted value is parsed as that value's text,
 * never as this tag's src.
 */
function _hitsteps_analytics_src_is_loader($attributes) {
  $attrs = _hitsteps_analytics_parse_attrs($attributes);
  foreach (array('src', 'data-src') as $key) {
    if (isset($attrs[$key]) && $attrs[$key] !== NULL) {
      $url = html_entity_decode($attrs[$key], ENT_QUOTES | ENT_HTML5, 'UTF-8');
      if (preg_match(HITSTEPS_ANALYTICS_SRC_LOADER, $url) === 1) {
        return TRUE;
      }
    }
  }
  return FALSE;
}

/**
 * Whether a <script> start tag actually loads executable JavaScript (as
 * opposed to an inert payload, which must never count as an installed
 * Hitsteps loader). Inert types are everything that is not a JavaScript MIME
 * type or "module": application/json, application/ld+json, text/template,
 * text/plain, text/html, image/svg+xml, … A missing type, an explicit empty
 * type, or a supported JavaScript type (with any ";charset=…" parameters
 * stripped) means the script executes; everything else is inert.
 */
function _hitsteps_analytics_script_is_executable($attributes) {
  $attrs = _hitsteps_analytics_parse_attrs($attributes);
  if (!isset($attrs['type']) || $attrs['type'] === NULL || trim($attrs['type']) === '') {
    // An absent or explicit empty type means classic JavaScript.
    return TRUE;
  }
  $type = strtolower(html_entity_decode($attrs['type'], ENT_QUOTES | ENT_HTML5, 'UTF-8'));
  $type = trim(preg_replace('/;.*$/', '', $type));
  if ($type === 'module') {
    return TRUE;
  }
  $js_mime_types = array(
    'text/javascript',
    'application/javascript',
    'application/x-javascript',
    'text/ecmascript',
    'application/ecmascript',
    'text/jscript',
  );
  return in_array($type, $js_mime_types, TRUE);
}

/**
 * Left-to-right token pass, like the browser's: comments are skipped, and a
 * raw-text element runs to its own closing tag (so a "</head>" or "<img" in
 * an inline script is script text). Any other start tag is consumed whole
 * (including its quoted attribute values), so "<script>…" shown inside an
 * attribute value is text, not markup. Linear: the regex only finds start
 * tags, strpos finds the ends. With $until_head_end it stops after the first
 * </head>. Returns NULL when PCRE gives up on a start tag.
 *
 * @return list<array{type: string, offset: int, name?: string, attributes?: string, content?: string}>|null
 */
function _hitsteps_analytics_scan($html, $until_head_end = FALSE) {
  $tokens = array();
  $offset = 0;
  $length = strlen($html);
  while ($offset < $length) {
    $found = preg_match(HITSTEPS_ANALYTICS_TOKEN, $html, $m, PREG_OFFSET_CAPTURE | PREG_UNMATCHED_AS_NULL, $offset);
    if ($found === FALSE) {
      return NULL;
    }
    if ($found === 0) {
      break;
    }
    $text = $m[0][0];
    $at = $m[0][1];
    $end = $at + strlen($text);
    if ($text === '<!--') {
      $close = strpos($html, '-->', $end);
      $offset = $close === FALSE ? $length : $close + 3;
    }
    elseif ($m[1][0] !== NULL) {
      $name = strtolower($m[1][0]);
      list($content_end, $offset) = _hitsteps_analytics_closing_tag($html, $name, $end);
      $tokens[] = array(
        'type' => 'raw',
        'offset' => $at,
        'name' => $name,
        'attributes' => (string) $m[2][0],
        'content' => substr($html, $end, $content_end - $end),
      );
    }
    elseif ($m[3][0] !== NULL) {
      $tokens[] = array('type' => 'img', 'offset' => $at, 'attributes' => $m[3][0]);
      $offset = $end;
    }
    elseif ($m[4][0] !== NULL) {
      // Any other element start tag: consume the tag including its quoted
      // attribute values, so "<script>…" inside an attribute value is text.
      $offset = $end;
    }
    else {
      $tokens[] = array('type' => 'head_end', 'offset' => $at);
      $offset = $end;
      if ($until_head_end) {
        break;
      }
    }
  }
  return $tokens;
}

/**
 * Where a raw-text element's content ends and scanning resumes:
 * [start of "</name", end of that closing tag]. Without a closing tag the
 * content runs to the end of the document, as in a browser.
 *
 * @return array{int, int}
 */
function _hitsteps_analytics_closing_tag($html, $name, $from) {
  $length = strlen($html);
  $needle = '</' . $name;
  while (($pos = stripos($html, $needle, $from)) !== FALSE) {
    $after = $pos + strlen($needle);
    if ($after >= $length || strpbrk($html[$after], " \t\n\r\f/>") !== FALSE) {
      $gt = strpos($html, '>', $after);
      return array($pos, $gt === FALSE ? $length : $gt + 1);
    }
    $from = $after;
  }
  return array($length, $length);
}

/**
 * Offset of the first </head> that is markup, not inside a comment, script or
 * other raw-text element. NULL when the page has no usable </head>.
 */
function _hitsteps_analytics_head_close_pos($html) {
  $tokens = _hitsteps_analytics_scan($html, TRUE);
  if ($tokens === NULL) {
    $pos = stripos($html, '</head>');
    return $pos === FALSE ? NULL : $pos;
  }
  foreach ($tokens as $t) {
    if ($t['type'] === 'head_end') {
      return $t['offset'];
    }
  }
  return NULL;
}

/**
 * True when the page already carries an executable Hitsteps loader (manual
 * paste, another plugin): a <script> or <img> (also inside <noscript>) whose
 * src points at a loader URL, or an inline script that loads one (the
 * dashboard snippet). Page text that only quotes a Hitsteps URL does not
 * count: visible text, escaped <pre>/<code> samples, href links, comments,
 * <textarea> content, inert JSON/template script payloads and "<script>"
 * text inside a quoted attribute value.
 */
function hitsteps_analytics_has_loader($html) {
  if (stripos($html, HITSTEPS_ANALYTICS_SCRIPT_HOST) === FALSE
      && stripos($html, HITSTEPS_ANALYTICS_LEGACY_SCRIPT_HOST) === FALSE
      && stripos($html, 'hitsteps.com') === FALSE) {
    return FALSE;
  }
  $tokens = _hitsteps_analytics_scan($html);
  if ($tokens === NULL) {
    // PCRE gave up on a start tag: keep the old substring check, which can
    // only skip a tag.
    $lower = strtolower($html);
    return strpos($lower, HITSTEPS_ANALYTICS_SCRIPT_HOST . '/code') !== FALSE
      || strpos($lower, HITSTEPS_ANALYTICS_LEGACY_SCRIPT_HOST . '/code') !== FALSE
      || strpos($lower, 'hitsteps.com/track') !== FALSE;
  }
  foreach ($tokens as $t) {
    if ($t['type'] === 'img' && _hitsteps_analytics_src_is_loader($t['attributes'])) {
      return TRUE;
    }
    if ($t['type'] === 'raw' && $t['name'] === 'script') {
      if (!_hitsteps_analytics_script_is_executable($t['attributes'])) {
        // An inert JSON / template payload never counts as an installed loader,
        // even when its src or content names a Hitsteps URL.
        continue;
      }
      if (_hitsteps_analytics_src_is_loader($t['attributes'])) {
        return TRUE;
      }
      if (preg_match(HITSTEPS_ANALYTICS_INLINE_LOADER, str_replace('\\/', '/', $t['content'])) === 1) {
        return TRUE;
      }
    }
  }
  return FALSE;
}

/**
 * Inject one loader before the first real </head>. Returns
 * array($html, NULL) when it was added, or the unchanged html with the reason
 * ('invalid_code', 'no_head', 'already_present').
 */
function hitsteps_analytics_inject($html, $code) {
  $code = hitsteps_analytics_normalize_code($code);
  if ($code === NULL) {
    return array($html, 'invalid_code');
  }
  $pos = _hitsteps_analytics_head_close_pos($html);
  if ($pos === NULL) {
    return array($html, 'no_head');
  }
  if (hitsteps_analytics_has_loader($html)) {
    return array($html, 'already_present');
  }
  return array(substr($html, 0, $pos) . hitsteps_analytics_script_tag($code) . substr($html, $pos), NULL);
}
