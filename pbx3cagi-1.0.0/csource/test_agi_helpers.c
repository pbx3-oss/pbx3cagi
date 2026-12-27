#include <stdio.h>
#include <string.h>

#include "agi_helpers.h"

static int failures;

static void expect_streq(const char *name, const char *got, const char *want)
{
    if (strcmp(got ? got : "", want ? want : "") != 0) {
        fprintf(stderr, "FAIL %s: got \"%s\" want \"%s\"\n", name, got ? got : "(null)",
                want ? want : "(null)");
        failures++;
    } else {
        printf("PASS %s\n", name);
    }
}

static void expect_true(const char *name, int cond)
{
    if (!cond) {
        fprintf(stderr, "FAIL %s\n", name);
        failures++;
    } else {
        printf("PASS %s\n", name);
    }
}

int main(void)
{
    char out[64];
    char transform[128];

    get_ext_digits(out, sizeof(out), "*68*1101");
    expect_streq("get_ext *68*1101", out, "1101");

    get_ext_digits(out, sizeof(out), "*67*1500");
    expect_streq("get_ext *67*1500", out, "1500");

    get_ext_digits(out, sizeof(out), "*60");
    expect_streq("get_ext short", out, "");

    strcpy(transform, "0:+44 00:+");
    mangle_number(out, sizeof(out), "01924910444", NULL, transform);
    expect_streq("mangle UK 0:+44", out, "+441924910444");

    strcpy(transform, "00:+ 0:+44");
    mangle_number(out, sizeof(out), "00441234567890", NULL, transform);
    expect_streq("mangle UK 00:+ first", out, "+441234567890");

    /* Solo inbound: Brindley NSN → +E.164 (InNormalize / inbound_transform). */
    strcpy(transform, "0:+44");
    mangle_number(out, sizeof(out), "02079460900", NULL, transform);
    expect_streq("inbound Brindley 0:+44", out, "+442079460900");

    /* Already +E.164: no left match → unchanged (idempotent on + keys). */
    strcpy(transform, "0:+44");
    mangle_number(out, sizeof(out), "+442079460900", NULL, transform);
    expect_streq("inbound already +E.164", out, "+442079460900");

    strcpy(transform, "9:");
    mangle_number(out, sizeof(out), "91234", "9", transform);
    expect_streq("mangle preselect+strip", out, "1234");

    expect_true("insecure NULL", is_insecure_feature_pass(NULL));
    expect_true("insecure empty", is_insecure_feature_pass(""));
    expect_true("insecure 4444", is_insecure_feature_pass("4444"));
    expect_true("insecure 3333", is_insecure_feature_pass("3333"));
    expect_true("secure custom", !is_insecure_feature_pass("9911"));
    expect_true("secure long", !is_insecure_feature_pass("123456"));

    expect_true("cos prefix +4470", cos_token_match("+44701234567", "+4470", "44"));
    expect_true("cos prefix miss mobile", !cos_token_match("+44771234567", "+4470", "44"));
    expect_true("cos +1264 offshore", cos_token_match("+12645551212", "+1264", "44"));
    expect_true("INTL UK home +33", cos_token_match("+33123456789", "INTL", "44"));
    expect_true("INTL UK home +44 not intl", !cos_token_match("+441924910444", "INTL", "44"));
    expect_true("INTL US home +1264 not intl", !cos_token_match("+12645551212", "INTL", "1"));
    expect_true("INTL US home +44", cos_token_match("+44701234567", "INTL", "1"));
    expect_true("INTL needs plus", !cos_token_match("0044", "INTL", "44"));
    expect_true("pack denies offshore",
                cos_dialplan_denies("+12645551212", "+1264 +252 +4470", "44"));
    expect_true("pack allows UK geo",
                !cos_dialplan_denies("+441924910444", "+1264 +252 +4470 INTL", "44"));
    expect_true("pack INTL denies FR",
                cos_dialplan_denies("+33123456789", "+4470 INTL", "44"));

    return failures ? 1 : 0;
}
