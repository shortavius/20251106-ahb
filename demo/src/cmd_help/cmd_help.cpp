#include "cmd_help.h"
#include "../cpe/cpe.h"
#include "../console/console.h"


static void cmd_help(void);


uint8_t cmd_help_syntax(void)
{
    uint8_t rv = (uint8_t)0;
    struct cpe_info * info = cpe_get_info();

    if (((uint8_t)1 == info->token_cnt) &&
        ((cpe_token_cat_t)CPE_TOKEN_CAT_KEYWORD == info->token[0].cat) &&
        ((cpe_token_keyword_t)CPE_KEYWORD_HELP == info->token[0].kyw))
        {
            cmd_help();
            rv = (uint8_t)1;
        }

    return rv;
}

static void cmd_help(void)
{
    display_text_nl("Root help\r\n");
    display_text_nl("  ? or help - Display this message");
}
