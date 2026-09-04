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

#ifndef ERRORREPORTING_H
#define ERRORREPORTING_H

#define CERR  "\x1b[1;31m"
#define CWARN "\x1b[1;33m"
#define CDBG "\x1b[2m"

#define report_error(...) { \
  fprintf(stderr, "\n\x1b[1;31menvycore: fatal(fn=%s(), line=%d)\x1b[0m:\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, "\x1b[1;31m"); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "\x1b[0m"); \
}

#define report_warning(...) { \
  fprintf(stderr, "\n\x1b[1;33menvycore: warning(fn=%s(), line=%d)\x1b[0m:\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, "\x1b[1;33m"); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "\x1b[0m"); \
}

#define report_debug(...) { \
  fprintf(stderr, "\n\x1b[2menvycore: debug(fn=%s(), line=%d)\x1b[0m:\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, "\x1b[1;2m"); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "\x1b[0m"); \
}

// when an error message needs to print more things, call and use this function instead
#define re_expand_on(c, ...) { \
  fprintf(stderr, "... "); \
  fprintf(stderr, "%s", c); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "\x1b[0m"); \
}

#endif // ERRORREPORTING_H
