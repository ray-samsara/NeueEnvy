#include <stdio.h>
#include <stdlib.h>

#include "../Simulate.h"
#include "../../Tokenizer.h"
#include "Stack.h"

#include <Common/ArrayLength.h>
#include <Common/ErrorReporting.h>

#include <Vendor/stb_ds.h>

int simulate_components(e_token_t *tokens)
{
  int token_size = arrlen(tokens);
  /*
  for (int i = 0; i < component_size; ++i)
  {
    printf("line %d:\n", i);
    printf("... tokens[%d]->type = %s\n", i, token_type_as_cstr(tokens[i].type));
    printf("... tokens[%d]->repr = %s\n", i, tokens[i].repr);
  }
  */

  e_ts_stack_object_t *stack = NULL;
  for (int i = 0; i < token_size; ++i)
  { 
    switch (tokens[i].type)
    {
      // TODO: keep e_token_NULL in Tokenizer.h
      case e_token_UNKNOWN:
      case e_token_NULL:
        report_error("unknown token found during simulation; cannot populate stack\n");
        abort();
      case e_token_MOVE:
        arrput(stack, create_new_stack_object(e_ts_stack_object_type_Move, atoi(tokens[i++].repr)));
        break;
      case e_token_ADDV:
        arrput(stack, create_new_stack_object(e_ts_stack_object_type_Add, atoi(tokens[i++].repr)));
        break;
      case e_token_DUMP:
        arrput(stack, create_new_stack_object(e_ts_stack_object_type_Dump, -1));
        break;
      case e_token_REGISTER:
      case e_token_LITERAL:
        break;
    }
  }

  return 0;
}