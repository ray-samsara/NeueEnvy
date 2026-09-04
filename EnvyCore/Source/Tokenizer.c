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

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Tokenizer.h"

#include <Common/ErrorReporting.h>

#include <Vendor/stb_ds.h>

#define create_new_token(repr, type)                                           \
  (e_token_t) { repr, type }

#define peek_at_next_char(tz_interface)                                        \
  (tz_interface->current_position >= tz_interface->source_length)              \
      ? '\0'                                                                   \
      : tz_interface->source[tz_interface->current_position++]

#define peek_further_at_next_char(tz_interface, len)                           \
  (tz_interface->current_position >= tz_interface->source_length)              \
      ? '\0'                                                                   \
      : tz_interface->source[tz_interface->current_position += len]

#define dont_expect_anything_else(tz_interface)                                \
  do {                                                                         \
    if (peek_at_next_char((tz_interface)) != ' ') {                            \
      report_junk(tz_interface);                                               \
      abort();                                                                 \
    }                                                                          \
  } while (0)

#define report_junk(tz_interface)                                              \
  do {                                                                         \
    report_error("%s at line %d: segment '%s' contains junk\n",                \
                 (tz_interface)->filename, (tz_interface)->current_line,       \
                 substring((tz_interface)->source,                             \
                           (tz_interface)->current_position - 1,               \
                           (tz_interface)->current_position));                 \
    abort();                                                                   \
                                                                               \
  } while (0)

#define report_junk_more_info(tz_interface, msg)                               \
  do {                                                                         \
    report_error("%s at line %d: segment '%s' contains junk\n",                \
                 (tz_interface)->filename, (tz_interface)->current_line,       \
                 substring((tz_interface)->source,                             \
                           (tz_interface)->current_position - 1,               \
                           (tz_interface)->current_position));                 \
    re_expand_on(CERR, msg) abort();                                           \
                                                                               \
  } while (0)

// CAUTION: vibe coded function (model=gpt-5.6-luna, host=duck.ai)
// and malloc'd memory gets unalloc'd by the os... really hate c for this
static char *strip_whitespace(const char *str)
{
  size_t length = 0;

  // Count non-whitespace characters
  for (const char *p = str; *p != '\0'; p++)
  {
    if (!isspace((unsigned char)*p))
    {
      length++;
    }
  }

  char *result = malloc(length + 1);
  if (result == NULL)
  {
    return NULL;
  }

  // Copy non-whitespace characters
  char *out = result;
  for (const char *p = str; *p != '\0'; p++)
  {
    if (!isspace((unsigned char)*p))
    {
      *out++ = *p;
    }
  }

  *out = '\0';
  return result;
}

// CAUTION: vibe coded function (model=gpt-5.6-luna, host=duck.ai)
// and malloc'd memory gets unalloc'd by the os... really hate c for this
static char *substring(const char *str, size_t start, size_t end)
{
  if (str == NULL || start == 0 || end < start)
    return NULL;

  size_t length = strlen(str);

  /* start and end are 1-based and inclusive */
  if (start > length || end > length)
    return NULL;

  size_t substring_length = end - start + 1;
  char *result = malloc(substring_length + 1);

  if (result == NULL)
      return NULL;

  memcpy(result, str + (start - 1), substring_length);
  result[substring_length] = '\0';
  // fprintf(stderr, "envycore: debug(%s(%p, %zu, %zu)), strlen(result) = %zu\n", __func__, str, start, end, strlen(result));

  return result;
}

// probably a naive way to do this but i don't care anymore
static const char *char_as_cstr(char ch)
{
  char *result = malloc(2);
  result[0] = ch;
  result[1] = '\0';
  return result;
}

static const char *collect_register(char c1, int c2)
{
  char *result = malloc(3);
  result[0] = c1;
  result[1] = c2;
  result[2] = '\0';
  return result;
}

// uses stb_ds
static char *form_string_from_int_array(int *values)
{
  size_t length = arrlen(values);
  size_t string_size = 1;
  char *result;
  char *cursor;
  int written;

  for (size_t i = 0; i < length; ++i)
  {
    written = snprintf(NULL, 0, "%d", values[i]);

    if (written < 0)
    {
      return NULL;
    }

    string_size += (size_t)written;

    if (i + 1 < length)
    {
      string_size += 1;
    }
  }

  result = malloc(string_size);

  if (result == NULL)
  {
    return NULL;
  }

  cursor = result;

  for (size_t i = 0; i < length; ++i)
  {
    written = sprintf(cursor, "%d", values[i]);
    cursor += written;
  }

  *cursor = '\0';

  return result;
}

static bool char_matches(e_tokenizer_t *tz_interface, char target)
{
  if (tz_interface->current_position >= tz_interface->source_length)
    return false;
  if (tz_interface->source[tz_interface->current_position] != target)
    return false;

  tz_interface->current_position += 1;
  return true;
}

static e_token_t handle_number_literal(e_tokenizer_t *tz_interface)
{
  /*
  while (isdigit(peek_at_next_char(tz_interface)))
  {
    tz_interface->current_position++;
  }

  if (peek_at_next_char(tz_interface) == '.' && isdigit(peek_further_at_next_char(tz_interface, 2)))
  {
    report_junk_more_info(tz_interface, "envy does not support floating point characters\n");
    abort();
  }

  return create_new_token(
      e_token_LITERAL, (const char *)substring(tz_interface->source,
                                               tz_interface->current_position - 1,
                                               tz_interface->current_position));
  */
  int *collected_digits = NULL;
  while (isdigit(peek_at_next_char(tz_interface)))
  {
    arrput(collected_digits, tz_interface->source[tz_interface->current_position++]);
  }
  return create_new_token(e_token_LITERAL, form_string_from_int_array(collected_digits));
}

