#include "cmd_hrtbt.h"
#include "../cpe/cpe.h"
#include "../console/console.h"
#include "../hrtbt/hrtbt.h"

#include <stdio.h>
#include <stdlib.h>


#define HRTBT_NUM_COMMANDS                 6

static void cmd_hrtbt_help(void * x);
static void cmd_hrtbt_get_set_help(void * x);
static void cmd_hrtbt_get_delay(void * x);
static void cmd_hrtbt_set_delay_help(void * x);
static void cmd_hrtbt_set_delay(void * x);


static struct cpe_syntax_tkn syntax_hrtbt_help_tkns[2] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HELP
    }
};

static struct cpe_syntax_tkn syntax_hrtbt_get_help_tkns[3] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_GET
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HELP
    }
};

static struct cpe_syntax_tkn syntax_hrtbt_set_help_tkns[3] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_SET
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HELP
    }
};

static struct cpe_syntax_tkn syntax_hrtbt_get_delay_tkns[3] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_GET
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_DELAY
    }
};

static struct cpe_syntax_tkn syntax_hrtbt_set_delay_help_tkns[4] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_SET
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_DELAY
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HELP
    }
};

static struct cpe_syntax_tkn syntax_hrtbt_set_delay_int_tkns[4] = {
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_HRTBT
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_SET
    },
    {
        .cat = CPE_TOKEN_CAT_KEYWORD,
        .kyw = CPE_KEYWORD_DELAY
    },
    {
        .cat = CPE_TOKEN_CAT_INTEGER,
        .kyw = CPE_KEYWORD_UNDEFINED
    }
};

struct cpe_cmd_syntax syntax_cmd_hrtbt[HRTBT_NUM_COMMANDS] = {
    {
        .count = 2,
        .syntax_tkns = &syntax_hrtbt_help_tkns[0],
        .action = cmd_hrtbt_help
    },
    {
        .count = 3,
        .syntax_tkns = &syntax_hrtbt_get_help_tkns[0],
        .action = cmd_hrtbt_get_set_help
    },
    {
        .count = 3,
        .syntax_tkns = &syntax_hrtbt_set_help_tkns[0],
        .action = cmd_hrtbt_get_set_help
    },
    {
        .count = 3,
        .syntax_tkns = &syntax_hrtbt_get_delay_tkns[0],
        .action = cmd_hrtbt_get_delay
    },
    {
        .count = 4,
        .syntax_tkns = &syntax_hrtbt_set_delay_help_tkns[0],
        .action = cmd_hrtbt_set_delay_help
    },
    {
        .count = 4,
        .syntax_tkns = &syntax_hrtbt_set_delay_int_tkns[0],
        .action = cmd_hrtbt_set_delay
    }
};


void cmd_hrtbt_root_help(void)
{
    display_text("      hrtbt - Issue commands to the heartbeat ");
    display_text_nl("module");
}

uint8_t cmd_hrtbt_syntax(void)
{
    int idx = (int)0;
    int idy = (int)0;
    uint8_t rv = (uint8_t)0;
    uint8_t match = (uint8_t)1;
    struct cpe_info * info = cpe_get_info();
    void (*action)(void * x) = NULL;

    while ((idx < (int)HRTBT_NUM_COMMANDS) && !rv)
    {
        if (syntax_cmd_hrtbt[idx].count != info->token_cnt)
        {
            idx++;
            continue;
        }

        idy = (int)0;
        match = (uint8_t)1;
        while ((idy < syntax_cmd_hrtbt[idx].count) && match)
        {
            struct cpe_syntax_tkn tmp = {
                .cat = info->token[idy].cat,
                .kyw = info->token[idy].kyw
            };

            if (!(cpe_cmp_syntax_tkns(syntax_cmd_hrtbt[idx].syntax_tkns[idy], tmp)))
            {
                match = 0;
            }

            idy++;
        }

        if (match && (syntax_cmd_hrtbt[idx].count == idy))
        {
            rv = 1;
            action = syntax_cmd_hrtbt[idx].action;
        }

        idx++;
    }

    if (NULL != action)
    {
        action((void *)NULL);
    }

    return rv;
}

static void cmd_hrtbt_get_delay(void * x)
{
    (void)x;
    char * line = console_get_line_buff();
    const int val = hrtbt_get_delay();

    snprintf(line, (size_t)CONSOLE_MAX_LINE_SZ,
        "Heartbeat LED toggle delay: %d milliseconds", val);
    display_text_nl(line);
}

static void cmd_hrtbt_set_delay(void * x)
{
    (void)x;
    //char * line = console_get_line_buff();
    char * end;
    struct cpe_info * info = cpe_get_info();

    //snprintf(line, info->token[3].len, "%s", info->token[3].start);
    const long val = strtol(info->token[3].start, &end, 10);
    if (1 > val)
    {
        display_text_nl("Heartbeat delay must be positive.");
    }
    else
    {
        hrtbt_set_delay((unsigned)val);
        display_text_nl("Heartbeat delay updated.");
    }
}

static void cmd_hrtbt_help(void * x)
{
    (void)x;
    display_text_nl("hrtbt command actions\r\n");
    display_text_nl("get - Retrieve the current value for a setting");
    display_text_nl("set - Institute a given value for a setting");
}

static void cmd_hrtbt_get_set_help(void * x)
{
    (void)x;
    display_text_nl("hrtbt command settings\r\n");
    display_text("delay - This is the time it takes for the heartbeat ");
    display_text_nl("LED to change states in");
    display_text_nl("        milliseconds");

}

static void cmd_hrtbt_set_delay_help(void * x)
{
    (void)x;
    display_text("This is the duration in milliseconds after which ");
    display_text_nl("the LED state toggles.");
    display_text_nl("It needs to be an integer.");
}
