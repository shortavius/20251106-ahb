#include "cpe.h"


char * cpe_keyword_list[CPE_NUM_KEYWORDS] = {
    "?",
    "help",
    "hrtbt",
    "get",
    "set",
    "delay"
};

cpe_token_keyword_t cpe_keyword_list_code[CPE_NUM_KEYWORDS] = {
    (cpe_token_keyword_t)CPE_KEYWORD_HELP,
    (cpe_token_keyword_t)CPE_KEYWORD_HELP,
    (cpe_token_keyword_t)CPE_KEYWORD_HRTBT,
    (cpe_token_keyword_t)CPE_KEYWORD_GET,
    (cpe_token_keyword_t)CPE_KEYWORD_SET,
    (cpe_token_keyword_t)CPE_KEYWORD_DELAY
};


char * cpe_keyword_get(int sel)
{
    if (sel >= (int)CPE_NUM_KEYWORDS) { return NULL; }

    return cpe_keyword_list[sel];
}

cpe_token_keyword_t cpe_keyword_code_get(int sel)
{
    if (sel >= (int)CPE_NUM_KEYWORDS)
    { 
        return (cpe_token_keyword_t)CPE_KEYWORD_MAX;
    }

    return cpe_keyword_list_code[sel];
}