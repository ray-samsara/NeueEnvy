#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Envy.h"
#include "Tokenizer.h"
#include "Common/ErrorReporting.h"
#include "Tasks/Simulate.h"
#include "Tasks/PreviewTokens.h"

static const char *read_source(const char *file_path)
{
  FILE *file_pointer = fopen(file_path, "r");
  if (file_pointer == NULL)
  {
    report_error("cannot open %s (errno=%d, errno_msg=%s)\n", file_path, errno, strerror(errno));
    abort();
  }

  static char temporary_buffer[16384];
  static char file_contents[16384];
  while (fgets(temporary_buffer, sizeof(temporary_buffer), file_pointer))
  {
    strcat(file_contents, temporary_buffer);
  }

  fclose(file_pointer);
  return file_contents;
}

e_task_t envy_create_new_task(
  e_task_type_t type,
  const char *input_filename,
  const char *output_filename
  )
{
  report_warning("this is a very early build of envycore/libenvy that has bugs and other oddities; proceed with caution\n");
  return (e_task_t) {
    .type = type,
    .fn_in = input_filename,
    .fn_out = output_filename
  };
}

int envy_start_task(e_task_t *task)
{
  // fprintf(stderr, "TODO: read %s and %s it to %s\n", task->fn_in, task_type_as_cstr(task->type), task->fn_out);

  const char *source = read_source(task->fn_in);
  /*
  if (task->type == e_task_simulate)
  {
    e_tokenizer_t tz_interface = create_new_tokenizer(source, strlen(source));
    return simulate_components(start_tokenizer(&tz_interface));
  }
  else
  {
    report_error("task->type is set to e_task_compile, which has not been implemented yet\n");
    abort();
  }
  */
  e_tokenizer_t tz_interface = create_new_tokenizer(task->fn_in, source, strlen(source));
  switch (task->type)
  {
    case e_task_simulate:
      return simulate_tokens(start_tokenizer(&tz_interface));
    case e_task_compile:
      report_error("task->type is set to e_task_compile, which has not been implemented yet\n");
      abort();
    case e_task_previewtokens:
      return preview_tokens(start_tokenizer(&tz_interface));
    default:
      report_error("unknown task type (task->type=%d)\n", task->type);
      abort();
  }
}
