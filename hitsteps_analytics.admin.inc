<?php

/**
 * @file
 * Admin configuration form for Hitsteps Analytics.
 */

/**
 * Form builder: Hitsteps Analytics settings.
 *
 * The site code is normalized to the 32-character hex form. An empty or
 * invalid code fails closed (no loader is emitted). Enabled tracking requires
 * a valid code.
 */
function hitsteps_analytics_settings_form($form, &$form_state) {
  hitsteps_analytics_ensure_loaded();
  $settings = config('hitsteps_analytics.settings');

  $form['enabled'] = array(
    '#type' => 'checkbox',
    '#title' => t('Enable Hitsteps Analytics'),
    '#description' => t('Add the Hitsteps tracking tag to public pages. The tag is only emitted when a valid tracking code is saved.'),
    '#default_value' => (bool) $settings->get('enabled'),
  );

  $form['site_code'] = array(
    '#type' => 'textfield',
    '#title' => t('Site tracking code'),
    '#default_value' => (string) $settings->get('site_code'),
    // Bounded size that holds the complete Hitsteps dashboard snippet
    // (comments + async script + noscript fallback): the 32-hex code inside
    // the snippet begins past offset 100, so a smaller limit would truncate
    // the paste before the code and reject a valid snippet. The stored value
    // is always the normalized 32-hex code.
    '#maxlength' => 2000,
    '#size' => 45,
    '#description' => t('Paste your Hitsteps tracking snippet or the 32-character tracking code from the Hitsteps account.'),
  );

  $form['exclude_paths'] = array(
    '#type' => 'textarea',
    '#title' => t('Excluded paths'),
    '#default_value' => implode("\n", (array) $settings->get('exclude_paths')),
    '#description' => t('One path per line, without the leading slash, for example: checkout/confirmation. A trailing * excludes the matching prefix.'),
  );

  $form['signup'] = array(
    '#type' => 'markup',
    '#markup' => '<p>' . t('New to Hitsteps? <a href="@url" target="_blank" rel="noopener">Create your Hitsteps account</a> and copy the tracking code to get started.', array(
      '@url' => 'https://www.hitsteps.com/register.php?utm_source=backdrop&utm_medium=module&utm_campaign=backdrop_module',
    )) . '</p>',
  );

  $form['actions']['#type'] = 'actions';
  $form['actions']['submit'] = array(
    '#type' => 'submit',
    '#value' => t('Save configuration'),
  );

  return $form;
}

/**
 * Validate handler for the Hitsteps Analytics settings form.
 */
function hitsteps_analytics_settings_form_validate($form, &$form_state) {
  hitsteps_analytics_ensure_loaded();
  $enabled = !empty($form_state['values']['enabled']);
  $raw = trim((string) $form_state['values']['site_code']);

  if ($raw === '') {
    if ($enabled) {
      form_set_error('enabled', t('Enable tracking requires a valid Hitsteps tracking code.'));
      form_set_error('site_code', t('Enter the 32-character Hitsteps tracking code to enable tracking.'));
    }
    $form_state['values']['site_code'] = '';
    return;
  }

  $code = hitsteps_analytics_normalize_code($raw);
  if ($code === NULL) {
    form_set_error('site_code', t('The tracking code must be a 32-character hexadecimal code, optionally pasted as the full tracking snippet.'));
    return;
  }
  $form_state['values']['site_code'] = $code;
}

/**
 * Submit handler for the Hitsteps Analytics settings form.
 */
function hitsteps_analytics_settings_form_submit($form, &$form_state) {
  $paths = array();
  foreach (preg_split('/\r\n|\r|\n/', (string) $form_state['values']['exclude_paths']) as $line) {
    $line = ltrim(trim($line), '/');
    if ($line !== '') {
      $paths[] = $line;
    }
  }

  config_set_multiple('hitsteps_analytics.settings', array(
    'enabled' => (bool) $form_state['values']['enabled'],
    'site_code' => (string) $form_state['values']['site_code'],
    'exclude_paths' => $paths,
  ));

  // Drop any cached page so the new state is applied immediately.
  cache_clear_all();
  backdrop_set_message(t('The Hitsteps Analytics configuration has been saved.'));
}
