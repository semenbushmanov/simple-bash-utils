#ifndef CAT_H
#define CAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Option {
  int number_nonblank;
  int show_ends;
  int number_lines;
  int squeeze_blank;
  int show_tabs;
  int nonprinting;
} Option;

void cat_file(FILE *file, Option *cat_option);
int parse_long_option(char *argv[], Option *cat_option, int error_status,
                      int i);
int parse_short_option(char *argv[], Option *cat_option, int error_status,
                       int i);
int option_handler(int argc, char *argv[], Option *cat_option);
void print_character(unsigned char character, Option *cat_option);
int number_nonblank(int new_line_counter, int line_number, char character,
                    Option *cat_option);
int number_lines(int new_line_counter, int line_number, char character,
                 Option *cat_option);
int update_new_line_counter(int new_line_counter, char character);

#endif
