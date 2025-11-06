#include "cmd_help.h"
#include "../cpe/cpe.h"
#include "../console/console.h"
#include "../cmd_hrtbt/cmd_hrtbt.h"


static void cmd_help(void * x);


static struct cpe_syntax_tkn syntax_cmd_hlp_tkns = {
    .cat = CPE_TOKEN_CAT_KEYWORD,
    .kyw = CPE_KEYWORD_HELP
};

struct cpe_cmd_syntax syntax_cmd_help = {
    .count = 1,
    .syntax_tkns = &syntax_cmd_hlp_tkns,
    .action = cmd_help
};


uint8_t cmd_help_syntax(void)
{
    uint8_t rv = (uint8_t)1;
    struct cpe_info * info = cpe_get_info();

    if (syntax_cmd_help.count != info->token_cnt)
    {
        rv = 0;
    }

    if (rv)
    {
        int idx;
        for (idx = (int)0; idx < syntax_cmd_help.count; idx++)
        {
            struct cpe_syntax_tkn tmp = {
                .cat = info->token[idx].cat,
                .kyw = info->token[idx].kyw
            };

            if (!(cpe_cmp_syntax_tkns(syntax_cmd_help.syntax_tkns[idx], tmp)))
            {
                rv = 0;
                break;
            }
        }
    }

    if (rv)
    {
        uint8_t lvl = (uint8_t)0;
        syntax_cmd_help.action((void *)&lvl);
    }

    return rv;
}

static void cmd_help(void * x)
{
    uint8_t lvl = *(uint8_t *)x;

    display_text_nl("Root help\r\n");
    display_text_nl("  ? or help - Display this message");
    cmd_hrtbt_root_help();
}
