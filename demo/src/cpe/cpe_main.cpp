#include "cpe.h"
#include "../console/console.h"

#include <stdio.h>


// This is the command string that we are building up. Need one extra character
// to ensure a null terminated string.
static char cpe_cmd_str[CPE_MAX_LINE_SZ + 1] = { 0u };

static struct cpe_info cmd_proc_state = {
    .state = CPE_STATE_MAX_STATE,
    .proc_str = NULL,
    .token = { 0 },
    .token_cnt = (uint8_t)0u,
    .flags = 0x0
};


// This function clears the processing buffer
static void cpe_clr_buffer(void);
static void cpe_display_state(void);


void cpe_cfg(void)
{
    // Clear the command processing buffer
    cpe_clr_buffer();

    // Initialize the command processing engine state
    cmd_proc_state.state = CPE_STATE_WAITING_FOR_DATA;
    cmd_proc_state.proc_str = &cpe_cmd_str[0];
    cmd_proc_state.flags = 0x0;
}

void cpe_action(void)
{
    // Display the command processing engine state once.
    cpe_display_state();

    switch (cmd_proc_state.state)
    {
        case CPE_STATE_LOOKING_FOR_TOKENS:
            cpe_token_locate();
            break;
        case CPE_STATE_CATEGORIZING_TOKENS:
            cpe_token_categorizer();
            break;
        case CPE_STATE_CHECKING_SYNTAX:
            cpe_checking_syntax();
            break;
        default:
            break;
    }
}

void cpe_set_processing_buffer(const char * const new_buffer)
{
    if (CPE_STATE_WAITING_FOR_DATA == cmd_proc_state.state)
    {
        cpe_clr_buffer();
        memcpy((void *)cmd_proc_state.proc_str,
               (void *)new_buffer,
               CPE_MAX_LINE_SZ);
        cmd_proc_state.state = (cpe_state_t)CPE_STATE_LOOKING_FOR_TOKENS;
    }
}

void cpe_set_flags(uint32_t flags)
{
    cmd_proc_state.flags |= flags;
}

void cpe_clr_flags(uint32_t flags)
{
    cmd_proc_state.flags &= ~flags;
}

char * cpe_skip_spcs(char * const st)
{
    char * en = st;
    while ((*en == ' ') && (*en != '\0'))
        en++;

    return en;
}

struct cpe_info * cpe_get_info(void)
{
    return &cmd_proc_state;
}

int cpe_token_is_integer(struct cpe_token * tkn)
{
    int rv = (int)0;
    size_t tmp = (size_t)0;
    char buff[CPE_MAX_LINE_SZ + 1] = { 0 };

    (void)memcpy((void *)buff, (void *)tkn->start, tkn->len);
    tmp = strspn(buff, "0123456789");
    if (tkn->len == tmp) { rv = (int)1; }

    return rv;
}

int cpe_token_is_decimal(struct cpe_token * tkn)
{
    int rv = (int)0;
    size_t tmp = (size_t)0;
    char buff[CPE_MAX_LINE_SZ + 1] = { 0 };

    (void)memcpy((void *)buff, (void *)tkn->start, tkn->len);
    tmp = strspn(buff, "0123456789.");
    if (tkn->len == tmp) { rv = (int)1; }

    return rv;
}

int cpe_token_is_keyword(struct cpe_token * tkn)
{
    int rv = (int)0;
    int idx;
    char * kyw = NULL;

    for (idx = (int)0; idx < CPE_NUM_KEYWORDS; idx++)
    {
        kyw = cpe_keyword_get(idx);
        if (!(strncasecmp(kyw, tkn->start, tkn->len)))
        {
            tkn->kyw = cpe_keyword_code_get(idx);
            rv = (int)1;
            break;
        }
    }

    return rv;
}

void cpe_display_token(const struct cpe_token tkn)
{
    char buf[CPE_MAX_LINE_SZ] = { 0 };

    snprintf(buf, tkn.len, "         Token: %s", tkn.start);
    display_text_nl(buf);

    sprintf(buf, "  Token Length: %d", tkn.len);
    display_text_nl(buf);

    display_text("Token Category: ");
    switch (tkn.cat)
    {
        case (cpe_token_cat_t)CPE_TOKEN_CAT_UNDEFINED:
            display_text("UNDEFINED");
            break;
        case (cpe_token_cat_t)CPE_TOKEN_CAT_INTEGER:
            display_text("INTEGER");
            break;
        case (cpe_token_cat_t)CPE_TOKEN_CAT_DECIMAL:
            display_text("DECIMAL");
            break;
        case (cpe_token_cat_t)CPE_TOKEN_CAT_KEYWORD:
            display_text("KEYWORD");
            break;
        case (cpe_token_cat_t)CPE_TOKEN_CAT_STRING:
            display_text("STRING");
            break;
        default:
            display_text("MAX");
    }
    display_text_nl("");

    display_text(" Token Keyword: ");
    switch (tkn.kyw)
    {
        case (cpe_token_keyword_t)CPE_KEYWORD_UNDEFINED:
            display_text("UNDEFINED");
            break;
        case (cpe_token_keyword_t)CPE_KEYWORD_HELP:
            display_text("HELP");
            break;
        default:
            display_text("MAX");
    }
    display_text_nl("");
}

uint8_t cpe_cmp_syntax_tkns(struct cpe_syntax_tkn a,
                            struct cpe_syntax_tkn b)
{
    uint8_t rv = 0;

    if ((a.cat == b.cat) && (a.kyw == b.kyw))
        rv = 1;

    return rv;
}

static void cpe_clr_buffer(void)
{
    (void)memset((void *)&cpe_cmd_str[0],
                 '\0',
                 (sizeof(char) * CONSOLE_MAX_LINE_SZ));
}

static void cpe_display_state(void)
{
    if (!((uint32_t)CPE_FLAG_DISPLAYED_STATE & cmd_proc_state.flags))
    {
        switch (cmd_proc_state.state)
        {
            case CPE_STATE_WAITING_FOR_DATA:
                display_text_nl("CPE_STATE_WAITING_FOR_DATA");
                break;
            case CPE_STATE_LOOKING_FOR_TOKENS:
                display_text_nl("CPE_STATE_LOOKING_FOR_TOKENS");
                break;
            case CPE_STATE_CATEGORIZING_TOKENS:
                display_text_nl("CPE_STATE_CATEGORIZING_TOKENS");
                break;
            case CPE_STATE_CHECKING_SYNTAX:
                display_text_nl("CPE_STATE_CHECKING_SYNTAX");
                break;
            default:
                break;
        }

        // Only want to display the state once per change
       cpe_set_flags((uint32_t)CPE_FLAG_DISPLAYED_STATE);
    }
}
