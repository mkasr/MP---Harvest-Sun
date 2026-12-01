#include <stdio.h>
#include <stdlib.h>

void options(int *day, int *gold, int *energy, int *hunger, int *gameLoop,
             int *plots, int *tilledPlots, int *tomatoes, int *corn, int *strwbrys);

void goHome(int *day, int *gold, int *energy, int *hunger, int *gameLoop) {
    if (*gold >= 10) {
        *energy = 30;
        *gold -= 10;
        *day += 1;
        system("cls");
        printf("\nYou went home and rested! (-10 Gold, Energy restored to 30)\n");
    } else {
        *hunger -= 1;
        *day += 1;
        printf("\nNot enough gold for a full rest! Hunger decreased by 1.\n");
    }
}

void goFarm(int *day, int *gold, int *energy, int *hunger,
            int *plots, int *tilledPlots, int *tomatoes, int *corn, int *strwbrys) {
    int action = 0;

    while (action != 7 && *energy > 0) {
        printf("\nYou went to the Farm!\n"
               "Available Plots: %d | Tilled Plots: %d | Energy: %d\n"
               "Crops -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n",
               *plots, *tilledPlots, *energy, *tomatoes, *corn, *strwbrys);

        printf("[1] Till plots\n"
               "[2] Sow Seeds\n"
               "[3] Water Crops\n"
               "[4] Harvest Crops\n"
               "[5] Buy Seeds\n"
               "[6] Sell Crops\n"
               "[7] Leave Farm\n"
               "Choose action: ");

        if (scanf(" %d", &action) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (action) {
            case 1:
                if (*plots > 0 && *energy >= 2) {
                    *plots -= 1;
                    *tilledPlots += 1;
                    *energy -= 2;
                    printf("You tilled 1 plot.\n");
                } else {
                    printf("Not enough available plots or energy.\n");
                }
                break;
            case 2:
                printf("Sow Seeds action selected.\n");
                break;
            case 3:
                printf("Water Crops action selected.\n");
                break;
            case 4:
                printf("Harvest Crops action selected.\n");
                break;
            case 5:
                printf("Buy Seeds action selected.\n");
                break;
            case 6:
                printf("Sell Crops action selected.\n");
                break;
            case 7:
                printf("Leaving the farm...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    if (*energy <= 0) {
        printf("You ran out of energy and headed back!\n");
    }
}

void goShop(int *gold) {
    printf("\nYou went Shopping! (Current Gold: %d)\n", *gold);
}

void quit(int *gameLoop) {
    *gameLoop = 0;
    printf("\nExiting Game!\n");
}

void options(int *day, int *gold, int *energy, int *hunger, int *gameLoop,
             int *plots, int *tilledPlots, int *tomatoes, int *corn, int *strwbrys) {
    int choice;

    printf("\nWhat would you like to do?\n"
           "[1] Go Home\n"
           "[2] Go to the Farm\n"
           "[3] Go to the Shop\n"
           "[0] Quit\n\n");

    if (scanf(" %d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid input. Please enter a number.\n");
        return;
    }

    switch (choice) {
        case 1:
            goHome(day, gold, energy, hunger, gameLoop);
            break;
        case 2:
            goFarm(day, gold, energy, hunger, plots, tilledPlots, tomatoes, corn, strwbrys);
            break;
        case 3:
            goShop(gold);
            break;
        case 0:
            quit(gameLoop);
            break;
        default:
            printf("Invalid choice. Please pick from the menu.\n");
            break;
    }
}

void gameStart(int *day, int *gold, int *energy, int *hunger) {
    *day = 1;
    *gold = 50;
    *energy = 30;
    *hunger = 3;

    printf("Welcome to Harvest Sun!\n\n"
           "You arrive in town bright-eyed and ready for a fresh start, "
           "having already eaten a hearty breakfast to power you through your first morning.\n\n");
}

int main() {
    // Player stats
    int day = 1, gold = 50, energy = 30, hunger = 3;

    // Game stats
    int gameLoop = 1;

    // Farm stats
    int plots = 30;
    int tilledPlots = 0;
    int tomatoes = 0;
    int corn = 0;
    int strwbrys = 0;

    gameStart(&day, &gold, &energy, &hunger);

    while (gameLoop == 1) {
        if (hunger <= 0) {
            gameLoop = 0;
            break;
        }

        printf("\n--- Main Status ---\nDay: %d | Gold: %d | Energy: %d | Hunger: %d/3\n",
               day, gold, energy, hunger);
        options(&day, &gold, &energy, &hunger, &gameLoop,
                &plots, &tilledPlots, &tomatoes, &corn, &strwbrys);
    }

    if (hunger <= 0) {
        printf("\nGame over! You fainted from hunger!\n");
    }

    return 0;
}