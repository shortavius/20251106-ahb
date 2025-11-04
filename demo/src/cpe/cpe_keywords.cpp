#include "cpe.h"


char * cpe_keyword_list[CPE_NUM_KEYWORDS] = {
    "?",
    "help"
};

cpe_token_keyword_t cpe_keyword_list_code[CPE_NUM_KEYWORDS] = {
    (cpe_token_keyword_t)CPE_KEYWORD_HELP,
    (cpe_token_keyword_t)CPE_KEYWORD_HELP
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