#include <stdio.h>

 

int main() {

    int rows, i, j, space, totalRows;


    printf("Enter the total number of rows for the diamond: ");

    scanf("%d", &totalRows);

   
    rows = (totalRows + 1) / 2;

    space = rows - 1;

    for (i = 1; i <= rows; i++) {

        
        for (j = 1; j <= space; j++) {

            printf(" ");

        }

       
        for (j = 1; j <= i; j++) {

            printf("* ");

        }

        printf("\n");

        space--; 
    }

 

   
    if (totalRows % 2 == 0) {
        rows= totalRows / 2+1;5
        space = 0; 
    } else {

        space = 1; 
    }
 

    for (i = rows - 1; i >= 1; i--) {

        

        for (j = 1; j <= space; j++) {

            printf(" ");

        }

       
        for (j = 1; j <= i; j++) {

            printf("* ");

        }

        printf("\n");

        space++; 

    }

 

    return 0;

}
