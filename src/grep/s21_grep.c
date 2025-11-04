#include "s21_grep.h"

int main(int argc, char **argv) {
  Flags flags = readFlags(argc, argv);

  if (!flags.errorFlag) {
    fileProcess(flags);
  }

  return 0;
}

Flags initFlags(Flags a, char c) {
  Flags temp = a;
  switch (c) {
    case 'i':
      temp.i = 1;
      break;
    case 'h':
      temp.h = 1;
      break;
    case 'f':
      temp.f = 1;
      break;
    case 'o':
      temp.o = 1;
      break;
    case 'e':
      temp.e++;
      if (strlen(optarg) < BUFSIZ && (temp.e <= 20))
        strcpy(temp.patterns[temp.e - 1], optarg);
      break;
    case 'v':
      temp.v = 1;
      break;
    case 'c':
      temp.c = 1;
      break;
    case 'l':
      temp.l = 1;
      break;
    case 'n':
      temp.n = 1;
      break;
    case 's':
      temp.s = 1;
      break;
    case '?':
      temp.errorFlag = 1;
      break;
  }
  return temp;
}

Flags readFlags(int args, char **argvec) {
  Flags temp = {0};

  if (args >= 2) {
    int ch = 0;
    while ((ch = getopt_long(args, argvec, "e:ivnclof:hs", NULL, NULL)) != -1) {
      temp = initFlags(temp, ch);
    }
    if (!temp.errorFlag) {
      if (!temp.e) {
        strcpy(temp.patterns[temp.e], *(argvec + optind));
        optind++;
        temp.e++;
      }
      temp.fileCount = args - optind;
      for (int i = optind; i < args; i++) {
        if (i > MAXFILES || strlen(argvec[i]) >= BUFSIZ) {
          fprintf(stderr, "too much files\n");
          temp.errorFlag = 1;
        } else
          strcpy(temp.files[i - optind], argvec[i]);
      }
    }
  } else {
    fprintf(stderr, "usage: s21_grep [-opts...][patterns...][files...]\n");
    temp.errorFlag = 1;
  }
  return temp;
}

void fileProcess(Flags flags) {
  FILE *fptr = NULL;
  char fileName[BUFSIZ] = {'\0'};

  if (!flags.fileCount) {
    fptr = stdin;
    stringProcess(fptr, flags, fileName);
  }

  else {
    for (int i = 0; i < flags.fileCount; i++) {
      strcpy(fileName, flags.files[i]);
      if ((fptr = fopen(flags.files[i], "r")) == NULL) {
        if (!flags.s)
          fprintf(stderr, "%s: no such file or directory\n", fileName);
      } else
        stringProcess(fptr, flags, fileName);
    }
  }
}

void stringProcess(FILE *fptr, Flags flags, char *fileName) {
  char buf[BUFSIZ] = {'\0'};
  int lineNum = 0;
  int match = 0;
  int nomatchCntrl = 0;
  size_t strsize = 0;

  while (fgets(buf, sizeof(buf), fptr)) {
    strsize = strlen(buf);
    lineNum++;
    if (buf[strsize - 1] == '\n') buf[strsize - 1] = '\0';
    if (!flags.v) {
      if (!regexAnalysis(flags, buf)) {
        strPrint(lineNum, flags, fileName, buf);
        match++;
      }
    } else {
      if ((nomatchCntrl = regexAnalysis(flags, buf)) && nomatchCntrl != -999) {
        strPrint(lineNum, flags, fileName, buf);
        match++;
      }
    }
  }

  if (flags.c || flags.l) agrPrint(match, fileName, flags);
}

int regexAnalysis(Flags flags, char *buf) {
  int result = -999;
  int loopCntrl = 1;
  regex_t regex;

  for (int i = 0; loopCntrl && i < flags.e; i++) {
    result = regcomp(&regex, flags.patterns[i],
                     (flags.i) ? REG_ICASE : REG_EXTENDED);
    if (result) {
      result = -999;
      fprintf(stderr, "couldn't compile it lol\n");
      loopCntrl = 0;
    } else {
      result = regexec(&regex, buf, 0, NULL, 0);
      if (!result) loopCntrl = 0;

      regfree(&regex);
    }
  }

  return result;
}

void strPrint(int lineNum, Flags flags, char *fileName,
              char *buf) {  // flagi l & c v kombinacii

  if (!flags.c && !flags.l) {
    if (flags.fileCount > 1 && !flags.h) fprintf(stdout, "%s:", fileName);
    if (flags.n) fprintf(stdout, "%d:", lineNum);
    fprintf(stdout, "%s\n", buf);
  }
}

void agrPrint(int nmatches, char *fileName, Flags flags) {
  if (flags.l) {
    if (nmatches > 0) fprintf(stdout, "%s\n", fileName);
  } else {
    if (flags.fileCount > 1 && !flags.h) fprintf(stdout, "%s:", fileName);
    if (flags.c) fprintf(stdout, "%d\n", nmatches);
  }
}