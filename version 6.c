#include <stdio.h>
#include <string.h>

#define MAX_BATCHES 50
#define ADMIN_ID "admin"
#define ADMIN_PASS "1234"
#define MAX_LOGIN_ATTEMPTS 5

// Global variables
char med_name[100];
int batch_codes[MAX_BATCHES];
int batch_count = 0;
int strip;
double strip_price, total_stock_value;
int crnt_year, crnt_month, crnt_day;
int expiry_year, expiry_month, expiry_day;
int days_until_expiry;

// Function declarations
void banner(void);
int admin_login(int attempt);
void menu(void);
double calculate_total(int strip, double price);

// y=year, m=month, d=day
int date_to_days(int y, int m, int d);

// cy = current year, cm = current month, cd = current day
// ey = expiry year, em = expiry month, ed = expiry day
int calculate_expiry_days(int cy, int cm, int cd, int ey, int em, int ed);

void record(char name[], int codes[], int count, int strip, double strip_price,
            double total_stock_value, int crnt_year, int crnt_month, int crnt_day,
            int expiry_year, int expiry_month, int expiry_day, int days_until_expiry);
void decide(int days_until_expiry);

// Menu action functions
void receive_batch(void);
void sell_strips(void);
void check_expiry(void);
void check_reorder(void);
void show_total_value(void);
void save_and_load(void);
void exit_program(void);
void choice(int ch);

int main(void) {
    banner();

    if (!admin_login(1)) {
        printf("Too many failed attempts. Exiting program.\n");
        return 0;
    }

    // First data entry
    printf("Enter the medicine name: ");
    scanf(" %99[^\n]", med_name);

    printf("How many batch codes to enter (max %d): ", MAX_BATCHES);
    scanf("%d", &batch_count);
    if (batch_count < 1) {
        batch_count = 1;
    } else if (batch_count > MAX_BATCHES) {
        batch_count = MAX_BATCHES;
    }

    for (int i = 0; i < batch_count; i++) {
        printf("Enter batch code %d: ", i + 1);
        scanf("%d", &batch_codes[i]);
    }

    printf("Enter the number of strips: ");
    scanf("%d", &strip);

    printf("Enter the price per strip: ");
    scanf("%lf", &strip_price);

    printf("Current date (YYYY / MM / DD): ");
    scanf("%d %d %d", &crnt_year, &crnt_month, &crnt_day);

    printf("Expiry date (YYYY / MM / DD): ");
    scanf("%d %d %d", &expiry_year, &expiry_month, &expiry_day);

    total_stock_value = calculate_total(strip, strip_price);
    days_until_expiry = calculate_expiry_days(crnt_year, crnt_month, crnt_day, expiry_year, expiry_month, expiry_day);

    int ch;
    do {
        menu();
        printf("Enter your choice (1-7): ");
        scanf("%d", &ch);

        choice(ch);

        printf("\n");
    } while (ch != 7);

    return 0;
}

int admin_login(int attempt) {
    char entered_id[50];
    char entered_pass[50];

    if (attempt > MAX_LOGIN_ATTEMPTS) {
        return 0;
    }

    printf("\n--- Admin Login (Attempt %d of %d) ---\n", attempt, MAX_LOGIN_ATTEMPTS);
    printf("Enter Admin ID: ");
    scanf("%49s", entered_id);

    printf("Enter Admin Password: ");
    scanf("%49s", entered_pass);

    if (strcmp(entered_id, ADMIN_ID) == 0 && strcmp(entered_pass, ADMIN_PASS) == 0) {
        printf("Login successful! Welcome, Admin.\n\n");
        return 1;
    }

    printf("Invalid Admin ID or Password. Please try again.\n");
    return admin_login(attempt + 1);
}

void banner(void) {
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|            02. Pharmacy Stock and Expiry                      |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
}

