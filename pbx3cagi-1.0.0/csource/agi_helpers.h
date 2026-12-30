/*
 * Pure helpers for pbx3cagi (unit-testable; no AGI I/O).
 * Buffer sizes match pbx3cagi.h.
 */
#ifndef AGI_HELPERS_H
#define AGI_HELPERS_H

#include <stddef.h>

#ifndef AGI_HELPERS_MAX_EXT_LEN
#define AGI_HELPERS_MAX_EXT_LEN 64
#endif
#ifndef AGI_HELPERS_MAX_NUM_LEN
#define AGI_HELPERS_MAX_NUM_LEN 32
#endif
#ifndef AGI_HELPERS_MAX_TRANSFORM_LEN
#define AGI_HELPERS_MAX_TRANSFORM_LEN 65
#endif
#ifndef AGI_HELPERS_MAX_NUM_TRANSFORM
#define AGI_HELPERS_MAX_NUM_TRANSFORM 128
#endif

/** Strip leading 4 chars of a feature code (*NN*) into out. */
void get_ext_digits(char *out, size_t outsz, const char *number);

/**
 * Apply trunk transform list (space-separated left:right) to operand_in.
 * transformList is mutated (strtok). Result written to out.
 * preSel may be NULL or empty.
 */
void mangle_number(char *out, size_t outsz, const char *operand_in,
                   const char *preSel, char *transformList);

/**
 * True for NULL, empty, or stock defaults 4444 / 3333 (sys/spy).
 * Callers must fail closed — do not Authenticate with these.
 */
int is_insecure_feature_pass(const char *password_plain);

/**
 * CoS prefix match on +E.164.
 * token "INTL" denies when e164 is +CC… and CC != home_cc.
 * Other tokens are prefixes (typically + and digits).
 * Returns 1 on match.
 */
int cos_token_match(const char *e164, const char *token, const char *home_cc);

/** Walk space-separated tokens; 1 if any denies e164. */
int cos_dialplan_denies(const char *e164, const char *dialplan, const char *home_cc);

int cos_is_e164(const char *number);
int cos_derive_e164(char *out, size_t outsz, const char *number, const char *home_cc);
int cos_derive_e164_custom(char *out, size_t outsz, const char *number, const char *home_cc,
                           const char *prefixes);
int cos_is_service_code(const char *number);
/* list: whitespace-separated exact mappings (5551234=+4419245551234) and service codes (101).
 * Returns 1 = mapping, 2 = service code, 0 = none. */
int cos_lookup_mapping(const char *list, const char *number, char *out, size_t outsz);

#endif /* AGI_HELPERS_H */
