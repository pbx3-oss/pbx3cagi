#include <string.h>
#include <stdio.h>
#include <ctype.h>

#include "agi_helpers.h"
#include "bsd_compat.h"

void get_ext_digits(char *out, size_t outsz, const char *number)
{
    char tmp[AGI_HELPERS_MAX_EXT_LEN];
    size_t i;
    size_t n;

    if (out == NULL || outsz == 0) {
        return;
    }
    out[0] = '\0';
    if (number == NULL) {
        return;
    }

    strlcpy(tmp, number, sizeof(tmp));
    n = strlen(tmp);
    if (n <= 4) {
        return;
    }
    for (i = 0; i < n - 4 && i + 1 < outsz; i++) {
        out[i] = tmp[i + 4];
    }
    if (i >= outsz) {
        i = outsz - 1;
    }
    out[i] = '\0';
}

static void strip_preselect_inplace(const char *preSel, char *number)
{
    size_t plen;
    size_t i;
    size_t n;

    if (preSel == NULL || preSel[0] == '\0' || number == NULL) {
        return;
    }
    plen = strlen(preSel);
    if (strncmp(number, preSel, plen) != 0) {
        return;
    }
    n = strlen(number);
    for (i = 0; i + plen <= n; i++) {
        number[i] = number[i + plen];
    }
}

void mangle_number(char *out, size_t outsz, const char *operand_in,
                   const char *preSel, char *transformList)
{
    char transformArr[AGI_HELPERS_MAX_NUM_TRANSFORM][AGI_HELPERS_MAX_TRANSFORM_LEN];
    char operand[AGI_HELPERS_MAX_NUM_LEN];
    char *transform;
    char *left;
    char *right;
    int i = 0;
    int j;
    int k;
    int len;

    if (out == NULL || outsz == 0) {
        return;
    }
    out[0] = '\0';
    if (operand_in == NULL) {
        return;
    }

    strlcpy(operand, operand_in, sizeof(operand));
    if (preSel != NULL && preSel[0] != '\0') {
        strip_preselect_inplace(preSel, operand);
    }

    if (transformList == NULL || transformList[0] == '\0') {
        strlcpy(out, operand, outsz);
        return;
    }

    transform = strtok(transformList, " ");
    while (transform && i < AGI_HELPERS_MAX_NUM_TRANSFORM) {
        strlcpy(transformArr[i], transform, sizeof(transformArr[i]));
        transform = strtok(NULL, " ");
        i++;
    }

    for (j = 0; j < i; j++) {
        if (transformArr[j][0] == ':') {
            left = "";
            right = strtok(transformArr[j], ":");
        } else {
            left = strtok(transformArr[j], ":");
            right = strtok(NULL, "\0");
        }
        if (left == NULL) {
            left = "";
        }
        if (!strncmp(operand, left, strlen(left))) {
            len = (int)strlen(left);
            for (k = 0; k < (int)strlen(operand); k++) {
                operand[k] = operand[k + len];
            }
            if (right) {
                char mangled[AGI_HELPERS_MAX_NUM_LEN];
                strlcpy(mangled, right, sizeof(mangled));
                strlcat(mangled, operand, sizeof(mangled));
                strlcpy(operand, mangled, sizeof(operand));
            }
        }
    }

    strlcpy(out, operand, outsz);
}

int is_insecure_feature_pass(const char *password_plain)
{
    if (password_plain == NULL || password_plain[0] == '\0') {
        return 1;
    }
    if (!strcmp(password_plain, "4444") || !strcmp(password_plain, "3333")) {
        return 1;
    }
    return 0;
}

int cos_token_match(const char *e164, const char *token, const char *home_cc)
{
    size_t n;

    if (e164 == NULL || token == NULL || token[0] == '\0') {
        return 0;
    }
    if (!strcmp(token, "INTL")) {
        if (e164[0] != '+' || home_cc == NULL || home_cc[0] == '\0') {
            return 0;
        }
        n = strlen(home_cc);
        return strncmp(e164 + 1, home_cc, n) != 0;
    }
    n = strlen(token);
    return strncmp(e164, token, n) == 0;
}

