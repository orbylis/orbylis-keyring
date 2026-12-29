/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * WebAuthn with security keys and phones (src/lib.rs). A ceremony runs on a thread of its own and reports through
 * one callback, on that thread:
 *
 *   insert       no security key yet
 *   select       several keys: the person touches the one to use
 *   touch        the key waits to be touched
 *   pin          the key's PIN is wanted (detail: attempts left, or empty); answer with send_pin
 *   pin-not-set  the key needs a PIN first (detail: empty); answer with send_pin, which sets it
 *   qr           detail: what the phone scans
 *   connected    the phone answered
 *   accounts     detail: JSON [{"name", "displayName"}]; answer with choose
 *   credential   detail: the RegistrationResponseJSON or AuthenticationResponseJSON
 *   error        detail: excluded, no-credentials, pin-blocked, pin-invalid, no-bluetooth, security, type,
 *                not-supported, denied, timeout or failed
 *   done         last, after credential, error or a cancellation
 */
#pragma once

typedef void (*orbylis_webauthn_callback) (const char *kind, const char *detail, void *data);
typedef struct orbylis_webauthn_ceremony orbylis_webauthn_ceremony;

/* phone: a phone by QR code, else a security key. create: register, else sign in. */
orbylis_webauthn_ceremony *orbylis_webauthn_new (int phone, int create, const char *origin, const char *json,
                                               orbylis_webauthn_callback callback, void *data);
void orbylis_webauthn_send_pin (orbylis_webauthn_ceremony *ceremony, const char *pin);
void orbylis_webauthn_choose (orbylis_webauthn_ceremony *ceremony, unsigned int index);
void orbylis_webauthn_cancel (orbylis_webauthn_ceremony *ceremony);
/* Only after "done" */
void orbylis_webauthn_free (orbylis_webauthn_ceremony *ceremony);
/* Whether phones can be used: they need Bluetooth */
int orbylis_webauthn_has_bluetooth (void);
