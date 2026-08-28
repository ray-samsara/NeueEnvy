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
