#ifndef S21_CAT_H
#define S21_CAT_H

#include <ctype.h>
#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  bool b;
  bool e;
  bool n;
  bool s;
  bool t;
  bool v;
} Flags;

const char SHORT_FLAGS[] = "+beEnvstT";
const struct option LONG_FLAGS[] = {{"number-nonblank", 0, NULL, 'b'},
                                    {"number", 0, NULL, 'n'},
                                    {"squezy-blanc", 0, NULL, 's'},
                                    {NULL, 0, NULL, 0}};

void printSymbol(char curr_symb, char prev_symb, const Flags* const flags);
void printFile(FILE* file, const Flags* const flags);
void sqzBlankStr(FILE* file);
void processFiles(int file_count, char* const file_path[],
                  const Flags* const flags);
int initFlags(int, char* const[], Flags*);
int setFlag(const char flag, Flags* flags);

#endif