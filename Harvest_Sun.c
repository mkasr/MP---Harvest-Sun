#include <stdio.h>
#include <stdlib.h>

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
            int *day_Tmatoes, int *day_Corn, int *day_Strwbrys,
            int *tmatoes, int *corn, int *strwbrys) {
    int action = 0;
    int tmatoes_watered = 0;
    int corn_watered = 0;
    int strwbrys_watered = 0;

    while (action != 5 && *energy > 0) {
        printf("\nYou went to the Farm!\n"
			   "Available Plots: %d | Tilled Plots: %d | Energy: %d\n"
			   "Seed Bags       -> Tomatoes: %d | Corn: %d | Strawberries: %d\n"
			   "Planted Crops   -> Tomatoes: %d | Corn: %d | Strawberries: %d\n"
			   "Harvested Crops -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n",
			   *plots, *tilledPlots, *energy,
			   *sd_Tmatoes, *sd_Corn, *sd_Strwbrys,
			   *plot_Tmatoes, *plot_Corn, *plot_Strwbrys,
			   *tmatoes, *corn, *strwbrys);

        printf("[1] Till plots\n"
               "[2] Sow Seeds\n"
               "[3] Water Crops\n"
               "[4] Harvest Crops\n"
               "[5] Leave Farm\n"
               "Choose action: ");

        scanf(" %d", &action);

        switch (action) { // Tilling plot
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
            case 2: { // Sowing Seeds
                int sowSeed;
                int sowAmount;

                printf("\n\nWhat type of seeds would you like to sow?\n"
                       "[1] Tomato\n"
                       "[2] Corn\n"
                       "[3] Strawberry\n");
                scanf("%d", &sowSeed);

                printf("\n\nHow many seeds would you like to sow:\n");
                scanf("%d", &sowAmount);

                switch (sowSeed) { // Cannot plant crop if that specific one is already growing
                    case 1: // Planting tomato
                        if (*plot_Tmatoes == 0) {
                            if (*sd_Tmatoes >= sowAmount && *energy >= sowAmount && *tilledPlots > 0) {
                                *plot_Tmatoes += sowAmount;
                                *sd_Tmatoes -= sowAmount;
                                *tilledPlots -= sowAmount;
                                *energy -= sowAmount;

                                system("cls");
                                printf("You have planted %d tomatoes!", sowAmount);
                            } else if (*sd_Tmatoes < sowAmount) {
                                system("cls");
                                printf("Not enought seeds!\n");
                            } else if (*tilledPlots < sowAmount) {
                                system("cls");
                                printf("\nInsufficient tilled plots!\n");
                            }
                        } else {
                            system("cls");
                            printf("You already have growing tomatoes! You cannot plant until you have harvested them!\n");
                        }
                        break;

                    case 2: // Planting corn
                        if (*plot_Corn == 0) {
                            if (*sd_Corn >= sowAmount && *energy >= sowAmount && *tilledPlots > 0) {
                                *plot_Corn += sowAmount;
                                *sd_Corn -= sowAmount;
                                *tilledPlots -= sowAmount;
                                *energy -= sowAmount;

                                system("cls");
                                printf("You have planted %d corn!", sowAmount);
                            } else if (*sd_Corn < sowAmount) {
                                system("cls");
                                printf("Not enought seeds!\n");
                            } else if (*tilledPlots < sowAmount) {
                                system("cls");
                                printf("\nInsufficient tilled plots!\n");
                            }
                        } else {
                            system("cls");
                            printf("You already have growing corn! You cannot plant until you have harvested them!\n");
                        }
                        break;

                    case 3: // Planting strawberry
                        if (*plot_Strwbrys == 0) {
                            if (*sd_Strwbrys >= sowAmount && *energy >= sowAmount && *tilledPlots > 0) {
                                *plot_Strwbrys += sowAmount;
                                *sd_Strwbrys -= sowAmount;
                                *tilledPlots -= sowAmount;
                                *energy -= sowAmount;

                                system("cls");
                                printf("You have planted %d strawberries!", sowAmount);
                            } else if (*sd_Strwbrys < sowAmount) {
                                system("cls");
                                printf("Not enought seeds!\n");
                            } else if (*tilledPlots < sowAmount) {
                                system("cls");
                                printf("\nInsufficient tilled plots!\n");
                            }
                        } else {
                            system("cls");
                            printf("You already have growing strawberries! You cannot plant until you have harvested them!\n");
                        }
                        break;

                    default: // Invalid option
                        system("cls");
                        printf("Inavlid option!\n");
                        break;
                }
                break;
            }
            case 3: { // Watering crops | remember can only water a crop type once a day
                int waterChoice = 0;
                printf("\n\nWhat crop would you like to water?\n"
                       "[1] Tomato \n"
                       "[2] Corn \n"
                       "[3] Strawberry \n"
                       "[4] Exit \n");
                scanf("%d", &waterChoice);

                switch (waterChoice) {
                    case 1:
                        if (*energy >= *plot_Tmatoes && tmatoes_watered == 0) {
                            *energy -= *plot_Tmatoes;
                            *day_Tmatoes += 1;
                            tmatoes_watered = 1;
							system("cls");
							printf("You watered your tomatoes!");
							
                        } else if (tmatoes_watered != 0) {
                            system("cls");
                            printf("You already watered your tomatoes!");
                        } else {
                            system("cls");
                            printf("Not enough energy!");
                        }
                        break;

                    case 2:
                        if (*energy >= *plot_Corn && corn_watered == 0) {
                            *energy -= *plot_Corn;
                            *day_Corn += 1;
                            corn_watered = 1;
							system("cls");
							printf("You watered your corn!");
							
                        } else if (corn_watered != 0) {
                            system("cls");
                            printf("You already watered your corn!");
                        } else {
                            system("cls");
                            printf("Not enough energy!");
                        }
                        break;

                    case 3:
                        if (*energy >= *plot_Strwbrys && strwbrys_watered == 0) {
                            *energy -= *plot_Strwbrys;
                            *day_Strwbrys += 1;
                            strwbrys_watered = 1;
							system("cls");
							printf("You watered your strawberries!");
							
                        } else if (strwbrys_watered != 0) {
                            system("cls");
                            printf("You already watered your strawberries!");
                        } else {
                            system("cls");
                            printf("Not enough energy!");
                        }
                        break;

                    case 4:
                        break;
                }
                break;
            }
            case 4:
				int harvestChoice = 0;
				
                
				while(harvestChoice != 4){
					
					printf("Which crop would you like to harvest?\n"
				       "[1] Tomatoes\n"
					   "[2] Corn\n"
					   "[3] Strawberries\n"
					   "[4] Exit\n\n");
					scanf("%d", &harvestChoice);
					switch(harvestChoice){
						case 1:
							if (*day_Tmatoes >= 4 && *energy >= *plot_Tmatoes){
								*energy -= *plot_Tmatoes;
								*tmatoes = *plot_Tmatoes;
								*day_Tmatoes = 0;
								*tilledPlots += *plot_Tmatoes;
								
								system("cls");
								printf("You harvested %d kilos of tomatoes!", *tmatoes);
							}
							else if (*energy < *plot_Tmatoes){
								printf("Insufficient energy!");
							}
							else{printf("Harvest not ready!");}
							break;
						case 2:
							if (*day_Corn >= 6 && *energy >= *plot_Corn){
								*energy -= *plot_Corn;
								*corn = *plot_Corn;
								*day_Corn = 0;
								*tilledPlots += *plot_Corn;
								
								system("cls");
								printf("You harvested %d kilos of corn!", *corn);
							}
							else if (*energy < *plot_Corn){
								printf("Insufficient energy!");
							}
							else{printf("Harvest not ready!");}
							break;
						case 3:
							if (*day_Strwbrys >= 8 && *energy >= *plot_Strwbrys){
								*energy -= *plot_Strwbrys;
								*strwbrys = *plot_Strwbrys;
								*day_Strwbrys = 0;
								*tilledPlots += *plot_Strwbrys;
								
								system("cls");
								printf("You harvested %d kilos of strwbrys!", *strwbrys);
							}
							else if (*energy < *plot_Strwbrys){
								printf("Insufficient energy!");
							}
							else{printf("Harvest not ready!");}
						case 4:
							break;
						default:
							printf("Invalid option!");
							break;
					}
				}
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
    while (choice != 3) {
        printf("\nYou're in the Shop! (Current Gold: %d)\n", *gold);
        printf("Seed Bags           -> Tomatoes: %d | Corn: %d | Strawberries: %d\n",
               *sd_Tmatoes, *sd_Corn, *sd_Strwbrys);
        printf("Harvested Crops     -> Tomatoes: %d | Corn: %d | Strawberries: %d\n\n\n",
               *tmatoes, *corn, *strwbrys);
        printf("What would you like to do?\n"
               "[1] Buy Seeds\n"
               "[2] Sell Harvest\n"
               "[3] Leave Shop \n"
               "Choose action: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: { // Buying Option
                int buyQuant = 0; // amount of bag of seeds to be bought
                int buyChoice = 0;
                while (buyChoice != 4) {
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

                    switch (buyChoice) {
                        case 1: // Buying Tomatoes
                            printf("How many bags of tomato seeds would you like to buy?: ");
                            scanf("%d", &buyQuant);

                            if (buyQuant * 3 <= *gold) {
                                *gold -= buyQuant * 3;
                                *sd_Tmatoes += buyQuant;
                                system("cls");
                                printf("[-%d] gold | You have bought %d bags of tomato seeds.\n\n", buyQuant * 3, buyQuant);
                            } else {
                                system("cls");
                                printf("Insufficient amount of gold!\n\n");
                            }
                            break;

                        case 2: // Buying Corn
                            printf("How many bags of corn seeds would you like to buy?: ");
                            scanf("%d", &buyQuant);

                            if (buyQuant * 5 <= *gold) {
                                *gold -= buyQuant * 5;
                                *sd_Corn += buyQuant;
                                system("cls");
                                printf("[-%d] gold | You have bought %d bags of corn seeds.\n\n", buyQuant * 5, buyQuant);
                            } else {
                                system("cls");
                                printf("Insufficient amount of gold!");
                            }
                            break;

                        case 3: // Buying Strawberries
                            printf("How many bags of strawberry seeds would you like to buy?: ");
                            scanf("%d", &buyQuant);

                            if (buyQuant * 7 <= *gold) {
                                *gold -= buyQuant * 7;
                                *sd_Strwbrys += buyQuant;
                                system("cls");
                                printf("[-%d] gold | You have bought %d bags of strawberry seeds.\n\n", buyQuant * 7, buyQuant);
                            } else {
                                system("cls");
                                printf("Insufficient amount of gold!");
                            }
                            break;

                        case 4:
                            break;

                        default:
                            printf("Invalid option!");
                            break;
                    }
                }
                break;
            }
            case 2: {// Selling Option
				int sellChoice = 0;
				int sellQuant = 0;
				
				while (sellChoice != 4){
					printf("\nYou're selling your crops! (Current Gold: %d)\n", *gold);
					printf("Harvested Crops     -> Tomatoes: %d | Corn: %d | Strawberries: %d",
					*tmatoes, *corn, *strwbrys);

					printf("\n\nWhat would you like to sell?\n"
						   "[1] Tomato\n"
						   "[2] Corn\n"
						   "[3] Strawberry\n"
						   "[4] (Exit)\n");
					scanf("%d", &sellChoice);
					
					printf("\nHow much would you like to sell?\n");
					scanf("%d", &sellQuant);
					
					switch(sellChoice){
						case 1:
							if(sellQuant <= *tmatoes){
								*tmatoes -= sellQuant;
								*gold += sellQuant*4;
								
								system("cls");
								printf("You sold %d kilos of tomatoes", *tmatoes);
							}
							else{printf("You don't have enough crop to sell!");}
							
							break;
						case 2:
							if(sellQuant <= *corn){
								*corn -= sellQuant;
								*gold += sellQuant*7;
								
								system("cls");
								printf("You sold %d kilos of corn", *corn);
							}
							else{
							printf("You don't have enough crop to sell!");
							}
							
							break;
						case 3:
							if(sellQuant <= *strwbrys){
								*strwbrys -= sellQuant;
								*gold += sellQuant*10;
								
								system("cls");
								printf("You sold %d kilos of strawberries", *strwbrys);
							}
							else{printf("You don't have enough crop to sell!");}
							
							break;
						case 4:
							break;
						default:
							printf("Invalid option!");
							break;
							}
					
						}	
				}
                break;
            case 3: // Leaving Shop and Returning to Menu
				system("cls");
				printf("You left the Shop!");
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
             int *day_Tmatoes, int *day_Corn, int *day_Strwbrys,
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
                   day_Tmatoes, day_Corn, day_Strwbrys,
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

    // Crop Growth | How many days have they been watered
    int day_Tmatoes = 0;
    int day_Corn = 0;
    int day_Strwbrys = 0;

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
                &day_Tmatoes, &day_Corn, &day_Strwbrys,
                &tmatoes, &corn, &strwbrys);
    }

    if (hunger <= 0) {
        printf("\nGame over! You fainted from hunger!\n");
    }

    return 0;
}