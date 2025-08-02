#include "cat.h"

int main(int argc, char *argv[]) {
  Option cat_option = {0};

  int error_status = 0;
  error_status = option_handler(argc, argv, &cat_option);

  if (!error_status) {
    for (int i = 1; i < argc; i++) {
      if (argv[i][0] != '-') {
        FILE *file;
        file = fopen(argv[i], "r");

        if (file == NULL) {
          printf("cat: %s: There is no such file \n", argv[i]);
          error_status = 1;
        } else {
          cat_file(file, &cat_option);
          fclose(file);
        }
      }
    }
  }

  return error_status;
}

void cat_file(FILE *file, Option *cat_option) {
  char character;
  int new_line_counter = 1;
  int line_number = 1;

  while ((character = getc(file)) != EOF) {
    if (cat_option->squeeze_blank) {
      if (cat_option->number_nonblank) {
        if ((character == '\n' && new_line_counter < 2) || character != '\n') {
          line_number = number_nonblank(new_line_counter, line_number,
                                        character, cat_option);
        }
      } else if (cat_option->number_lines) {
        if ((character == '\n' && new_line_counter < 2) || character != '\n') {
          line_number = number_lines(new_line_counter, line_number, character,
                                     cat_option);
        }
      } else {
        if ((character == '\n' && new_line_counter < 2) || character != '\n') {
          print_character(character, cat_option);
        }
      }
    } else if (cat_option->number_nonblank) {
      line_number =
          number_nonblank(new_line_counter, line_number, character, cat_option);
    } else if (cat_option->number_lines) {
      line_number =
          number_lines(new_line_counter, line_number, character, cat_option);
    } else {
      print_character(character, cat_option);
    }

    new_line_counter = update_new_line_counter(new_line_counter, character);
  }
}

int parse_long_option(char *argv[], Option *cat_option, int error_status,
                      int i) {
  if (strcmp(argv[i], "--number-nonblank") == 0) {
    cat_option->number_nonblank = 1;
  } else if (strcmp(argv[i], "--number") == 0) {
    cat_option->number_lines = 1;
  } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
    cat_option->squeeze_blank = 1;
  } else if (strcmp(argv[i], "--show-ends") == 0) {
    cat_option->show_ends = 1;
  } else if (strcmp(argv[i], "--show-tabs") == 0) {
    cat_option->show_tabs = 1;
  } else if (strcmp(argv[i], "--show-nonprinting") == 0) {
    cat_option->nonprinting = 1;
  } else {
    printf("cat: %s: invalid option \n", argv[i]);
    error_status = 1;
  }

  return error_status;
}

int parse_short_option(char *argv[], Option *cat_option, int error_status,
                       int i) {
  int j = 1;

  while (argv[i][j] != '\0' && error_status != 1) {
    switch (argv[i][j]) {
      case 'b':
        cat_option->number_nonblank = 1;
        break;
      case 'E':
        cat_option->show_ends = 1;
        break;
      case 'e':
        cat_option->show_ends = 1;
        cat_option->nonprinting = 1;
        break;
      case 'n':
        cat_option->number_lines = 1;
        break;
      case 's':
        cat_option->squeeze_blank = 1;
        break;
      case 'T':
        cat_option->show_tabs = 1;
        break;
      case 't':
        cat_option->show_tabs = 1;
        cat_option->nonprinting = 1;
        break;
      case 'v':
        cat_option->nonprinting = 1;
        break;
      default:
        printf("cat: %s: invalid option\n", argv[i]);
        error_status = 1;
    }

    j++;
  }

  return error_status;
}

int option_handler(int argc, char *argv[], Option *cat_option) {
  int error_status = 0;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (argv[i][1] == '-') {
        error_status = parse_long_option(argv, cat_option, error_status, i);
      } else {
        error_status = parse_short_option(argv, cat_option, error_status, i);
      }
    }
  }

  return error_status;
}

void print_character(unsigned char character, Option *cat_option) {
  if (character == '\n' && cat_option->show_ends) {
    printf("$\n");
  } else if (character == '\t' && cat_option->show_tabs) {
    printf("^I");
  } else if (character < 32 && character != '\t' && character != '\n' &&
             cat_option->nonprinting) {
    printf("^%c", character + 64);
  } else if (character > 127 && character < 160 && cat_option->nonprinting) {
    printf("M-^%c", character - 64);
  } else if (character == 127 && cat_option->nonprinting) {
    printf("^%c", character - 64);
  } else {
    printf("%c", character);
  }
}

int number_nonblank(int new_line_counter, int line_number, char character,
                    Option *cat_option) {
  if (new_line_counter > 0 && character != '\n') {
    printf("%6d\t", line_number);
    line_number++;
  }

  print_character(character, cat_option);

  return line_number;
}

int number_lines(int new_line_counter, int line_number, char character,
                 Option *cat_option) {
  if (new_line_counter > 0) {
    printf("%6d\t", line_number);
    line_number++;
  }

  print_character(character, cat_option);

  return line_number;
}

int update_new_line_counter(int new_line_counter, char character) {
  if (character == '\n') {
    new_line_counter++;
  } else {
    new_line_counter = 0;
  }

  return new_line_counter;
}
