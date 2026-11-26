#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

typedef uint8_t u8;
typedef size_t usize;

typedef struct file_data file_data;

#define message(...) printf("\033[33mINFO\033[0m: " __VA_ARGS__)
#define err_msg(...) fprintf(stderr, "\033[31mERR\033[0m: " __VA_ARGS__)

file_data *readfile(const char *);
usize get_file_size(const file_data* restrict);
const u8* get_file_data(const file_data* restrict);
void destroy_file_data(file_data* restrict);

bool is_pdf_file_format(file_data *restrict);
