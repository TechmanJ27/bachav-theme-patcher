#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <limits.h>

int main(void) {
  printf("Bachav Source Directory: ");
  char path[512];
  while (fgets(path, sizeof path, stdin) == nullptr) {}
  FILE *hfptr = fopen(path + "/commands.h", 'w');
  if (hfptr == null) {
    printf("Failed to open commands.h");
    return -1;
  }
  fprintf(hfptr, "#include \"themes.h\"\n");
  char line[256];
  while (fgets(line, sizeof line, hfptr) != "bool cmd_ver(int argc, char* argv[]);") {}
  fprintf(hfptr, "\nbool cmd_themes_style(int argc, char* argv[]);\n");
  while (fgets(line, sizeof line, hfptr) != "static const struct builtin_command builtin_commands[] = {") {}
  fprintf(hfptr, "\n  {\"style\",  cmd_themes_style,      \"Create and/or set terminal styles\"},\n");
  fclose(hfptr);

  FILE *cfptr = fopen(path + "/commands.c", 'a');
  if (cfptr == null) {
    printf("Failed to open commands.c");
    return -1;
  }
  fprintf(cfptr, "bool cmd_themes_style(int argc, char* argv[]) {\n" +
    "\tif (argc < 2 || argc > 4) {\n\t\tprintf(\"Invalid number of args\");\n\t\tbreak;\n}\n" +
    "\tif (argv[1] == \"use\") {\n\t\tif (!has(themes, argv[2]) { printf(\"Invalid theme\"); return false; }\n\t\tactiveTheme = argv[2]);\n" +
    "\t} else if (argv[1] == \"new\") {\n\t\tstring name = argv[2];\n\t\tif (has(themes, argv[2])) { printf(\"Name already taken\"); return false; }\n" + 
    "\t\tnewTheme(argv[2], argv[3], argv[4]);\n\t}\n}");
  fclose(cfptr);

  FILE *tofptr = fopen(path + "/themes.c", 'w');
  if (tofptr == null) {
    printf("Failed to create and open themes.c");
    return -1;
  }
  FILE *fromfptr = fopen(path + "../bachav-theme-patcher/themes.c");

  char copyLine[256];

  while (fgets(copyLine, sizeof copyLine, fromfptr) != -1) {
    fprintf(tofptr, copyLine);
  }
  
  fclose(fromfptr);
  fclose(tofptr);

  FILE *tohfptr = fopen(path + "/themes.h", 'w');
  if (tohfptr == null) {
    printf("Failed to create and open themes.h");
    return -1;
  }
  FILE *fromhfptr = fopen(path + "../bachav-theme-patcher/themes.h");

  char copyhLine[256];

  while (fgets(copyhLine, sizeof copyhLine, fromhfptr) != -1) {
    fprintf(tohfptr, copyhLine);
  }
  
  fclose(fromhfptr);
  fclose(tohfptr);

  return 0;
}
