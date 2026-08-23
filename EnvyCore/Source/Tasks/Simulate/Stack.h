#ifndef T_STACK_H
#define T_STACK_H

#include <Tokenizer.h>

typedef enum
{
  e_ts_stack_object_type_Move,
  e_ts_stack_object_type_Add,
  e_ts_stack_object_type_Dump,
} e_ts_stack_object_type_t;

typedef struct
{
  char *name;
  int id; // id is extracted from the name
  int data;
} e_ts_stack_register_t;

typedef struct
{
  e_ts_stack_object_type_t type;
  e_ts_stack_register_t data;
} e_ts_stack_object_t;

#define create_new_stack_object(type, data) (e_ts_stack_object_t) { type, data }

#endif // T_STACK_H