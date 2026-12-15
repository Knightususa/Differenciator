#ifndef PHRASES_H
#define PHRASES_H

#define SET(arr)  {(arr), sizeof(arr)/sizeof((arr)[0])}
#define PICK(arr) ((arr)[rand() % (sizeof(arr)/sizeof((arr)[0]))])

#include "./math_tree.h"
#include <stddef.h>
#include <stdlib.h>

enum SimplRule
{
    rule_none = 0,      /* правило не применилось */

    /* сложение */
    rule_add_const,     /* const + const */
    rule_add_zero,      /* x + 0 или 0 + x */

    /* вычитание */
    rule_sub_const,     /* const - const */
    rule_sub_zero,      /* x - 0 */
    rule_zero_sub,      /* 0 - x */

    /* умножение */
    rule_mul_const,     /* const * const */
    rule_mul_zero,      /* x * 0 или 0 * x */
    rule_mul_one,       /* x * 1 или 1 * x */

    /* деление */
    rule_div_const,     /* const / const, знаменатель ≠ 0 */
    rule_div_one,       /* x / 1 */
    rule_zero_div,      /* 0 / x, x ≠ 0 */

    /* степень */
    rule_pow_const,     /* const ^ const */
    rule_pow_one,       /* x ^ 1 */
    rule_pow_zero,      /* x ^ 0, x ≠ 0 */

    /* логарифмы */
    rule_log_const,     /* log(const, const) */
    rule_ln_const,      /* ln(const) */
    rule_ln_one,        /* ln(1) */

    /* тригонометрия */
    rule_sin_const,     /* sin(const) */
    rule_cos_const,     /* cos(const) */

    rule_count          /* не правило, а счётчик — держать последним */
};

typedef struct 
{
    const char *const *phrases;
    size_t             count;
} PhraseSet;

const char *GenerateDiffPhrase(Value_types type, Operations oper);
const char *GenerateSimplPhrase(SimplRule simpl_rule);
char *MkFileNameByKeys(const char *out_raw, int file_count, const char *ext);

#endif