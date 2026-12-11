#ifndef SIMPL_RULES_H
#define SIMPL_RULES_H

enum SimplRule
{
    rule_none,      /* правило не применилось */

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


#endif