int cos_dialplan_denies(const char *e164, const char *dialplan, const char *home_cc)
{
    char local[1024];
    const char *p;
    char tok[64];
    size_t n;

    if (e164 == NULL || dialplan == NULL || dialplan[0] == '\0') {
        return 0;
    }
    strlcpy(local, dialplan, sizeof(local));
    p = local;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        n = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && n + 1 < sizeof(tok)) {
            tok[n++] = *p++;
        }
        tok[n] = '\0';
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            p++;
        }
        if (cos_token_match(e164, tok, home_cc)) {
            return 1;
        }
    }
    return 0;
}

static int cos_digits(const char *s)
{
    if (s == NULL || *s == '\0') return 0;
    for (; *s; s++) {
        if (*s < '0' || *s > '9') return 0;
    }
    return 1;
}

int cos_is_e164(const char *number)
{
    size_t n;
    if (number == NULL || number[0] != '+' || !cos_digits(number + 1)) return 0;
    n = strlen(number + 1);
    return n >= 2 && n <= 15 && number[1] != '0';
}

static int cos_build(char *out, size_t outsz, const char *cc, const char *rest)
{
    char tmp[128];
    int n;
    if (!cos_digits(rest)) return 0;
    n = snprintf(tmp, sizeof(tmp), "+%s%s", cc, rest);
    if (n < 0 || (size_t)n >= sizeof(tmp) || (size_t)n >= outsz || !cos_is_e164(tmp)) return 0;
    strlcpy(out, tmp, outsz);
    return 1;
}

static int cos_in(const char *cc, const char *list)
{
    char needle[16];
    snprintf(needle, sizeof(needle), " %s ", cc);
    return strstr(list, needle) != NULL;
}

/* Derive +E.164 for a CoS check only. The number sent to the carrier is unchanged. */
int cos_derive_e164(char *out, size_t outsz, const char *number, const char *home_cc)
{
    const char *cc = home_cc;
    const char *idd = "00";
    const char *national = "0";
    const char *rest;
    size_t len, min = 4, max = 14, cclen;
    int closed = 0;

    if (out == NULL || outsz == 0) return 0;
    out[0] = '\0';
    if (number == NULL || number[0] == '\0') return 0;
    if (number[0] == '+') {
        if (!cos_is_e164(number) || strlen(number) >= outsz) return 0;
        strlcpy(out, number, outsz);
        return 1;
    }
    if (!cos_digits(number) || cc == NULL) return 0;
    if (cc[0] == '+') cc++;
    if (!cos_digits(cc) || strlen(cc) > 3 || cc[0] == '0') return 0;
    len = strlen(number);
    cclen = strlen(cc);

    if (!strcmp(cc, "1")) {
        if (!strncmp(number, "011", 3)) return cos_build(out, outsz, "", number + 3);
        if (len == 10 && number[0] >= '2') return cos_build(out, outsz, cc, number);
        if (len == 11 && number[0] == '1' && number[1] >= '2') return cos_build(out, outsz, "", number);
        return 0;
    }
    if (!strcmp(cc, "7")) {
        if (!strncmp(number, "810", 3)) return cos_build(out, outsz, "", number + 3);
        if (len == 11 && number[0] == '8') return cos_build(out, outsz, cc, number + 1);
        if (len == 11 && number[0] == '7') return cos_build(out, outsz, "", number);
        if (len == 10 && number[0] != '0') return cos_build(out, outsz, cc, number);
        return 0;
    }

    if (!strcmp(cc, "44")) { min = 8; max = 10; }
    else if (!strcmp(cc, "353")) { min = 6; max = 9; }
    else if (!strcmp(cc, "33") || !strcmp(cc, "31")) { min = 9; max = 9; }
    else if (!strcmp(cc, "49")) { min = 4; max = 13; }
    else if (!strcmp(cc, "34")) { closed = 1; min = 9; max = 9; }
    else if (!strcmp(cc, "39")) { closed = 1; min = 5; max = 11; }
    else if (!strcmp(cc, "45") || !strcmp(cc, "47")) { closed = 1; min = 8; max = 8; }
    else if (cos_in(cc, " 351 48 420 30 65 852 ")) { closed = 1; min = 8; max = 9; }

    if (!strncmp(number, idd, strlen(idd))) {
        return cos_build(out, outsz, "", number + strlen(idd));
    }

    if (closed) {
        if (len >= min && len <= max) return cos_build(out, outsz, cc, number);
    } else if (!strncmp(number, national, strlen(national))) {
        rest = number + strlen(national);
        len = strlen(rest);
        if (len >= min && len <= max && rest[0] != '0') return cos_build(out, outsz, cc, rest);
        return 0;
    }

    /* Carrier format containing the home country code without '+'. */
    if (!strncmp(number, cc, cclen) && len > cclen &&
        cos_in(cc, " 44 353 33 31 49 34 39 45 47 351 48 420 30 65 852 ")) {
        rest = number + cclen;
        len = strlen(rest);
        if (len >= min && len <= max && (closed || rest[0] != '0')) {
            return cos_build(out, outsz, "", number);
        }
    }
    return 0;
}

