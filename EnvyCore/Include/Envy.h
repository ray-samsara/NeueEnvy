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

#ifndef ENVY_H
#define ENVY_H

#ifndef LIBENVY_VERSION
#define LIBENVY_VERSION   "<LIBENVY_VERSION>"
#endif
#define LIBENVY_DEV_STAGE "alpha"

#ifndef LIBENVY_CC
#define LIBENVY_CC "<LIBENVY_CC>"
#endif // LIBENVY_CC

#ifndef LIBENVY_CC_VERSION
#define LIBENVY_CC_VERSION "<LIBENVY_CC_VERSION>"
#endif // LIBENVY_CC_VERSION

#ifndef LIBENVY_COMPILATION_DATE
#define LIBENVY_COMPILATION_DATE "<LIBENVY_COMPILATION_DATE>"
#endif

typedef enum
{
  e_task_compile,
  e_task_simulate,
  e_task_previewtokens
} e_task_type_t;

typedef struct
{
  e_task_type_t type;
  const char *fn_in;
  const char *fn_out;
} e_task_t;

e_task_t envy_create_new_task (e_task_type_t type, const char *input_filename,
                               const char *output_filename);
int envy_start_task (e_task_t *task);

#endif // ENVY_H