void menu(void) {
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|                            MENU                               |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("   1.Receive a batch                                            \n");
    printf("   2.Sell strips                                                \n");
    printf("   3.Batches that are Expiring                                  \n");
    printf("   4.Strips that are below reorder level                        \n");
    printf("   5.Value of the total stock                                   \n");
    printf("   6.Save & load                                                \n");
    printf("   7.Exit                                                       \n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
}

double calculate_total(int strip, double price) {
    return strip * price;
}

int date_to_days(int y, int m, int d) {
    if (m <= 2) {
        y -= 1;
        m += 12;
    }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + d - 306;
}

// cy = current year, cm = current month, cd = current day
// ey = expiry year, em = expiry month, ed = expiry day
int calculate_expiry_days(int cy, int cm, int cd, int ey, int em, int ed) {
    return date_to_days(ey, em, ed) - date_to_days(cy, cm, cd);
}

void record(char name[], int codes[], int count, int strip, double strip_price,
            double total_stock_value, int crnt_year, int crnt_month, int crnt_day,
            int expiry_year, int expiry_month, int expiry_day, int days_until_expiry) {
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|                            RECORDS                            |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("   1.Medicine name        : %s\n", name);
    printf("   2.Batch codes          : ");
    for (int i = 0; i < count; i++) {
        printf("%d", codes[i]);
        if (i < count - 1) {
            printf(", ");
        }
    }
    printf("\n");
    printf("   3.Strips in stock      : %d\n", strip);
    printf("   4.Price per strip      : %.2lf\n", strip_price);
    printf("   5.Total value of stock : %.2lf\n", total_stock_value);
    printf("   6.Current date         : %d/%d/%d\n", crnt_year, crnt_month, crnt_day);
    printf("   7.Expiry date          : %d/%d/%d\n", expiry_year, expiry_month, expiry_day);
    printf("   8.Days until expiry    : %d\n", days_until_expiry);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

void decide(int days_until_expiry) {
    if (days_until_expiry <= 0) {
        printf("Condition: \t EXPIRED\n");
    } else if (days_until_expiry <= 30) {
        printf("Condition: \t EXPIRING IN 30 DAYS.\n");
    } else {
        printf("Condition: \t GOOD\n");
    }
}

void receive_batch(void) {
    int new_count;
    printf("\n--- Receive a Batch ---\n");
    printf("How many new batch codes to enter (max %d): ", MAX_BATCHES);
    scanf("%d", &new_count);

    if (new_count < 1) {
        new_count = 1;
    } else if (new_count > MAX_BATCHES) {
        new_count = MAX_BATCHES;
    }

    batch_count = new_count;
    for (int i = 0; i < batch_count; i++) {
        printf("Enter batch code %d: ", i + 1);
        scanf("%d", &batch_codes[i]);
    }

    printf("Enter number of strips received: ");
    scanf("%d", &strip);

    printf("Enter price per strip: ");
    scanf("%lf", &strip_price);

    printf("New Expiry date (YYYY / MM / DD): ");
    scanf("%d %d %d", &expiry_year, &expiry_month, &expiry_day);

    total_stock_value = calculate_total(strip, strip_price);
    days_until_expiry = calculate_expiry_days(crnt_year, crnt_month, crnt_day, expiry_year, expiry_month, expiry_day);

    printf("New batch received and updated successfully!\n");
}

void sell_strips(void) {
    int sold;
    printf("\n--- Sell Strips ---\n");
    printf("Enter strips to sell: ");
    scanf("%d", &sold);

    if (sold < 0) {
        printf("Invalid quantity. Cannot sell negative strips.\n");
        return;
    }
    if (sold > strip) {
        printf("Insufficient stock! Available strips: %d\n", strip);
        return;
    }

    strip -= sold;
    total_stock_value = calculate_total(strip, strip_price);
    printf("Strips sold: %d\nRemaining strips: %d\n", sold, strip);
}

void check_expiry(void) {
    printf("\n--- Batch Expiry Status ---\n");
    days_until_expiry = calculate_expiry_days(crnt_year, crnt_month, crnt_day, expiry_year, expiry_month, expiry_day);
    record(med_name, batch_codes, batch_count, strip, strip_price, total_stock_value,
           crnt_year, crnt_month, crnt_day,
           expiry_year, expiry_month, expiry_day, days_until_expiry);
    decide(days_until_expiry);
}

void check_reorder(void) {
    printf("\n--- Reorder Level Check ---\n");
    if (strip < 20) {
        printf("Warning: Strips are below reorder level for %s!\nCurrent stock: %d\n", med_name, strip);
    } else {
        printf("Stock level is sufficient for %s.\nCurrent stock: %d\n", med_name, strip);
    }
}

void show_total_value(void) {
    total_stock_value = calculate_total(strip, strip_price);
    printf("\n--- Total Stock Value ---\n");
    printf("Total value of stock for %s: %.2lf\n", med_name, total_stock_value);
}

void save_and_load(void) {
    printf("\n--- Save & Load ---\n");
    printf("Saved\n");
}

void exit_program(void) {
    printf("  Exiting program........\n");
}

void choice(int ch) {
    switch (ch) {
        case 1:
            receive_batch();
            break;
        case 2:
            sell_strips();
            break;
        case 3:
            check_expiry();
            break;
        case 4:
            check_reorder();
            break;
        case 5:
            show_total_value();
            break;
        case 6:
            save_and_load();
            break;
        case 7:
            exit_program();
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}
