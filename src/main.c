#include "pdf.h"

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <file_name>\n", argv[0]);
    return 0;
  }
  file_data *f_data = readfile(argv[1]);
  if (get_file_data(f_data) == NULL)
    return 1;
  if (get_file_size(f_data) == 0) {
      err_msg("File doesnot have any data to be read...\n");
      destroy_file_data(f_data);
      return 0;
  }
  message("File Size: %ld\n", get_file_size(f_data));
  if (!is_pdf_file_format(f_data)) {
      err_msg("Pdf File Format Not valid...\n");
      return 1;
  }
  destroy_file_data(f_data);
  return 0;
}
