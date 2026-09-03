#ifndef PRETTYPRINT_H
#define PRETTYPRINT_H

#include <Vendor/stb_ds.h>

#ifdef USE_PRETTYPRINT_H

// I KNOW, this is a horrible way to do this...
// TODO: use malloc calls and snprintf() to do this properly
char *int_arr_as_str(int *arr)
{
  char *result = NULL;
  arrput(result, '[');
  for (int i = 0; i < arrlen(arr); ++i)
  {
    arrput()
  }
}

#endif // USE_PRETTYPRINT_H

#endif // PRETTYPRINT_H