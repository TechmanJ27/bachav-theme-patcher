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
  FILE *fptr = fopen(path + "/commands.h", 'w');
  if (fptr == null) {
    printf("Failed to open commands.h");
    return -1;
  }
  char line[256];
  while (fgets(line, sizeof line, fptr) != "bool cmd_ver(int argc, char* argv[]);") {}
  fprintf(fptr, "\nbool cmd_themes_style(int argc, char* argv[]);\n");
  while (fgets(line, sizeof line, fptr) != "static const struct builtin_command builtin_commands[] = {") {}
  fprintf(fptr, "\n  {\"style\",  cmd_themes_style,      \"Create and/or set terminal styles\"},\n");

  FILE *fptr = fopen(path + "/commands.c", 'a');
  if (fptr == null) {
    printf("Failed to open commands.c");
    return -1;
  }
  fprintf(fptr, "bool cmd_themes_style(int argc, char* argv[]) {\n" +
    "\tif (argc < 2 || argc > 4) {\n\t\tprintf(\"Invalid number of args\");\n\t\tbreak;\n}\n" +
    "\tif (argv[1] == \"use\") {\n\t\tif (!has(themes, argv[2]) { printf(\"Invalid theme\"); return false; }\n\t\tactiveTheme = argv[2]);\n" +
    "\t} else if (argv[1] == \"new\") {\n\t\tstring name = argv[2];\n\t\tif (has(themes, argv[2]) { printf(\"Name already taken\"); return false; }\n" + 
    "\t\t
  
  
  return 0;
}