/* Custom country prefixes are stored as "<international>:<national>". */
int cos_derive_e164_custom(char *out, size_t outsz, const char *number, const char *home_cc,
                           const char *prefixes)
{
    char idd[8];
    const char *sep, *national, *rest;
    size_t n, len;

    if (out == NULL || outsz == 0) return 0;
    out[0] = '\0';
    if (number == NULL || number[0] == '\0') return 0;
    if (number[0] == '+') return cos_derive_e164(out, outsz, number, home_cc);
    if (!cos_digits(number) || !cos_digits(home_cc) || strlen(home_cc) > 3 || home_cc[0] == '0') return 0;
    if (prefixes == NULL || (sep = strchr(prefixes, ':')) == NULL) return 0;
    n = (size_t)(sep - prefixes);
    if (n == 0 || n >= sizeof(idd)) return 0;
    memcpy(idd, prefixes, n);
    idd[n] = '\0';
    national = sep + 1;
    if (!cos_digits(idd) || (national[0] != '\0' && (!cos_digits(national) || strlen(national) > 4))) return 0;

    if (!strncmp(number, idd, strlen(idd))) {
        return cos_build(out, outsz, "", number + strlen(idd));
    }
    len = strlen(number);
    if (!strcmp(home_cc, "1") && !strcmp(national, "1")) {
        if (len == 10 && number[0] >= '2') return cos_build(out, outsz, home_cc, number);
        if (len == 11 && number[0] == '1' && number[1] >= '2') return cos_build(out, outsz, "", number);
        return 0;
    }
    if (national[0] == '\0') {
        if (len >= 4 && len <= 15 - strlen(home_cc)) return cos_build(out, outsz, home_cc, number);
        return 0;
    }
    if (!strncmp(number, national, strlen(national))) {
        rest = number + strlen(national);
        len = strlen(rest);
        if (len >= 4 && len <= 15 - strlen(home_cc)) return cos_build(out, outsz, home_cc, rest);
        return 0;
    }
    /* Carrier format containing the home country code without '+'. */
    n = strlen(home_cc);
    if (!strncmp(number, home_cc, n) && len > n) {
        rest = number + n;
        len = strlen(rest);
        if (len >= 4 && len <= 15 - n) return cos_build(out, outsz, "", number);
    }
    return 0;
}

int cos_is_service_code(const char *number)
{
    size_t i, n;
    int digits = 0;
    if (number == NULL) return 0;
    n = strlen(number);
    if (n < 2 || n > 6) return 0;
    for (i = 0; i < n; i++) {
        if (number[i] >= '0' && number[i] <= '9') digits++;
        else if (number[i] != '*' && number[i] != '#') return 0;
    }
    return digits > 0;
}

/* Return 1 for an explicit mapping, 2 for a non-emergency service code, 0 otherwise. */
int cos_lookup_mapping(const char *list, const char *number, char *out, size_t outsz)
{
    const char *p = list;
    if (out == NULL || outsz == 0) return 0;
    out[0] = '\0';
    if (list == NULL || number == NULL || number[0] == '\0') return 0;

    while (*p) {
        char tok[96];
        size_t n = 0;
        char *eq;
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;
        while (p[n] && !isspace((unsigned char)p[n])) n++;
        if (n < sizeof(tok)) {
            memcpy(tok, p, n);
            tok[n] = '\0';
            eq = strchr(tok, '=');
            if (eq != NULL) {
                *eq = '\0';
                if (!strcmp(tok, number) && cos_is_e164(eq + 1) && strlen(eq + 1) < outsz) {
                    strlcpy(out, eq + 1, outsz);
                    return 1;
                }
            } else if (!strcmp(tok, number) && cos_is_service_code(tok) && n < outsz) {
                strlcpy(out, tok, outsz);
                return 2;
            }
        }
        p += n;
    }
    return 0;
}
