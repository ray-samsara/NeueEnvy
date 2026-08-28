#ifndef T_STACK_H
#define T_STACK_H

typedef enum {
  eo_MOVE,
  eo_ADDV,
  eo_SUBV,
  eo_MULV,
  eo_DIVV,
  eo_DUMP,
} e_obj_type;

// e.g: > 5 ra
// {
//  .type: eo_MOVE,
//  .data: {
//    .reg_name: "ra",
//    .reg_data: "5"
//  }
// }
typedef struct {
  char *reg_name;
  char *reg_data;
} e_reg_t;

typedef struct {
  e_obj_type type;
  e_reg_t data;
} e_stack_object_t;

#endif // T_STACK_H
