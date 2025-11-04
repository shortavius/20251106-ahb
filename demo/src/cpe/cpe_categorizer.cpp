#include "cpe.h"


void cpe_token_categorizer(void)
{
    int idx;
    struct cpe_info * info = cpe_get_info();

    for (idx = (int)0; idx < info->token_cnt; idx++)
    {
        if (cpe_token_is_integer(&info->token[idx]))
        {
            info->token[idx].cat = (cpe_token_cat_t)CPE_TOKEN_CAT_INTEGER;
        }
        else if (cpe_token_is_decimal(&info->token[idx]))
        {
            info->token[idx].cat = (cpe_token_cat_t)CPE_TOKEN_CAT_DECIMAL;
        }
        else if (cpe_token_is_keyword(&info->token[idx]))
        {
            info->token[idx].cat = (cpe_token_cat_t)CPE_TOKEN_CAT_KEYWORD;
        }
        else
        {
            info->token[idx].cat = (cpe_token_cat_t)CPE_TOKEN_CAT_STRING;
        }
    }

    info->state = (cpe_state_t)CPE_STATE_CHECKING_SYNTAX;
}
