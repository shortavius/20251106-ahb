#if !defined(COMMAND_PROCESSING_ENGINE_H)
#define COMMAND_PROCESSING_ENGINE_H


#include <stdint.h>
#include <string.h>


// This defines the number of character that will be allowed in a single
// command line.
#define CPE_MAX_LINE_SZ                 80

// This defines the number of tokens that can be found in a single command
// line.
#define CPE_MAX_TOKENS_PER_LINE         10

#define CPE_NUM_KEYWORDS                6

#define CPE_FLAG_DISPLAYED_STATE        0x00000001

// This defines the possible states that the command processing engine can be
// in.
typedef enum
{
    // The processing engine is waiting for data to be given to it.
    CPE_STATE_WAITING_FOR_DATA,
    CPE_STATE_LOOKING_FOR_TOKENS,
    CPE_STATE_CATEGORIZING_TOKENS,
    CPE_STATE_CHECKING_SYNTAX,
    // The max possible states for the processing engine.
    CPE_STATE_MAX_STATE
} cpe_state_t;

typedef enum
{
    CPE_TOKEN_CAT_UNDEFINED,
    CPE_TOKEN_CAT_INTEGER,
    CPE_TOKEN_CAT_DECIMAL,
    CPE_TOKEN_CAT_KEYWORD,
    CPE_TOKEN_CAT_STRING,
    CPE_TOKEN_CAT_MAX
} cpe_token_cat_t;

typedef enum
{
    CPE_KEYWORD_UNDEFINED,
    CPE_KEYWORD_HELP,
    CPE_KEYWORD_HRTBT,
    CPE_KEYWORD_GET,
    CPE_KEYWORD_SET,
    CPE_KEYWORD_DELAY,
    CPE_KEYWORD_MAX
} cpe_token_keyword_t;

struct cpe_token {
    char * start;
    size_t len;
    cpe_token_cat_t cat;
    cpe_token_keyword_t kyw;
};

// This contains all the information required to run the command processing
// engine.
struct cpe_info {
    // Maintains the current state of the command processing engine
    cpe_state_t state;

    // The command string that is currently being processed
    char * proc_str;

    // The tokens for the current command string
    struct cpe_token token[CPE_MAX_TOKENS_PER_LINE];

    // The number of tokens found
    uint8_t token_cnt;

    // Various flags used by the command processing engine
    uint32_t flags;
};

struct cpe_syntax_tkn {
    cpe_token_cat_t cat;
    cpe_token_keyword_t kyw;
};

struct cpe_cmd_syntax {
    uint8_t count;
    struct cpe_syntax_tkn * syntax_tkns;
    void (*action)(void * x);
};


void cpe_cfg(void);
void cpe_action(void);
void cpe_set_processing_buffer(const char * const new_buffer);
void cpe_set_flags(uint32_t flags);
void cpe_clr_flags(uint32_t flags);
char * cpe_skip_spcs(char * st);
struct cpe_info * cpe_get_info(void);
int cpe_token_is_integer(struct cpe_token * tkn);
int cpe_token_is_decimal(struct cpe_token * tkn);
int cpe_token_is_keyword(struct cpe_token * tkn);

char * cpe_keyword_get(int sel);
cpe_token_keyword_t cpe_keyword_code_get(int sel);

void cpe_token_locate(void);
void cpe_token_categorizer(void);
void cpe_checking_syntax(void);

void cpe_display_token(const struct cpe_token tkn);

uint8_t cpe_cmp_syntax_tkns(struct cpe_syntax_tkn a,
                            struct cpe_syntax_tkn b);

#endif /* COMMAND_PROCESSING_ENGINE_H */
