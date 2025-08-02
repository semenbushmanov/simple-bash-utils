#include "grep.h"

int main(int argc, char *argv[]) {
  Option grep_option = {0};

  int error_status = 0;
  error_status = parse_options(argc, argv, &grep_option, error_status);
  error_status = grep(&grep_option, error_status);

  return error_status;
}

int parse_options(int argc, char *argv[], Option *grep_option,
                  int error_status) {
  int option;

  while ((option = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (option) {
      case 'e':
        grep_option->regexp = 1;
        error_status = add_pattern(grep_option, optarg, error_status);
        break;
      case 'i':
        grep_option->ignore_case = 1;
        break;
      case 'v':
        grep_option->invert_match = 1;
        break;
      case 'c':
        grep_option->count = 1;
        break;
      case 'l':
        grep_option->files_with_matches = 1;
        break;
      case 'n':
        grep_option->line_number = 1;
        break;
      case 'h':
        grep_option->no_filename = 1;
        break;
      case 's':
        grep_option->no_messages = 1;
        break;
      case 'f':
        grep_option->file = 1;
        error_status = add_pattern_file(grep_option, optarg, error_status);
        break;
      case 'o':
        grep_option->only_matching = 1;
        break;
      default:
        fprintf(stderr, "grep: %d: invalid option\n", option);
        error_status = 1;
    }
  }

  for (int i = optind; i < argc; i++) {
    if (strlen(argv[i]) > MAX_LINE_SIZE) {
      fprintf(stderr, "grep: argument is too long\n");
      error_status = 1;
    } else {
      if (grep_option->patterns_number == 0) {
        strcpy(grep_option->patterns[grep_option->patterns_number], argv[i]);
        grep_option->patterns_number++;
      } else {
        strcpy(grep_option->files[grep_option->files_number], argv[i]);
        grep_option->files_number++;
      }
    }
  }

  if (grep_option->file) {
    error_status = add_patterns_from_files(grep_option, error_status);
  }

  return error_status;
}

int add_pattern(Option *grep_option, char *optarg, int error_status) {
  if (strlen(optarg) > MAX_LINE_SIZE) {
    fprintf(stderr, "grep: pattern is too long\n");
    error_status = 1;
  } else {
    if (grep_option->patterns_number < MAX_NUMBER) {
      strcpy(grep_option->patterns[grep_option->patterns_number], optarg);
      grep_option->patterns_number++;
    }
  }

  return error_status;
}

int add_pattern_file(Option *grep_option, char *optarg, int error_status) {
  if (strlen(optarg) > MAX_LINE_SIZE) {
    fprintf(stderr, "grep: file name is too long\n");
    error_status = 1;
  } else {
    if (grep_option->pattern_files_number < MAX_NUMBER) {
      strcpy(grep_option->pattern_files[grep_option->pattern_files_number],
             optarg);
      grep_option->pattern_files_number++;
    }
  }

  return error_status;
}

int add_patterns_from_files(Option *grep_option, int error_status) {
  char pattern_line[MAX_LINE_SIZE];

  for (int i = 0; i < grep_option->pattern_files_number; i++) {
    FILE *pattern_file = fopen(grep_option->pattern_files[i], "r");

    if (pattern_file) {
      while (fgets(pattern_line, MAX_LINE_SIZE, pattern_file) &&
             (grep_option->patterns_number < MAX_NUMBER)) {
        char *final_character = pattern_line + strlen(pattern_line) - 1;

        if (*final_character == '\n') *final_character = '\0';

        strcpy(grep_option->patterns[grep_option->patterns_number],
               pattern_line);
        grep_option->patterns_number++;
      }

      fclose(pattern_file);
    } else {
      fprintf(stderr, "grep: %s: There is no such file\n",
              grep_option->pattern_files[i]);
      error_status = 1;
    }
  }

  return error_status;
}

int grep(Option *grep_option, int error_status) {
  for (int i = 0; i < grep_option->files_number; i++) {
    FILE *file = fopen(grep_option->files[i], "r");

    if (file) {
      char line[MAX_LINE_SIZE];
      int line_number = 1;

      while (fgets(line, MAX_LINE_SIZE, file)) {
        error_status =
            print_result(grep_option, line, i, line_number, error_status);
        line_number++;
      }

      fclose(file);
    } else {
      if (!grep_option->no_messages) {
        fprintf(stderr, "grep: %s: There is no such file\n",
                grep_option->files[i]);
      }

      error_status = 1;
    }
  }

  if (grep_option->files_with_matches) {
    for (int i = 0; i < grep_option->files_number; i++) {
      if (grep_option->found_matches[i]) printf("%s\n", grep_option->files[i]);
    }
  }

  if (!grep_option->files_with_matches && grep_option->count) {
    if (grep_option->files_number == 1) {
      printf("%d\n", grep_option->found_matches[0]);
    } else {
      for (int i = 0; i < grep_option->files_number; i++) {
        printf("%s:%d\n", grep_option->files[i], grep_option->found_matches[i]);
      }
    }
  }

  return error_status;
}

int print_result(Option *grep_option, char *line, int file_index,
                 int line_number, int error_status) {
  regex_t regex;
  int match_in_line = 0;

  for (int i = 0; i < grep_option->patterns_number; i++) {
    int regex_result =
        regcomp(&regex, grep_option->patterns[i],
                grep_option->ignore_case ? REG_ICASE : REG_EXTENDED);

    if (regex_result == 0) {
      regex_result = regexec(&regex, line, 0, NULL, 0);
    } else {
      fprintf(stderr, "Regex error");
      error_status = 1;
    }

    if (regex_result == grep_option->invert_match) match_in_line = 1;
  }

  if (match_in_line) grep_option->found_matches[file_index]++;

  if (match_in_line && !grep_option->count &&
      !grep_option->files_with_matches) {
    if (grep_option->only_matching) {
      print_only_matching(&regex, grep_option, line, file_index, line_number);
    } else {
      if (grep_option->files_number > 1 && !grep_option->no_filename)
        printf("%s:", grep_option->files[file_index]);
      if (grep_option->line_number) printf("%d:", line_number);

      printf("%s", line);
    }
  }

  regfree(&regex);

  return error_status;
}

void print_only_matching(regex_t *regex, Option *grep_option, char *line,
                         int file_index, int line_number) {
  if (!grep_option->invert_match) {
    while (!regexec(regex, line, 0, NULL, 0)) {
      char line_copy[MAX_LINE_SIZE];
      strcpy(line_copy, line);
      int start_match_position = 0;
      int end_match_position = strlen(line_copy);

      while (!regexec(regex, line_copy + start_match_position, 0, NULL, 0))
        start_match_position++;

      start_match_position--;

      while (!regexec(regex, line_copy + start_match_position, 0, NULL, 0)) {
        end_match_position--;
        line_copy[end_match_position] = 0;
      }

      line_copy[end_match_position] = line[end_match_position];
      end_match_position++;

      if (grep_option->files_number > 1 && !grep_option->no_filename)
        printf("%s:", grep_option->files[file_index]);
      if (grep_option->line_number) printf("%d:", line_number);

      printf("%s\n", line_copy + start_match_position);

      int substring_length = end_match_position - start_match_position + 1;

      for (int i = 0; i < substring_length; i++) {
        line[start_match_position++] = line[end_match_position++];
      }
    }
  }
}
