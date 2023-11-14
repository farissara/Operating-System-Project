#include <stdio.h>

int main() {
    FILE *fptr;
    char myString[100];

    // Attempt to open the file for reading to display its contents
    fptr = fopen("Project1.txt", "r");
    if (fptr != NULL) {
        while (fgets(myString, 100, fptr)) {
            printf("%s", myString);
        }
        fclose(fptr);
    } else {
        printf("The file does not exist or cannot be opened for reading.\n");
    }

    // Now, open the file for appending
    fptr = fopen("Project1.txt", "a");
    if (fptr != NULL) {
        fprintf(fptr, "This is the project of faris\n");
        fclose(fptr);
    } else {
        printf("The file cannot be opened for writing.\n");
    }

    return 0;
}
