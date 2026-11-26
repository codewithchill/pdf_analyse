#include "pdf.h"
#include <string.h>


bool is_pdf_file_format(file_data *f_data) {
  if (get_file_size(f_data) == 0) {
    fprintf(stderr, "ERR: File doesnot have any data to be read...\n");
    destroy_file_data(f_data);
    return 0;
  }
  usize pdf_byes_read = 0;

  const char *pdf_start_sign = "%PDF-";
  const usize pdf_start_sign_len = 5;
#ifdef DEBUG
    message("PDF Data Start: %p\n", get_file_data(f_data));
#endif
  if (!strncmp(pdf_start_sign, (const char*)get_file_data(f_data), pdf_start_sign_len))
    message("PDF Init Sign Matched...\n");
  const char *line_end = strstr((const char*)get_file_data(f_data), "\n");
  if (line_end == NULL) {
    destroy_file_data(f_data);
    return false;
  }
  usize raw_pdf_ver_str = (u8 *)line_end - get_file_data(f_data) + 1;
  usize pdf_ver_size = raw_pdf_ver_str - 2;
  char *pdf_version = malloc(pdf_ver_size + 1);
  strncpy(pdf_version, (void *)(get_file_data(f_data) + 1),
          pdf_ver_size); /** +1 for the % symbol before PDF */
  message("PDF Version: %s\n", pdf_version);
  pdf_byes_read += raw_pdf_ver_str;
  /*******/
  // printf("\nData: %p\nLine End: %p\nLine Size: %ld\n\n", get_file_data(f_data), line_end, raw_pdf_ver_str);

  /*******/
  const char *pdf_end_sign = "%%EOF\r\n";
  const usize pdf_end_sign_len = 7;
  if (!strncmp(pdf_end_sign, (const char*)get_file_data(f_data) + get_file_size(f_data) - pdf_end_sign_len,
               pdf_end_sign_len))
    message("PDF Ending Sign Matched (last 7 bytes)\n");
  else err_msg("PDF Ending Sign not Matched\n");
  /*******/

  printf("------------------");
  // for (usize i = 0 + pdf_byes_read; i != 10 + pdf_byes_read; i++) {
  //   char d = get_file_data(f_data)[i];
  //   printf("\n%04ld: %03i %c", i, d, d);
  // }
  for (usize i = 30; i != 0; i--) {
    char d = get_file_data(f_data)[get_file_size(f_data) - i];
    // if (d <= 32 && d > 0) d = '*';
    // if (d == 0) d = '$';
    printf("\n%02ld: %03d %c", i, d, d);
  }
  printf("\n-------------");
  free(pdf_version);
  return true;
}
