#ifndef ARRAYLENGTH_H
#define ARRAYLENGTH_H

// NOT to be confused with stb_ds's arrlen()
#define array_length(array) sizeof(array) / sizeof(array[0])

#endif // ARRAYLENGTH_H