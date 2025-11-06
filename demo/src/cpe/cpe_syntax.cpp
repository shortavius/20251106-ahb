#include "cpe.h"
#include "../console/console.h"
#include "../cmd_help/cmd_help.h"
#include "../cmd_hrtbt/cmd_hrtbt.h"


void cpe_checking_syntax(void)
{
    struct cpe_info * info = cpe_get_info();
    uint8_t valid_syntax = 0x0;

    // If nothing has been entered, then do nothing
    if (((uint8_t)1 == info->token_cnt) &&
        ((size_t)0 == info->token[0].len))
    {
        display_prompt();
        info->state = (cpe_state_t)CPE_STATE_WAITING_FOR_DATA;

        return;
    }

    // The first item should be the main command
    if ((cpe_token_keyword_t)CPE_KEYWORD_UNDEFINED == info->token[0].kyw)
    {
        display_command_not_found();
        display_prompt();
        info->state = (cpe_state_t)CPE_STATE_WAITING_FOR_DATA;

        return;
    }

    if (!valid_syntax) { valid_syntax = cmd_help_syntax(); }
    if (!valid_syntax) { valid_syntax = cmd_hrtbt_syntax(); }

    // Check various syntax
    if ((uint8_t)0x0 == valid_syntax)
    {
        display_syntax_error();
    }

    display_prompt();
    info->state = (cpe_state_t)CPE_STATE_WAITING_FOR_DATA;
}
