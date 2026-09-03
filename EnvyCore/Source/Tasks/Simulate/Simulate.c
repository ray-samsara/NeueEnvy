#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "Stack.h"

#include <Tasks/Simulate.h>

#if defined(_WIN32) && defined(__MINGW32__) || defined(__MINGW64__)
#define STB_DS_IMPLEMENTATION
#endif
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
    case eo_SUBV: return "eo_SUBV";
    case eo_MULV: return "eo_MULV";
    case eo_DIVV: return "eo_DIVV";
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
      case e_token_SUBV:
        arrput(stack, create_new_stack_object(eo_SUBV, create_new_register(tokens[i+2].repr, tokens[i+1].repr)));
        break;
      case e_token_MULV:
        arrput(stack, create_new_stack_object(eo_MULV, create_new_register(tokens[i+2].repr, tokens[i+1].repr)));
        break;
      case e_token_DIVV:
        arrput(stack, create_new_stack_object(eo_DIVV, create_new_register(tokens[i+2].repr, tokens[i+1].repr)));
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

    // TODO: for -, * and /. it's a very ballsy workaround for how the tokenizer tokenizes registers. FIX IT!
    switch (stack[i].type)
    {
      case eo_MOVE:
        arrput(semantic_stack, atoi(stack[i].data.reg_data));
        break;
      case eo_ADDV:
        int a_lhs = arrpop(semantic_stack);
        int a_rhs = arrpop(semantic_stack);
        arrput(semantic_stack, a_lhs + a_rhs);
        break;
      case eo_SUBV:
        int s_lhs = arrpop(semantic_stack);
        int s_rhs = arrpop(semantic_stack);
        arrput(semantic_stack, s_rhs - s_lhs);
        break;
      case eo_MULV:
        int m_lhs = arrpop(semantic_stack);
        int m_rhs = arrpop(semantic_stack);
        arrput(semantic_stack, m_rhs * m_lhs);
        break;
      case eo_DIVV:
        int d_lhs = arrpop(semantic_stack);
        int d_rhs = arrpop(semantic_stack);
        arrput(semantic_stack, d_rhs / d_lhs);
        break;
      case eo_DUMP:
        printf("%d\n", arrpop(semantic_stack));
        break;
    }
  }

  return 0;
}
