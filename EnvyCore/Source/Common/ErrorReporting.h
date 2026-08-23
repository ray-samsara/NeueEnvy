#ifndef ERRORREPORTING_H
#define ERRORREPORTING_H

#define report_error(...) { \
  fprintf(stderr, "\nenvycore: fatal(fn=%s(), line=%d):\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "...\n"); \
}

#define report_warning(...) { \
  fprintf(stderr, "\nenvycore: warning(fn=%s(), line=%d):\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, __VA_ARGS__); \
}

#define report_debug(...) { \
  fprintf(stderr, "\nenvycore: debug(fn=%s(), line=%d):\n", __func__, __LINE__); \
  fprintf(stderr, "... "); \
  fprintf(stderr, __VA_ARGS__); \
  fprintf(stderr, "...\n"); \
}

// when an error message needs to print more things, call and use this function instead
#define re_expand_on(...) { \
  fprintf(stderr, "... "); \
  fprintf(stderr, __VA_ARGS__); \
}

#endif // ERRORREPORTING_H