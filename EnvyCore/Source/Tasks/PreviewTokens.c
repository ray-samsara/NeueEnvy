#include <stdio.h>

#include <Tokenizer.h>
#include <Common/ErrorReporting.h>

#include <Vendor/stb_ds.h>

int preview_tokens(e_token_t *tokens)
{
  int token_size = arrlen(tokens);
  for (int i = 0; i < token_size; ++i)
  {
    printf("tokens[%d]->type = %s\n", i, token_type_as_cstr(tokens[i].type));
    printf("tokens[%d]->repr = %s\n", i, tokens[i].repr);
  }
  return 0;
}