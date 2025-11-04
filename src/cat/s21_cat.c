#include "s21_cat.h"

int main(int argc, char* argv[]) {
  // opterr = 0;

  Flags flags = {0};

  if (initFlags(argc, argv, &flags)) {
    processFiles(argc - optind, argv + optind, &flags);
  }
  return 0;
}

void printFile(FILE* file, const Flags* const flags) {
  char prev_symb = '\n';
  char curr_symb = fgetc(file);
  while (curr_symb != EOF) {
    printSymbol(curr_symb, prev_symb, flags);
    if (flags->s && prev_symb == '\n' && curr_symb == '\n') {
      sqzBlankStr(file);
    }
    prev_symb = curr_symb;
    curr_symb = fgetc(file);
  }

  // print_symbol(current_symb);
}

int setFlag(const char flag, Flags* flags) {
  int result = 1;

  switch (flag) {
    case 'b':
      flags->b = true;
      break;
    case 'e':
      flags->e = true;
      flags->v = true;
      break;
    case 'n':
      flags->n = true;
      break;
    case 's':
      flags->s = true;
      break;
    case 't':
      flags->t = true;
      flags->v = true;
      break;
    case 'v':
      flags->v = true;
      break;
    case '?':
      fprintf(stderr, "Invalid flag -- %c", optopt);
      result = 0;
      break;
  }

  return result;
}

int initFlags(int argc, char* const argv[], Flags* flags) {
  int lf_index = 0;
  int loopCntrl = 1;
  char current_flag = {'\0'};
  while ((current_flag = getopt_long(argc, argv, SHORT_FLAGS, LONG_FLAGS,
                                     &lf_index)) != -1) {
    if (!setFlag(current_flag, flags)) loopCntrl = 0;
  }
  if (flags->b) {
    flags->n = 0;
  }
  return loopCntrl;
}

void printSymbol(char curr_symb, char prev_symb,
                 const Flags* const
                     flags) {  // flagi b & n: obnulyat schetchikif cntFile > 1.

  int diff = 0;
  static int strCnt = 1;

  if (flags->t && curr_symb == '\t') {
    diff = '@';
    fputc('^', stdout);
  }
  if (flags->v && curr_symb != '\n' && curr_symb != '\t' &&
      !(isprint(curr_symb))) {
    if (curr_symb == 127)
      diff = -'@';
    else
      diff = '@';
    fputc('^', stdout);
  }
  if (flags->e && curr_symb == '\n') {
    fputc('$', stdout);
  }
  if (flags->b && curr_symb != '\n' && prev_symb == '\n') {
    fprintf(stdout, "%6d\t", strCnt++);
  }
  if (flags->n && prev_symb == '\n') {
    fprintf(stdout, "%6d\t", strCnt++);
  }

  fputc(curr_symb + diff, stdout);
}

void processFiles(int file_count, char* const file_path[],
                  const Flags* const flags) {
  FILE* current_file = NULL;

  if (!file_count) {
    current_file = stdin;
    printFile(current_file, flags);
  } else {
    while (file_count > 0) {
      current_file = fopen(*file_path, "r");
      if (current_file == NULL) {
        fprintf(stderr, "%s: No such file or directory\n", *file_path);
      } else {
        printFile(current_file, flags);
      }
      ++file_path;
      --file_count;
    }
  }
}

void sqzBlankStr(FILE* file) {
  char curr_symb = fgetc(file);
  while (curr_symb == '\n') {
    curr_symb = fgetc(file);
  }
  ungetc(curr_symb, file);
}