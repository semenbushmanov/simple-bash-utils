#ifndef GREP_H
#define GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>

#define MAX_LINE_SIZE 4096
#define MAX_NUMBER 32

typedef struct Option {
  char files[MAX_NUMBER][MAX_LINE_SIZE];
  char patterns[MAX_NUMBER][MAX_LINE_SIZE];
  char pattern_files[MAX_NUMBER][MAX_LINE_SIZE];
  int found_matches[MAX_NUMBER];
  int files_number;
  int patterns_number;
  int pattern_files_number;
  int regexp;
  int ignore_case;
  int invert_match;
  int count;
  int files_with_matches;
  int line_number;
  int no_filename;
  int no_messages;
  int file;
  int only_matching;
} Option;

int add_pattern(Option *grep_option, char *optarg, int error_status);
int add_pattern_file(Option *grep_option, char *optarg, int error_status);
int add_patterns_from_files(Option *grep_option, int error_status);
int parse_options(int argc, char *argv[], Option *grep_option,
                  int error_status);
int grep(Option *grep_option, int error_status);
int print_result(Option *grep_option, char *line, int file_index,
                 int line_number, int error_status);
void print_only_matching(regex_t *regex, Option *grep_option, char *line,
                         int file_index, int line_number);

#endif
