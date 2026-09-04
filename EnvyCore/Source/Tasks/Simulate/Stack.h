/*
 * Copyright (c) 2026 Ray Samsara
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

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
