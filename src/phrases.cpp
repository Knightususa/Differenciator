#include "../include/phrases.h"

/* ------ сложение ------ */
static const char *const DIFF_ADD_PHRASES[] = {
    "производная суммы — сумма производных",
    "по правилу суммы: (f + g)' = f' + g'",
    "дифференцируем почленно",
};

/* ------ вычитание ------ */
static const char *const DIFF_SUB_PHRASES[] = {
    "производная разности — разность производных",
    "(f - g)' = f' - g'",
    "дифференцируем почленно со знаком минус",
};

/* ------ умножение ------ */
static const char *const DIFF_MUL_PHRASES[] = {
    "правило произведения: (fg)' = f'g + fg'",
    "применяем правило Лейбница",
    "производная произведения — по формуле (uv)' = u'v + uv'",
};

/* ------ деление ------ */
static const char *const DIFF_DIV_PHRASES[] = {
    "правило частного: (f/g)' = (f'g - fg')/g²",
    "дифференцируем дробь по правилу частного",
    "применяем формулу производной отношения",
};

/* ------ степень (общий случай) ------ */
static const char *const DIFF_POW_PHRASES[] = {
    "производная степени: (xⁿ)' = n·xⁿ⁻¹",
    "степенная функция — по формуле (uⁿ)' = n·uⁿ⁻¹·u'",
    "применяем правило дифференцирования степени",
};

/* ------ логарифм (по основанию) ------ */
static const char *const DIFF_LOG_PHRASES[] = {
    "производная логарифма: (logₐ u)' = u'/(u·ln a)",
    "логарифм дифференцируем по формуле с ln a в знаменателе",
    "применяем правило для логарифма по основанию a",
};

/* ------ натуральный логарифм ------ */
static const char *const DIFF_LN_PHRASES[] = {
    "производная ln: (ln u)' = u'/u",
    "натуральный логарифм — по формуле u'/u",
    "применяем правило для ln",
};

/* ------ синус ------ */
static const char *const DIFF_SIN_PHRASES[] = {
    "производная синуса — косинус: (sin u)' = cos u · u'",
    "синус дифференцируем в косинус",
    "применяем правило для sin",
};

/* ------ косинус ------ */
static const char *const DIFF_COS_PHRASES[] = {
    "производная косинуса — минус синус: (cos u)' = -sin u · u'",
    "косинус дифференцируем в минус синус",
    "применяем правило для cos",
};

//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------

/* ------ сумма констант ------ */
static const char *const SIMPL_ADD_CONST[] = {
    "сумма констант — снова константа, складываем",
    "обе части — числа, просто складываем их",
    "константа + константа = константа",
};

/* ------ сумма с нулём: x + 0 или 0 + x ------ */
static const char *const SIMPL_ADD_ZERO[] = {
    "прибавление нуля ничего не меняет",
    "x + 0 = x, ноль можно убрать",
    "ноль не влияет на сумму, отбрасываем его",
};

/* ------ произведение констант ------ */
static const char *const SIMPL_MUL_CONST[] = {
    "произведение констант — снова константа, перемножаем",
    "оба множителя — числа, просто перемножаем",
    "константа · константа = константа",
};

/* ------ умножение на 0: x * 0 или 0 * x ------ */
static const char *const SIMPL_MUL_ZERO[] = {
    "умножение на ноль даёт ноль",
    "что угодно, умноженное на 0, — это 0",
    "ноль в произведении обнуляет всё выражение",
};

/* ------ умножение на 1: x * 1 или 1 * x ------ */
static const char *const SIMPL_MUL_ONE[] = {
    "умножение на единицу ничего не меняет",
    "x · 1 = x, единицу можно убрать",
    "единица не влияет на произведение",
};

/* ------ разность констант ------ */
static const char *const SIMPL_SUB_CONST[] = {
    "разность констант — снова константа, вычитаем",
    "оба операнда — числа, просто вычитаем",
    "константа − константа = константа",
};

/* ------ вычитание нуля: x - 0 ------ */
static const char *const SIMPL_SUB_ZERO[] = {
    "вычитание нуля ничего не меняет",
    "x − 0 = x, ноль можно убрать",
    "ноль не влияет на разность",
};

/* ------ ноль минус x: 0 - x ------ */
static const char *const SIMPL_ZERO_SUB[] = {
    "ноль минус x — это просто −x",
    "0 − x = −x, меняем знак",
    "получаем противоположное выражение",
};

/* ------ деление констант ------ */
static const char *const SIMPL_DIV_CONST[] = {
    "частное констант — снова константа, делим",
    "оба операнда — числа, просто делим",
    "константа / константа = константа",
};

/* ------ деление на 1: x / 1 ------ */
static const char *const SIMPL_DIV_ONE[] = {
    "деление на единицу ничего не меняет",
    "x / 1 = x, единицу можно убрать",
    "единица в знаменателе не влияет на результат",
};

/* ------ ноль в числителе: 0 / x ------ */
static const char *const SIMPL_ZERO_DIV[] = {
    "ноль, делённый на что угодно (кроме нуля), — это 0",
    "числитель равен нулю, значит и результат 0",
    "0 / x = 0 при x ≠ 0",
};

