#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10
#define MAX_NAME 50
#define MAX_ENTRY 300
#define MAX_PASS 20
#define DATA_FILE "users.dat"

// ---------------- STRUCT ----------------
typedef struct {
    char name[MAX_NAME];
    char password[MAX_PASS];
    char journal[MAX_ENTRY];
    int happiness;
    int stress;
    int sadness;
    int hearts;
    int thumbsUp;
} User;

// ---------------- GLOBAL DATA ----------------
User users[MAX_USERS];
int userCount = 0;

// ---------------- FUNCTION DECLARATIONS ----------------
void load_users();
void save_users();
void main_menu();
void create_journal();
void view_public_profile();
void access_private_journal();
void display_chart(User u);
void send_reaction(User *u);

// ---------------- MAIN ----------------
int main() {
    load_users();
    printf("=== EMO-TALK : Private Journal & Emotion Dashboard ===\n");
    main_menu();
    return 0;
}

// ---------------- FILE LOAD ----------------
void load_users() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return;

    fread(&userCount, sizeof(int), 1, fp);
    fread(users, sizeof(User), userCount, fp);
    fclose(fp);
}

// ---------------- FILE SAVE ----------------
void save_users() {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        printf("Error saving data!\n");
        return;
    }

    fwrite(&userCount, sizeof(int), 1, fp);
    fwrite(users, sizeof(User), userCount, fp);
    fclose(fp);
}

// ---------------- MAIN MENU ----------------
void main_menu() {
    int choice;

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1) Create Private Journal\n");
        printf("2) View Public Emotion Profile\n");
        printf("3) Access My Private Journal\n");
        printf("4) Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            continue;
        }
        getchar();

        switch (choice) {
            case 1: create_journal(); break;
            case 2: view_public_profile(); break;
            case 3: access_private_journal(); break;
            case 4:
                save_users();
                printf("Data saved. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

// ---------------- CREATE JOURNAL ----------------
void create_journal() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }

    User u;

    printf("\nEnter Name: ");
    fgets(u.name, MAX_NAME, stdin);
    u.name[strcspn(u.name, "\n")] = 0;

    printf("Create Password: ");
    fgets(u.password, MAX_PASS, stdin);
    u.password[strcspn(u.password, "\n")] = 0;

    printf("Write Journal Entry (PRIVATE):\n> ");
    fgets(u.journal, MAX_ENTRY, stdin);
    u.journal[strcspn(u.journal, "\n")] = 0;

    do {
        printf("Happiness (1-10): ");
        scanf("%d", &u.happiness);
    } while (u.happiness < 1 || u.happiness > 10);

    do {
        printf("Stress (1-10): ");
        scanf("%d", &u.stress);
    } while (u.stress < 1 || u.stress > 10);

    do {
        printf("Sadness (1-10): ");
        scanf("%d", &u.sadness);
    } while (u.sadness < 1 || u.sadness > 10);

    u.hearts = 0;
    u.thumbsUp = 0;
    getchar();

    users[userCount++] = u;
    save_users();

    printf("Journal saved securely!\n");
}

// ---------------- PUBLIC PROFILE ----------------
void view_public_profile() {
    if (userCount == 0) {
        printf("No users available.\n");
        return;
    }

    printf("\n--- PUBLIC DASHBOARD ---\n");
    for (int i = 0; i < userCount; i++) {
        printf("%d) %s\n", i + 1, users[i].name);
    }

    int choice;
    printf("Select user: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > userCount) {
        while (getchar() != '\n');
        printf("Invalid selection!\n");
        return;
    }
    getchar();

    User *u = &users[choice - 1];
    display_chart(*u);
    send_reaction(u);
}

// ---------------- DISPLAY BAR CHART ----------------
void display_chart(User u) {
    printf("\n--- Emotional Profile: %s ---\n", u.name);

    printf("Happiness: ");
    for (int i = 0; i < u.happiness; i++) printf("#");
    printf(" (%d)\n", u.happiness);

    printf("Stress   : ");
    for (int i = 0; i < u.stress; i++) printf("#");
    printf(" (%d)\n", u.stress);

    printf("Sadness  : ");
    for (int i = 0; i < u.sadness; i++) printf("#");
    printf(" (%d)\n", u.sadness);

    printf(" %d    %d\n", u.hearts, u.thumbsUp);
}

// ---------------- SEND EMOJI ----------------
void send_reaction(User *u) {
    char ch;
    printf("\nSend emoji reaction? (y/n): ");
    scanf(" %c", &ch);
    getchar();

    if (ch != 'y' && ch != 'Y') return;

    int choice;
    printf("1)Heart\n2)Thumbs Up\nChoice: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) u->hearts++;
    else if (choice == 2) u->thumbsUp++;
    else {
        printf("Invalid emoji.\n");
        return;
    }

    save_users();
    printf("Emoji sent!\n");
}

// ---------------- PRIVATE JOURNAL ACCESS ----------------
void access_private_journal() {
    char name[MAX_NAME], pass[MAX_PASS];

    printf("\nEnter Name: ");
    fgets(name, MAX_NAME, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter Password: ");
    fgets(pass, MAX_PASS, stdin);
    pass[strcspn(pass, "\n")] = 0;

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].name, name) == 0 &&
            strcmp(users[i].password, pass) == 0) {

            printf("\n--- PRIVATE JOURNAL ---\n");
            printf("%s\n", users[i].journal);
            return;
        }
    }

    printf("Access denied! Invalid credentials.\n");
}
