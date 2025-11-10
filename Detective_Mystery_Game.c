#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Suspect {
    char name[50];
    char role[50];
    char motive[100];
};

struct Clue {
    char text[120];
    int found; 
};

int main() {
    struct Suspect suspects[4];
    struct Clue clues[4];
    char detectiveName[50];
    char input[10];
    int actions = 3;
    int clueCount = 0;
    int culprit = 3; 

    strcpy(suspects[0].name, "Rohit Mehra");
    strcpy(suspects[0].role, "Son");
    strcpy(suspects[0].motive, "He needs money to pay his debts.");

    strcpy(suspects[1].name, "Kamla Devi");
    strcpy(suspects[1].role, "Cook");
    strcpy(suspects[1].motive, "She needs money for her son's studies.");

    strcpy(suspects[2].name, "Riya Mehra");
    strcpy(suspects[2].role, "Daughter");
    strcpy(suspects[2].motive, "She wants to buy art materials.");

    strcpy(suspects[3].name, "Mohan");
    strcpy(suspects[3].role, "House Helper");
    strcpy(suspects[3].motive, "He was greedy and had money problems.");

    strcpy(clues[0].text, "A phone bill showing a large payment.");
    clues[0].found = 0;

    strcpy(clues[1].text, "A recipe book with a hidden key inside.");
    clues[1].found = 0;

    strcpy(clues[2].text, "A cloth with paint and a small diamond piece.");
    clues[2].found = 0;

    strcpy(clues[3].text, "A cleaning cloth with a necklace clip stuck in it.");
    clues[3].found = 0;

    printf("\n========================================\n");
    printf("     THE MYSTERY OF THE VANISHED NECKLACE\n");
    printf("========================================\n");
    printf("Enter your name, Detective: ");
    fgets(detectiveName, sizeof(detectiveName), stdin);
    detectiveName[strcspn(detectiveName, "\n")] = 0;

    printf("\nWelcome, Detective %s!\n", detectiveName);
    printf("A diamond necklace has gone missing from Mehra Villa.\n");
    printf("You have 3 chances to explore rooms and question suspects.\n\n");

    printf("SUSPECTS LIST:\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < 4; i++) {
        printf("%d) %s - %s\n", i + 1, suspects[i].name, suspects[i].role);
        printf("   Motive: %s\n\n", suspects[i].motive);
    }

    while (actions > 0) {
        printf("----------------------------------------\n");
        printf("Actions left: %d | Clues found: %d\n", actions, clueCount);
        printf("----------------------------------------\n");
        printf("1) Explore a room\n2) Question a suspect\n3) View found clues\nChoose: ");
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);

        if (choice == 1) {
            printf("\nWhere do you want to search?\n");
            printf("1) Bedroom\n2) Kitchen\n3) Art Room\n4) Hall\nChoose: ");
            fgets(input, sizeof(input), stdin);
            int room = atoi(input) - 1;

            if (room < 0 || room > 3) {
                printf("Invalid room. Try again.\n\n");
                continue;
            }

            if (clues[room].found == 0) {
                printf("\nYou found a clue!\n");
                printf("Clue: %s\n\n", clues[room].text);
                clues[room].found = 1;
                clueCount++;
            } else {
                printf("\nYou already searched here. Nothing new found.\n\n");
            }
            actions--;
        }
        else if (choice == 2) {
            printf("\nWho do you want to question?\n");
            printf("1) Rohit  2) Kamla  3) Riya  4) Mohan\nChoose: ");
            fgets(input, sizeof(input), stdin);
            int suspect = atoi(input) - 1;

            if (suspect < 0 || suspect > 3) {
                printf("Invalid choice.\n\n");
                continue;
            }

            printf("\nYou are questioning %s (%s)\n", suspects[suspect].name, suspects[suspect].role);
            printf("Detective %s: Where were you when the necklace disappeared?\n", detectiveName);

            if (suspect == culprit)
                printf("%s: (nervous) I... I was cleaning near the hall... but I didn’t take it!\n\n", suspects[suspect].name);
            else
                printf("%s: (calm) I was busy with my usual work, Detective.\n\n", suspects[suspect].name);

            actions--;
        }
        else if (choice == 3) {
            printf("\nYOUR NOTEBOOK:\n");
            if (clueCount == 0)
                printf("No clues found yet.\n\n");
            else {
                for (int i = 0; i < 4; i++) {
                    if (clues[i].found)
                        printf("- %s\n", clues[i].text);
                }
                printf("\n");
            }
        }
        else {
            printf("Invalid choice. Try again.\n\n");
        }
    }

    printf("----------------------------------------\n");
    printf("Time to make your final guess, Detective %s!\n", detectiveName);
    printf("Who took the necklace?\n");
    printf("1) Rohit  2) Kamla  3) Riya  4) Mohan\nYour answer: ");
    fgets(input, sizeof(input), stdin);
    int guess = atoi(input) - 1;

    printf("\n========================================\n");
    if (guess == culprit) {
        printf("Congratulations, Detective %s!\n", detectiveName);
        printf("You solved the case. The thief was %s (%s).\n", suspects[culprit].name, suspects[culprit].role);
        printf("Mrs. Mehra smiles with relief. The necklace is safe again.\n");
    } else {
        printf("Wrong guess, Detective %s.\n", detectiveName);
        printf("The real thief was %s (%s).\n", suspects[culprit].name, suspects[culprit].role);
        printf("Better luck next time!\n");
    }

    printf("========================================\n");
    printf("GAME OVER\n");
    return 0;
}