/* ------ деление на себя: x / x ------ */
static const char *const SIMPL_DIV_SELF[] = {
    "выражение, делённое само на себя, даёт единицу",
    "x / x = 1 при x ≠ 0",
    "числитель и знаменатель совпадают — получаем 1",
};

/* ------ степень: константа в степени константы ------ */
static const char *const SIMPL_POW_CONST[] = {
    "константа в степени константы — снова константа, возводим",
    "оба операнда — числа, вычисляем степень",
    "const ^ const = const",
};

/* ------ степень с показателем 1: x^1 ------ */
static const char *const SIMPL_POW_ONE[] = {
    "любое выражение в первой степени — это оно само",
    "x¹ = x, показатель 1 можно убрать",
    "первая степень ничего не меняет",
};

/* ------ степень с показателем 0: x^0 ------ */
static const char *const SIMPL_POW_ZERO[] = {
    "любое ненулевое выражение в нулевой степени — это 1",
    "x⁰ = 1 при x ≠ 0",
    "нулевая степень даёт единицу",
};

/* ------ логарифм константы ------ */
static const char *const SIMPL_LOG_CONST[] = {
    "логарифм константы — снова константа, вычисляем",
    "аргумент — число, считаем логарифм",
    "log(const) = const",
};

/* ------ ln константы ------ */
static const char *const SIMPL_LN_CONST[] = {
    "натуральный логарифм константы — снова константа",
    "аргумент ln — число, вычисляем",
    "ln(const) = const",
};

/* ------ ln(1) ------ */
static const char *const SIMPL_LN_ONE[] = {
    "натуральный логарифм единицы равен нулю",
    "ln(1) = 0",
    "логарифм единицы — это 0",
};

/* ------ sin константы ------ */
static const char *const SIMPL_SIN_CONST[] = {
    "синус константы — снова константа, вычисляем",
    "аргумент — число, считаем синус",
    "sin(const) = const",
};

/* ------ sin(0) ------ */
static const char *const SIMPL_SIN_ZERO[] = {
    "очевидно, что это 0",
    "sin(0) — тривиально: 0",
    "синус нуля равен нулю",
};

/* ------ cos константы ------ */
static const char *const SIMPL_COS_CONST[] = {
    "косинус константы — снова константа, вычисляем",
    "аргумент — число, считаем косинус",
    "cos(const) = const",
};

/* ------ cos(0) ------ */
static const char *const SIMPL_COS_ZERO[] = {
    "косинус нуля равен единице",
    "cos(0) = 1, классика",
    "очевидно, что это 1",
};


static const PhraseSet RULE_PHRASES[rule_count] = {
    [rule_none]       = SET((const char *const[]){ "упрощаем выражение" }),

    [rule_add_const]  = SET(SIMPL_ADD_CONST),
    [rule_add_zero]   = SET(SIMPL_ADD_ZERO),

    [rule_sub_const]  = SET(SIMPL_SUB_CONST),
    [rule_sub_zero]   = SET(SIMPL_SUB_ZERO),
    [rule_zero_sub]   = SET(SIMPL_ZERO_SUB),

    [rule_mul_const]  = SET(SIMPL_MUL_CONST),
    [rule_mul_zero]   = SET(SIMPL_MUL_ZERO),
    [rule_mul_one]    = SET(SIMPL_MUL_ONE),

    [rule_div_const]  = SET(SIMPL_DIV_CONST),
    [rule_div_one]    = SET(SIMPL_DIV_ONE),
    [rule_zero_div]   = SET(SIMPL_ZERO_DIV),

    [rule_pow_const]  = SET(SIMPL_POW_CONST),
    [rule_pow_one]    = SET(SIMPL_POW_ONE),
    [rule_pow_zero]   = SET(SIMPL_POW_ZERO),

    [rule_log_const]  = SET(SIMPL_LOG_CONST),
    [rule_ln_const]   = SET(SIMPL_LN_CONST),
    [rule_ln_one]     = SET(SIMPL_LN_ONE),

    [rule_sin_const]  = SET(SIMPL_SIN_CONST),
    [rule_cos_const]  = SET(SIMPL_COS_CONST),
};
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------
//------------------------------------------------------

const char *GenerateDiffPhrase(Operations op)
{
    switch (op) 
    {
        case op_add: return PICK(DIFF_ADD_PHRASES);
        case op_sub: return PICK(DIFF_SUB_PHRASES);
        case op_mul: return PICK(DIFF_MUL_PHRASES);
        case op_div: return PICK(DIFF_DIV_PHRASES);
        case op_pow: return PICK(DIFF_POW_PHRASES);
        case op_log: return PICK(DIFF_LOG_PHRASES);
        case op_ln:  return PICK(DIFF_LN_PHRASES);
        case op_sin: return PICK(DIFF_SIN_PHRASES);
        case op_cos: return PICK(DIFF_COS_PHRASES);
    }
    return "упрощаем выражение";
}

const char *GenerateSimplPhrase(SimplRule simpl_rule)
{
    if ((unsigned)simpl_rule >= (unsigned)rule_count)
        return "упрощаем выражение";

    const PhraseSet *s = &RULE_PHRASES[simpl_rule];
    if (!s->phrases || s->count == 0)
        return "упрощаем выражение";

    return s->phrases[rand() % s->count];
}