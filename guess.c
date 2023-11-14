#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int number, guess, attempts = 0;
    char choice;

    // Seed random number generator
    srand(time(0));

    // Generate a random number between 1 and 5000
    number = rand() % 5000 + 1;

    printf("Welcome to the Number Guessing Game!\n");
    printf("I have selected a number between 1 and 5000.\n");
    printf("Try to guess it!\n");

    do {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess < number) {
            printf("Higher!\n");
        } else if (guess > number) {
            printf("Lower!\n");
        } else {
            printf("Congratulations! You've guessed the number in %d attempts.\n", attempts);
            printf("the scoreboard is: %d percent\n ", 100 - attempts); // Sample scoring system

            printf("Do you want to play again? (Y/N): ");
            scanf(" %c", &choice); // Note the space before %c to consume any leftover newline

            if (choice == 'Y' || choice == 'y') {
                number = rand() % 5000 + 1;
                attempts = 0;
                printf("\nNew game! I have selected another number between 1 and 5000. Try to guess it!\n");
            } else {
                printf("Thanks for playing!\n");
                return 0;
            }
        }
    } while (1);

    return 0;
}
