#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "teams.dat"
#define MAX_TEAMS 20
#define WIN_POINTS 2
#define DRAW_POINTS 1

struct Team {
    char name[30];
    int played;
    int wins;
    int losses;
    int draws;
    int points;
};

/* Input and helper functions */
void readLine(char *s, int size) {
    int ch;

    if (fgets(s, size, stdin) == NULL) {
        printf("\nInput ended. Exiting...\n");
        exit(0);
    }

    if (strchr(s, '\n') == NULL)
        while ((ch = getchar()) != '\n' && ch != EOF);

    s[strcspn(s, "\n")] = '\0';
}

int sameName(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == *b;
}

int isBlank(const char *s) {
    int i;

    for (i = 0; s[i]; i++)
        if (!isspace((unsigned char)s[i]))
            return 0;

    return 1;
}

/* File functions */
int loadTeams(struct Team t[]) {
    FILE *fp = fopen(FILE_NAME, "rb");
    int n = 0;

    if (fp == NULL)
        return 0;

    while (n < MAX_TEAMS &&
           fread(&t[n], sizeof(struct Team), 1, fp) == 1)
        n++;

    fclose(fp);
    return n;
}

int saveTeams(struct Team t[], int n) {
    FILE *fp = fopen(FILE_NAME, "wb");
    int ok;

    if (fp == NULL)
        return 0;

    ok = ((int)fwrite(t, sizeof(struct Team), n, fp) == n);

    fclose(fp);
    return ok;
}

int findTeam(struct Team t[], int n, const char *name) {
    int i;

    for (i = 0; i < n; i++)
        if (sameName(t[i].name, name))
            return i;

    return -1;
}

/* Add team */
void addTeam(void) {
    struct Team t[MAX_TEAMS];
    struct Team new_team = {"", 0, 0, 0, 0, 0};
    int n = loadTeams(t);

    if (n == MAX_TEAMS) {
        printf("Error: Team limit reached.\n");
        return;
    }

    printf("Enter team name: ");
    readLine(new_team.name, sizeof(new_team.name));

    if (isBlank(new_team.name)) {
        printf("Error: Team name cannot be empty.\n");
        return;
    }

    if (findTeam(t, n, new_team.name) != -1) {
        printf("Error: Team already exists.\n");
        return;
    }

    t[n] = new_team;

    if (saveTeams(t, n + 1))
        printf("Team added successfully!\n");
    else
        printf("Error: Cannot save file.\n");
}

/* Record match result */
void recordMatch(void) {
    struct Team t[MAX_TEAMS];
    char name[30], choice[10];
    int n = loadTeams(t);
    int a, b;

    if (n < 2) {
        printf("Error: Add at least two teams first.\n");
        return;
    }

    printf("Enter first team name: ");
    readLine(name, sizeof(name));
    a = findTeam(t, n, name);

    if (a == -1) {
        printf("Error: Team not found.\n");
        return;
    }

    printf("Enter second team name: ");
    readLine(name, sizeof(name));
    b = findTeam(t, n, name);

    if (b == -1) {
        printf("Error: Team not found.\n");
        return;
    }

    if (a == b) {
        printf("Error: A team cannot play itself.\n");
        return;
    }

    printf("Result (1 = %s won, 2 = %s won, 3 = Draw): ",
           t[a].name, t[b].name);
    readLine(choice, sizeof(choice));

    if (strcmp(choice, "1") == 0) {
        t[a].wins++;
        t[a].points += WIN_POINTS;
        t[b].losses++;
    }
    else if (strcmp(choice, "2") == 0) {
        t[b].wins++;
        t[b].points += WIN_POINTS;
        t[a].losses++;
    }
    else if (strcmp(choice, "3") == 0) {
        t[a].draws++;
        t[b].draws++;
        t[a].points += DRAW_POINTS;
        t[b].points += DRAW_POINTS;
    }
    else {
        printf("Error: Invalid result.\n");
        return;
    }

    t[a].played++;
    t[b].played++;

    if (saveTeams(t, n))
        printf("Match result recorded!\n");
    else
        printf("Error: Cannot save file.\n");
}

/* Sort teams using Bubble Sort */
void sortTeams(struct Team t[], int n) {
    int i, j;
    struct Team temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (t[j].points < t[j + 1].points ||
                (t[j].points == t[j + 1].points &&
                 t[j].wins < t[j + 1].wins)) {

                temp = t[j];
                t[j] = t[j + 1];
                t[j + 1] = temp;
            }
        }
    }
}

/* Display point table */
void displayTable(void) {
    struct Team t[MAX_TEAMS];
    int n = loadTeams(t);
    int i;

    if (n == 0) {
        printf("No teams found.\n");
        return;
    }

    sortTeams(t, n);

    printf("\n%-4s %-18s %3s %3s %3s %3s %4s\n",
           "Pos", "Team", "P", "W", "L", "D", "Pts");

    printf("-------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-4d %-18.18s %3d %3d %3d %3d %4d\n",
               i + 1, t[i].name,
               t[i].played, t[i].wins,
               t[i].losses, t[i].draws, t[i].points);
    }
}

/* Main function */
int main(void) {
    char choice[10];

    do {
        printf("\n===== SPORTS TOURNAMENT POINT TABLE =====\n");
        printf("1. Add Team\n");
        printf("2. Record Match Result\n");
        printf("3. Display Point Table\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        readLine(choice, sizeof(choice));

        if (strlen(choice) != 1)
            choice[0] = '0';

        switch (choice[0]) {
            case '1':
                addTeam();
                break;

            case '2':
                recordMatch();
                break;

            case '3':
                displayTable();
                break;

            case '4':
                printf("Thank you. Exiting...\n");
                break;

            default:
                printf("Invalid choice! Please enter 1-4.\n");
        }

    } while (choice[0] != '4');

    return 0;
}