const char *token_type_as_cstr(e_token_type_t type)
{
  switch (type)
  {
    case e_token_UNKNOWN: return "e_token_UNKNOWN";
    case e_token_NULL: return "e_token_NULL";
    case e_token_MOVE: return "e_token_MOVE";
    case e_token_ADDV: return "e_token_ADDV";
    case e_token_SUBV: return "e_token_SUBV";
    case e_token_MULV: return "e_token_MULV";
    case e_token_DIVV: return "e_token_DIVV";
    case e_token_DUMP: return "e_token_DUMP";
    case e_token_REGISTER: return "e_token_REGISTER";
    case e_token_LITERAL: return "e_token_LITERAL";
    default:
      report_error("unreachable e_token_type_t, typo or garbage value (type=%d)\n", type);
      abort();
  }
}

e_tokenizer_t create_new_tokenizer(const char *filename, const char *source, int source_length)
{
  return (e_tokenizer_t) {
    .filename = filename,
    .source = source,
    .source_length = source_length,
    .current_line = 1,
    .current_position = 0,
    .line_start = 1,
    .char_start = 0,
  };
}

// > + . 123 r1, r2, r3
e_token_t *start_tokenizer(e_tokenizer_t *tz_interface)
{
  e_token_t *result = NULL;
  while (!(tz_interface->current_position >= tz_interface->source_length))
  {
    tz_interface->char_start = tz_interface->current_position;
    tz_interface->line_start = tz_interface->current_line;

    char next_character = tz_interface->source[tz_interface->current_position++];
    switch (next_character)
    {
      case '\t':
      case '\r':
      case ' ':
        break;
      case '\n':
        tz_interface->current_line++;
        tz_interface->char_start = tz_interface->current_position;
        break;
      case '>':
        dont_expect_anything_else(tz_interface);
        arrput(result, create_new_token(e_token_MOVE, char_as_cstr(next_character)));
        break;
      case '+':
        dont_expect_anything_else(tz_interface);
        arrput(result, create_new_token(e_token_ADDV, char_as_cstr(next_character)));
        break;
      case '-':
        dont_expect_anything_else(tz_interface);
        arrput(result, create_new_token(e_token_SUBV, char_as_cstr(next_character)));
        break;
      case '*':
        dont_expect_anything_else(tz_interface);
        arrput(result, create_new_token(e_token_MULV, char_as_cstr(next_character)));
        break;
      case '/':
        dont_expect_anything_else(tz_interface);
        arrput(result, create_new_token(e_token_DIVV, char_as_cstr(next_character)));
        break;
      case '.':
        // dont_expect_anything_else(tz_interface);
        /*
        if (peek_at_next_char(tz_interface) != '\n')
          report_junk(tz_interface);
        else if (peek_at_next_char(tz_interface) != ' ')
          report_junk(tz_interface);
        */

        /*
        if (peek_at_next_char(tz_interface) == '\n')
          arrput(result, create_new_token(e_token_DUMP, char_as_cstr(next_character)));
        if (peek_at_next_char(tz_interface) == ' ')
          arrput(result, create_new_token(e_token_DUMP, char_as_cstr(next_character)));
        else
          report_junk(tz_interface);
        break;
        */

        bool newline_encountered = false;
        bool space_encountered = false;
        switch (peek_at_next_char(tz_interface))
        {
          case '\n':
            newline_encountered = true;
            arrput(result, create_new_token(e_token_DUMP, char_as_cstr(next_character)));
            break;
          case ' ':
            space_encountered = true;
            arrput(result, create_new_token(e_token_DUMP, char_as_cstr(next_character)));
            break;
          default:
            if (newline_encountered || (newline_encountered && space_encountered))
            {
              arrput(result, create_new_token(e_token_DUMP, char_as_cstr(next_character)));
              break;
            }

            if (!newline_encountered)
            {
              report_error("%s at line %d: newline missing\n", tz_interface->filename, tz_interface->current_line);
              abort();
            }
            report_junk(tz_interface);
            abort();
        }
        break;
      case 'r':
        if (isdigit(peek_at_next_char(tz_interface)))
        {
          report_error("alphanumeric registers in envy is WIP and hasn't been implemented yet, cannot continue\n");
          re_expand_on(CDBG, "register in context: %s\n", substring(tz_interface->source, tz_interface->current_position - 1, tz_interface->current_position));
          abort();

          // arrput(result, create_new_token(e_token_LITERAL, collect_register(next_character, peek_at_next_char(tz_interface))));
          // break;
        }
        arrput(result, create_new_token(
          e_token_REGISTER,
          collect_register(
            next_character,
            tz_interface->source[tz_interface->current_position - 1]
            )
          )
        );
        break;

        /*
        report_error(
          "<FILENAME_HERE>:%d:%d: junk in segment near >>> %s <<<\n",
          tz_interface->current_line, tz_interface->char_start,
          substring(tz_interface->source, tz_interface->current_position - 1, tz_interface->current_position)
        );
        abort();
        */
      default:
        if (isdigit(next_character))
        {
          arrput(result, handle_number_literal(tz_interface));
          break;
        }

        arrput(result, create_new_token(e_token_LITERAL, char_as_cstr(next_character)));
        break;
    }
  }
  return result;
}
