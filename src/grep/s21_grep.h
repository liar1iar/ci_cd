#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>

#define MAXPATTERNS 20
#define MAXFILES 20

typedef struct {
  int e, i, v, c, n, l, o, f, h, s;
  char patterns[BUFSIZ][MAXPATTERNS];
  char files[BUFSIZ][MAXFILES];
  int fileCount;
  int errorFlag;
} Flags;

Flags readFlags(int, char **);
Flags initFlags(Flags, char);
void fileProcess(Flags);
void stringProcess(FILE *, Flags, char *);
int regexAnalysis(Flags, char *);
void strPrint(int, Flags, char *, char *);
void agrPrint(int, char *, Flags);
