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

#ifndef TOKENIZER_H
#define TOKENIZER_H

// token name (e_token_<name>) must have a minimum length of 4 chars
typedef enum
{
  e_token_UNKNOWN = -1,
  e_token_NULL = 0,
  e_token_MOVE,
  e_token_ADDV,
  e_token_SUBV,
  e_token_MULV,
  e_token_DIVV,
  e_token_DUMP,
  e_token_REGISTER,
  e_token_LITERAL,
} e_token_type_t;

typedef struct
{
  e_token_type_t type;
  const char *repr;
} e_token_t;

typedef struct
{
  const char *filename;
  const char *source;
  int source_length;
  int current_position, current_line;
  int line_start, char_start;
} e_tokenizer_t;

const char *token_type_as_cstr(e_token_type_t type);
e_token_t create_new_token(e_token_type_t type, const char *repr);
e_tokenizer_t create_new_tokenizer(const char *filename, const char *source, int source_length);
e_token_t *start_tokenizer(e_tokenizer_t *tz_interface);

#endif // TOKENIZER_H
