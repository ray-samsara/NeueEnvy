#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "Stack.h"

#include <Tasks/Simulate.h>

#include <Vendor/stb_ds.h>

#define create_new_register(name, data) (e_reg_t){ name, data }
#define create_new_stack_object(type, data) (e_stack_object_t){ type, data }
#define pretty_print_stack(stack)                                              \
  do {                                                                         \
    printf("stack[%d] {\n", i);                                                \
    printf("  .type = '%s'\n", obj_type_as_str(stack[i].type));                \
    printf("  .data = {\n");                                                   \
    printf("    .reg_name = '%s'\n", stack[i].data.reg_name);                  \
    printf("    .reg_data = '%s'\n", stack[i].data.reg_data);                  \
    printf("  }\n");                                                           \
    printf("}\n\n");                                                           \
  } while (0)

static char *obj_type_as_str(e_obj_type type)
{
  switch (type)
  {
    case eo_MOVE: return "eo_MOVE";
    case eo_ADDV: return "eo_ADDV";
    case eo_DUMP: return "eo_DUMP";
    default: return "<invalid object type>";
  }
}

static e_stack_object_t *populate_stack(e_token_t *tokens)
{
  e_stack_object_t *stack = NULL;

  for (int i = 0; i < arrlen(tokens); ++i)
  {
    switch (tokens[i].type)
    {
      case e_token_UNKNOWN:
      case e_token_NULL:
        break;
      case e_token_MOVE:
        arrput(stack, create_new_stack_object(eo_MOVE, create_new_register(tokens[i+2].repr, tokens[i+1].repr)));
        break;
      case e_token_ADDV:
        arrput(stack, create_new_stack_object(eo_ADDV, create_new_register(tokens[i+2].repr, tokens[i+1].repr)));
        break;
      case e_token_DUMP:
        arrput(stack, create_new_stack_object(eo_DUMP, {0}));
        break;
      case e_token_REGISTER:
      case e_token_LITERAL:
        break;
    }
  }

  return stack;
}

int simulate_tokens(e_token_t *tokens)
{
  e_stack_object_t *stack = populate_stack(tokens);
  int *semantic_stack = NULL;

  for (int i = 0; i < arrlen(stack); ++i)
  {
    // pretty_print_stack(stack);

    switch (stack[i].type)
    {
      case eo_MOVE:
        arrput(semantic_stack, atoi(stack[i].data.reg_data));
        break;
      case eo_ADDV:
        int lhs = arrpop(semantic_stack);
        int rhs = arrpop(semantic_stack);
        arrput(semantic_stack, lhs + rhs);
        break;
      case eo_DUMP:
        printf("%d\n", arrpop(semantic_stack));
        break;
    }
  }

  return 0;
}
