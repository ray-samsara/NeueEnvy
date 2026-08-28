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