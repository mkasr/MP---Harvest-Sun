#include <stdio.h>
#include <stdlib.h>

void options(int *day, int *gold, int *energy, int *hunger, int *gameLoop,
             int *plots, int *tilledPlots,
             int *sd_Tmatoes, int *sd_Corn, int *sd_Strwbrys,
             int *plot_Tmatoes, int *plot_Corn, int *plot_Strwbrys,
             int *tmatoes, int *corn, int *strwbrys);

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
            int *plots, int *tilledPlots,
            int *sd_Tmatoes, int *sd_Corn, int *sd_Strwbrys,
            int *plot_Tmatoes, int *plot_Corn, int *plot_Strwbrys,
            int *tmatoes, int *corn, int *strwbrys) {
    int action = 0;
	
    while (action != 5 && *energy > 0) {
		system("cls");
        printf("\nYou went to the Farm!\n"
               "Available Plots: %d | Tilled Plots: %d | Energy: %d\n"
               "Crops -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n",
               *plots, *tilledPlots, *energy, *tmatoes, *corn, *strwbrys);

        printf("[1] Till plots\n"
               "[2] Sow Seeds\n"
               "[3] Water Crops\n"
               "[4] Harvest Crops\n"
               "[5] Leave Farm\n"
               "Choose action: ");

        if (scanf(" %d", &action) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (action) {
            case 1: {
                int plotsTill;
                printf("How many plots would you like to till? ");
                if (scanf("%d", &plotsTill) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input.\n");
                    break;
                }
                if (plotsTill > 0 && *plots >= plotsTill && *energy >= plotsTill) {
                    *plots -= plotsTill;
                    *tilledPlots += plotsTill;
                    *energy -= plotsTill;
                    system("cls");
                    printf("You tilled %d plots.\n", plotsTill);
                } else {
                    system("cls");
                    printf("Not enough available plots or energy.\n");
                }
                break;
            }
            case 2: {
                int sowSeeds;
            }
            case 3:
                printf("Water Crops action selected.\n");
                break;
            case 4:
                printf("Harvest Crops action selected.\n");
                break;
            case 5:
				system("cls");
                printf("You left the farm!\n");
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

void goShop(int *gold,
            int *sd_Tmatoes, int *sd_Corn, int *sd_Strwbrys,
            int *tmatoes, int *corn, int *strwbrys) {
	int choice = 0;
	
	system("cls");
	while(choice != 3){
		printf("\nYou're in the Shop! (Current Gold: %d)\n", *gold);
		printf("Seed Bags           -> Tomatoes: %d | Corn: %d | Strawberries: %d\n",
			   *sd_Tmatoes, *sd_Corn, *sd_Strwbrys);
		printf("Harvested Crops     -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n\n",
			   *tmatoes, *corn, *strwbrys);
		printf("What would you like to do?\n"
			   "[1] Buy Seeds\n"
			   "[2] Sell Seeds\n"
			   "[3] Leave Shop \n"
			   "Choose action: ");
		scanf("%d", &choice);
		
		
		switch (choice){
			case 1: //Buying Option
				int buyQuant = 0; //amount of bag of seeds to be bought
				int buyChoice = 0;
				while(buyChoice != 4){
					printf("\nYou're in the Shop! (Current Gold: %d)\n", *gold);
					printf("Seed Bags           -> Tomatoes: %d | Corn: %d | Strawberries: %d\n",
					*sd_Tmatoes, *sd_Corn, *sd_Strwbrys);
					printf("Harvested Crops     -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n",
					*tmatoes, *corn, *strwbrys);
					
					printf("What bag of seeds would you like to buy?\n"
						   "[1] Tomato (3 gold per bag)\n"
						   "[2] Corn (5 gold per bag)\n"
						   "[3] Strawberry (7 gold per bag)\n"
						   "[4] (Exit)\n");
					scanf("%d", &buyChoice);
					
					switch(buyChoice){
						case 1: // Buying Tomatoes
							printf("How many bags of tomato seeds would you like to buy?: ");
							scanf("%d", &buyQuant);
							
							if (buyQuant*3 <= *gold){
								*gold -= buyQuant*3;
								*sd_Tmatoes += buyQuant;
								system("cls");
								printf("[-%d] gold | You have bought %d bags of tomato seeds.\n\n", *gold, buyQuant); 
							}
							else{
								system("cls");
								printf("Insufficient amount of gold!\n\n");
							}
							break;
							
						case 2: // Buying Corn
							printf("How many bags of corn seeds would you like to buy?: ");
							scanf("%d", &buyQuant);
							
							if (buyQuant*5 <= *gold){
								*gold -= buyQuant*5;
								*sd_Corn += buyQuant;
								system("cls");		
								printf("[-%d] gold | You have bought %d bags of corn seeds.\n\n", *gold, buyQuant);
							}
							else{
								system("cls");
								printf("Insufficient amount of gold!");
							}
							break;
							
						case 3: // Buying Strawberries
							printf("How many bags of strawberry seeds would you like to buy?: ");
							scanf("%d", &buyQuant);
							
							if (buyQuant*7 <= *gold){
								*gold -= buyQuant*7;
								*sd_Corn += buyQuant;
								system("cls");
								printf("[-%d] gold | You have bought %d bags of strawberry seeds.\n\n", *gold, buyQuant);
							}
							else{
								system("cls");
								printf("Insufficient amount of gold!");
							}
							break;
							
						default:
							printf("Invalid option!");
							break;
					}
				}
				break;
			case 2: // Selling Option
				break;
			case 3: // Leaving Shop and Returning to Menu
				break;
			default:
				printf("Invalid option chosen!\n");
				break;
		}
	}
}
	
void quit(int *gameLoop) {
    *gameLoop = 0;
    printf("\nExiting Game!\n");
}

void options(int *day, int *gold, int *energy, int *hunger, int *gameLoop,
             int *plots, int *tilledPlots,
             int *sd_Tmatoes, int *sd_Corn, int *sd_Strwbrys,
             int *plot_Tmatoes, int *plot_Corn, int *plot_Strwbrys,
             int *tmatoes, int *corn, int *strwbrys) {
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
            goFarm(day, gold, energy, hunger, plots, tilledPlots,
                   sd_Tmatoes, sd_Corn, sd_Strwbrys,
                   plot_Tmatoes, plot_Corn, plot_Strwbrys,
                   tmatoes, corn, strwbrys);
            break;
        case 3:
            goShop(gold, sd_Tmatoes, sd_Corn, sd_Strwbrys,
                   tmatoes, corn, strwbrys);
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

    // Bag of seeds
    int sd_Tmatoes = 0;
    int sd_Corn = 0;
    int sd_Strwbrys = 0;

    // Amount of plots per crop
    int plot_Tmatoes = 0;
    int plot_Corn = 0;
    int plot_Strwbrys = 0;

    // Harvested crops
    int tmatoes = 0, corn = 0, strwbrys = 0;

    gameStart(&day, &gold, &energy, &hunger);

    while (gameLoop == 1) {
        if (hunger <= 0) {
            gameLoop = 0;
            break;
        }

        printf("\n--- Main Status ---\nDay: %d | Gold: %d | Energy: %d | Hunger: %d/3\n",
               day, gold, energy, hunger);
        options(&day, &gold, &energy, &hunger, &gameLoop,
                &plots, &tilledPlots,
                &sd_Tmatoes, &sd_Corn, &sd_Strwbrys,
                &plot_Tmatoes, &plot_Corn, &plot_Strwbrys,
                &tmatoes, &corn, &strwbrys);
    }

    if (hunger <= 0) {
        printf("\nGame over! You fainted from hunger!\n");
    }

    return 0;
}