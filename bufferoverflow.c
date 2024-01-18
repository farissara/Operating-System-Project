#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
  char source[5];
  char canary[8];
}Overflow;

int fileExists(const char *filename) {
    FILE *file;
    if ((file = fopen(filename, "r"))) {
        fclose(file);
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    FILE *sourceFile, *destFile;
    char ch, response;
    int verbose = 0, interactive = 0, noclobber = 0;
    Overflow overflow;
    strcpy(overflow.canary, "CANARY");
    // Parse command line arguments for flags
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "-i") == 0) {
            interactive = 1;
        } else if (strcmp(argv[i], "-n") == 0) {
            noclobber = 1;
        }
    }

    // Check for proper usage
    if (argc < 3) {
        printf("Usage: %s [-v] [-i] [-n] <source> <destination>\n", argv[0]);
        return 1;
    }
    strcpy(overflow.source, argv[1]);
    if(strcmp(overflow.canary, "CANARY") !=0){
      printf("Buffer: %s\n",overflow.canary);
      printf("Overflow detected\n");
      return 0;
    }
    // Open source file
    sourceFile = fopen(overflow.source, "r");
    if (sourceFile == NULL) {
        perror("Error opening source file");
        return 1;
    }

    if (interactive && fileExists(argv[argc - 1])) {
        printf("cp: overwrite '%s'? ", argv[argc - 1]);
        scanf(" %c", &response);
        if (response != 'y' && response != 'Y') {
            fclose(sourceFile);
            return 0;
        }
    }

    if (noclobber && fileExists(argv[argc - 1])) {
        printf("cp: '%s' not overwritten\n", argv[argc - 1]);
        fclose(sourceFile);
        return 0;
    }

    // Open destination file
    destFile = fopen(argv[argc - 1], "w");
    if (destFile == NULL) {
        perror("Error opening destination file");
        fclose(sourceFile);
        return 1;
    }

    // Copy content from source to destination
    while ((ch = fgetc(sourceFile)) != EOF) {
        fputc(ch, destFile);
    }

    // Close files
    fclose(sourceFile);
    fclose(destFile);

    if (verbose) {
        printf("'%s' -> '%s'\n", argv[argc - 2], argv[argc - 1]);
    }

    return 0;
}

