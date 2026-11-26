#include "pdf.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct file_data {
  usize size;
  u8 *data;
};

usize get_file_size(const file_data* restrict f) {
    if (f) return f->size;
    else return 0;
}
const u8* get_file_data(const file_data* restrict f) {
    if (f) return f->data;
    else return NULL;
}
void destroy_file_data(file_data* restrict f) {
    if (f) {
        free(f->data);
        free(f);
    }
}

file_data *readfile(const char *restrict file_name) {
  if (!file_name)
    return NULL;

  FILE *f = fopen(file_name, "rb");
  if (!f) {
    err_msg("File `%s` not found!\n", file_name);
    return NULL;
  }
  if (fseek(f, 0, SEEK_END) != 0) {
    fclose(f);
    return NULL;
  }

  long end = ftell(f);
  if (end < 0) {
    fclose(f);
    return NULL;
  }

  usize f_size = (usize)end;
  u8 *f_content = malloc(f_size + 1);
  if (!f_content) {
    err_msg("Function `malloc` failed...\n");
    fclose(f);
    return NULL;
  }
  f_content[f_size] = 0;
  rewind(f);
  if (fread(f_content, 1, f_size, f) != f_size) {
    err_msg("`fread` did not read proper amount of data!\n");
    free(f_content);
    fclose(f);
    return NULL;
  }
  fclose(f);
  file_data *f_output = malloc(sizeof(*f_output));
  if (!f_output) {
    free(f_content);
    return NULL;
  }
  f_output->data = f_content;
  f_output->size = f_size;
  return f_output;
}
