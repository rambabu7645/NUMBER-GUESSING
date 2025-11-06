#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int maxNumber, attemptsAllowed, secret, guess;
    char playAgain = 'y';

    /* Seed random number generator */
    srand((unsigned) time(NULL));

    printf("=== Number Guessing Game ===\n");

    while (playAgain == 'y' || playAgain == 'Y') {
        /* Difficulty selection */
        printf("\nChoose difficulty:\n");
        printf("1. Easy   (1 - 20, 7 attempts)\n");
        printf("2. Medium (1 - 50, 6 attempts)\n");
        printf("3. Hard   (1 -100, 5 attempts)\n");
        printf("Enter choice (1-3): ");
        int choice;
        if (scanf("%d", &choice) != 1) {
            /* clear invalid input */
            while (getchar() != '\n');
            choice = 2; /* default to medium */
        }

        if (choice == 1) {
            maxNumber = 20; attemptsAllowed = 7;
        } else if (choice == 3) {
            maxNumber = 100; attemptsAllowed = 5;
        } else {
            maxNumber = 50; attemptsAllowed = 6;
        }

        /* generate secret */
        secret = (rand() % maxNumber) + 1;

        printf("\nI have chosen a number between 1 and %d.\n", maxNumber);
        printf("You have %d attempts to guess it. Good luck!\n", attemptsAllowed);

        int attempts = 0;
        int won = 0;
        while (attempts < attemptsAllowed) {
            attempts++;
            printf("\nAttempt %d: Enter your guess: ", attempts);
            if (scanf("%d", &guess) != 1) {
                /* invalid input handling */
                printf("Please enter a valid integer.\n");
                while (getchar() != '\n');
                attempts--; /* don't count invalid input as an attempt */
                continue;
            }

            if (guess == secret) {
                printf("Congratulations! You guessed it in %d attempt(s)!\n", attempts);
                won = 1;
                break;
            } else if (guess < secret) {
                printf("Too low!");
            } else {
                printf("Too high!");
            }

            /* give a small hint about closeness */
            int diff = abs(secret - guess);
            if (diff <= 2) printf(" You're very close!");
            else if (diff <= 5) printf(" You're close.");
            printf("\n");
        }

        if (!won) {
            printf("\nYou've used all attempts. The number was %d. Better luck next time!\n", secret);
        }

        /* play again prompt */
        printf("\nPlay again? (y/n): ");
        while (getchar() != '\n'); /* flush newline */
        playAgain = getchar();
        while (getchar() != '\n'); /* clear rest of line */
    }

    printf("\nThanks for playing! Goodbye.\n");
    return 0;
}
