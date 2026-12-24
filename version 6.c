#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BATCHES 50
#define MAX_MEDS 100
#define FILE_NAME "pharmacy_stock.txt"
#define ADMIN_USER "admin"
#define ADMIN_PASS "2199"
#define MAX_LOGIN_ATTEMPTS 3

typedef struct
{
    char name[60];
    char power[20];
    int batch_codes[MAX_BATCHES];
    int batch_count;
    int strip;
    double strip_price;
    double total_stock_value;
    int crnt_year, crnt_month, crnt_day;
    int expiry_year, expiry_month, expiry_day;
    int days_until_expiry;
} Medicine;

// Global medicine declaration
Medicine medicines[MAX_MEDS];
int med_count = 0;

// Function declarations
void banner(void);
void menu(void);
int login(int attempt, int max_attempts);
void to_upper_str(char *str);
int str_contains_upper(const char *medname, const char *power);

double calculate_total(int strip, double price);
int date_to_days(int y, int m, int d); // y = year, m = month, d = day

// cy = current year, cm = current month, cd = current day
// ey = expiry year, em = expiry month, ed = expiry day
int calculate_expiry_days(int cy, int cm, int cd, int ey, int em, int ed);

void record(const Medicine *m);
void decide(int days_until_expiry);
void refresh_medicine(Medicine *m);

// File functions
int load_data(void);
void save_all_data(void);
void append_medicine_to_file(const Medicine *m);

// Menu functions
void add_medicine(void);
void search_medicine(void);
void sell_strips(void);
void check_expiry(void);
void check_reorder(void);
void show_total_value(void);
void save_and_load(void);
void exit_program(void);
void choice(int ch);

int main(void)
{
    banner();

    int logged_in = login(1, MAX_LOGIN_ATTEMPTS);
    if (!logged_in)
    {
        printf("Too many failed attempts. Exiting.\n");
        return 1;
    }

    load_data();

    int ch;
    do
    {
        menu();
        printf("Enter your choice (1-8): ");
        if (scanf("%d", &ch) != 1)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
            printf("Invalid input! Enter a number.\n\n");
            ch = 0;
            continue;
        }

        choice(ch);
        printf("\n");
    } while (ch != 8);

    return 0;
}

int login(int attempt, int max_attempts)
{
    char user[50];
    char pass[50];
    int flag = 0;

    if (attempt > max_attempts)
    {
        return 0;
    }

    printf("\n--- Admin Login (Attempt %d/%d) ---\n", attempt, max_attempts);
    printf("Username: ");
    scanf(" %49s", user);
    printf("Password: ");
    scanf(" %49s", pass);

    if (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0)
    {
        flag = 1;
        printf("Login successful!\n");
        return flag;
    }

    printf("Invalid admin username or password.\n");
    return login(attempt + 1, max_attempts);
}

void to_upper_str(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

int str_contains_upper(const char *medname, const char *power)
{
    char h_upper[120];
    char n_upper[120];

    snprintf(h_upper, sizeof(h_upper), "%s", medname);
    snprintf(n_upper, sizeof(n_upper), "%s", power);

    to_upper_str(h_upper);
    to_upper_str(n_upper);

    return strstr(h_upper, n_upper) != NULL;
}

double calculate_total(int strip, double price)
{
    return strip * price;
}

int date_to_days(int y, int m, int d)
{
    if (m <= 2)
    {
        y -= 1;
        m += 12;
    }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + d - 306;
}

int calculate_expiry_days(int cy, int cm, int cd, int ey, int em, int ed)
{
    return date_to_days(ey, em, ed) - date_to_days(cy, cm, cd);
}

void refresh_medicine(Medicine *m)
{
    m->total_stock_value = calculate_total(m->strip, m->strip_price);
    m->days_until_expiry = calculate_expiry_days(
        m->crnt_year, m->crnt_month, m->crnt_day,
        m->expiry_year, m->expiry_month, m->expiry_day);
}

int load_data(void)
{
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        printf("Could not open %s! Starting with empty stock.\n", FILE_NAME);
        med_count = 0;
        return 0;
    }

    int count_in_file = 0;
    if (fscanf(fp, "%d", &count_in_file) != 1 || count_in_file < 0)
    {
        fclose(fp);
        med_count = 0;
        return 0;
    }

    med_count = 0;
    for (int i = 0; i < count_in_file && med_count < MAX_MEDS; i++)
    {
        Medicine m;
        if (fscanf(fp, " %59s %19s", m.name, m.power) != 2)
            break;
        if (fscanf(fp, "%d", &m.batch_count) != 1)
            break;

        if (m.batch_count < 0)
            m.batch_count = 0;
        if (m.batch_count > MAX_BATCHES)
            m.batch_count = MAX_BATCHES;

        for (int j = 0; j < m.batch_count; j++)
        {
            fscanf(fp, "%d", &m.batch_codes[j]);
        }

        fscanf(fp, "%d %lf", &m.strip, &m.strip_price);
        fscanf(fp, "%d %d %d", &m.crnt_year, &m.crnt_month, &m.crnt_day);
        fscanf(fp, "%d %d %d", &m.expiry_year, &m.expiry_month, &m.expiry_day);

        refresh_medicine(&m);
        medicines[med_count++] = m;
    }

    fclose(fp);
    printf("Loaded %d medicine(s) from %s.\n", med_count, FILE_NAME);
    return 1;
}

void append_medicine_to_file(const Medicine *m)
{
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL)
    {
        printf("Could not append to %s!\n", FILE_NAME);
        return;
    }

    fprintf(fp, "%s %s\n", m->name, m->power);
    fprintf(fp, "%d\n", m->batch_count);
    for (int i = 0; i < m->batch_count; i++)
    {
        fprintf(fp, "%d%s", m->batch_codes[i], (i < m->batch_count - 1) ? " " : "");
    }
    fprintf(fp, "\n");
    fprintf(fp, "%d %.2lf\n", m->strip, m->strip_price);
    fprintf(fp, "%d %d %d\n", m->crnt_year, m->crnt_month, m->crnt_day);
    fprintf(fp, "%d %d %d\n", m->expiry_year, m->expiry_month, m->expiry_day);

    fclose(fp);
}

void save_all_data(void)
{
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL)
    {
        printf("Could not save to %s!\n", FILE_NAME);
        return;
    }

    fprintf(fp, "%d\n", med_count);
    for (int i = 0; i < med_count; i++)
    {
        refresh_medicine(&medicines[i]);
        Medicine *m = &medicines[i];

        fprintf(fp, "%s %s\n", m->name, m->power);
        fprintf(fp, "%d\n", m->batch_count);
        for (int j = 0; j < m->batch_count; j++)
        {
            fprintf(fp, "%d%s", m->batch_codes[j], (j < m->batch_count - 1) ? " " : "");
        }
        fprintf(fp, "\n");
        fprintf(fp, "%d %.2lf\n", m->strip, m->strip_price);
        fprintf(fp, "%d %d %d\n", m->crnt_year, m->crnt_month, m->crnt_day);
        fprintf(fp, "%d %d %d\n", m->expiry_year, m->expiry_month, m->expiry_day);
    }

    fclose(fp);
    printf("Saved %d medicine(s) to %s!\n", med_count, FILE_NAME);
}

void banner(void)
{
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|            02. Pharmacy Stock and Expiry                      |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
}

void menu(void)
{
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|                            MENU                               |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("   1. Add & append a medicine                                  \n");
    printf("   2. Search medicine by name / power                          \n");
    printf("   3. Sell strips                                                \n");
    printf("   4. Batches that are expiring                                  \n");
    printf("   5. Strips that are below reorder level                        \n");
    printf("   6. Value of total stock                                       \n");
    printf("   7. Save & load                                                \n");
    printf("   8. Exit                                                       \n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
}

void record(const Medicine *m)
{
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("|                            RECORDS                            |\n");
    printf("+~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~+\n");
    printf("   1. Medicine name        : %s\n", m->name);
    printf("   2. Power                : %s\n", m->power);
    printf("   3. Batch codes          : ");
    for (int i = 0; i < m->batch_count; i++)
    {
        printf("%d", m->batch_codes[i]);
        if (i < m->batch_count - 1)
            printf(", ");
    }
    printf("\n");
    printf("   4. Strips in stock      : %d\n", m->strip);
    printf("   5. Price per strip      : %.2lf\n", m->strip_price);
    printf("   6. Total value of stock : %.2lf\n", m->total_stock_value);
    printf("   7. Current date         : %d/%d/%d\n", m->crnt_year, m->crnt_month, m->crnt_day);
    printf("   8. Expiry date          : %d/%d/%d\n", m->expiry_year, m->expiry_month, m->expiry_day);
    printf("   9. Days until expiry    : %d\n", m->days_until_expiry);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

void decide(int days_until_expiry)
{
    if (days_until_expiry <= 0)
    {
        printf("Condition: \t EXPIRED\n");
    }
    else if (days_until_expiry <= 30)
    {
        printf("Condition: \t EXPIRING IN 30 DAYS.\n");
    }
    else
    {
        printf("Condition: \t GOOD\n");
    }
}

void add_medicine(void)
{
    if (med_count >= MAX_MEDS)
    {
        printf("Inventory full (max %d medicines).\n", MAX_MEDS);
        return;
    }

    Medicine m;
    printf("\n--- Add Medicine ---\n");
    printf("Medicine name (single word, jemon Napa): ");
    scanf(" %59s", m.name);

    printf("Power (jemon 500mg): ");
    scanf(" %19s", m.power);

    printf("How many batch codes (max %d): ", MAX_BATCHES);
    scanf("%d", &m.batch_count);
    if (m.batch_count < 1)
        m.batch_count = 1;
    if (m.batch_count > MAX_BATCHES)
        m.batch_count = MAX_BATCHES;

    for (int i = 0; i < m.batch_count; i++)
    {
        printf("Enter batch code %d: ", i + 1);
        scanf("%d", &m.batch_codes[i]);
    }

    printf("Strips received: ");
    scanf("%d", &m.strip);
    printf("Price per strip: ");
    scanf("%lf", &m.strip_price);

    printf("Current date (YYYY MM DD): ");
    scanf("%d %d %d", &m.crnt_year, &m.crnt_month, &m.crnt_day);
    printf("Expiry date (YYYY MM DD): ");
    scanf("%d %d %d", &m.expiry_year, &m.expiry_month, &m.expiry_day);

    refresh_medicine(&m);
    medicines[med_count++] = m;

    append_medicine_to_file(&m);
    save_all_data();
    printf("Medicine added and appended to %s!\n", FILE_NAME);
}

void search_medicine(void)
{
    char name_query[60] = "";
    char power_query[20] = "";
    int mode;
    int found = 0;

    if (med_count == 0)
    {
        printf("No medicines loaded.\n");
        return;
    }

    printf("\n--- Search Medicine ---\n");
    printf("1. Search by Name only\n");
    printf("2. Search by Name + Power\n");
    printf("Choose: ");
    scanf("%d", &mode);

    printf("Enter medicine name: ");
    scanf(" %59s", name_query);
    to_upper_str(name_query);

    if (mode == 2)
    {
        printf("Enter power (jemon 500mg): ");
        scanf(" %19s", power_query);
        to_upper_str(power_query);
    }

    for (int i = 0; i < med_count; i++)
    {
        int name_ok = str_contains_upper(medicines[i].name, name_query);
        int power_ok = (mode != 2) || str_contains_upper(medicines[i].power, power_query);

        if (name_ok && power_ok)
        {
            refresh_medicine(&medicines[i]);
            record(&medicines[i]);
            decide(medicines[i].days_until_expiry);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No matching medicine found.\n");
    }
}

void sell_strips(void)
{
    char name_query[60];
    int idx = -1, sold;

    printf("\n--- Sell Strips ---\n");
    printf("Medicine name: ");
    scanf(" %59s", name_query);
    to_upper_str(name_query);

    for (int i = 0; i < med_count; i++)
    {
        if (str_contains_upper(medicines[i].name, name_query))
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        printf("Medicine not found.\n");
        return;
    }

    printf("Enter strips to sell (available: %d): ", medicines[idx].strip);
    scanf("%d", &sold);

    if (sold < 0 || sold > medicines[idx].strip)
    {
        printf("Invalid or insufficient quantity.\n");
        return;
    }

    medicines[idx].strip -= sold;
    refresh_medicine(&medicines[idx]);
    printf("Sold %d strips of %s %s. Remaining: %d\n",
           sold, medicines[idx].name, medicines[idx].power, medicines[idx].strip);
}

void check_expiry(void)
{
    printf("\n--- Expiry Status (All Medicines) ---\n");
    for (int i = 0; i < med_count; i++)
    {
        refresh_medicine(&medicines[i]);
        record(&medicines[i]);
        decide(medicines[i].days_until_expiry);
    }
}

void check_reorder(void)
{
    int any_low = 0;
    printf("\n--- Reorder Level Check (< 20 strips) ---\n");
    for (int i = 0; i < med_count; i++)
    {
        if (medicines[i].strip < 20)
        {
            printf("LOW: %s %s (%d strips)\n", medicines[i].name, medicines[i].power, medicines[i].strip);
            any_low = 1;
        }
    }
    if (!any_low)
    {
        printf("All medicines are at or above reorder level.\n");
    }
}

void show_total_value(void)
{
    double grand_total = 0.0;
    printf("\n--- Total Stock Value ---\n");
    for (int i = 0; i < med_count; i++)
    {
        refresh_medicine(&medicines[i]);
        printf("%-25s : %.2lf\n", medicines[i].name, medicines[i].total_stock_value);
        grand_total += medicines[i].total_stock_value;
    }
    printf("Grand total stock value  : %.2lf\n", grand_total);
}

void save_and_load(void)
{
    int op;
    printf("\n--- Save & Load ---\n");
    printf("1. Save all to file\n");
    printf("2. Load from file\n");
    printf("Choose: ");
    scanf("%d", &op);

    if (op == 1)
    {
        save_all_data();
    }
    else if (op == 2)
    {
        load_data();
    }
    else
    {
        printf("Invalid choice!\n");
    }
}

void exit_program(void)
{
    printf("Exiting program........\n");
}

void choice(int ch)
{
    switch (ch)
    {
    case 1:
        add_medicine();
        break;
    case 2:
        search_medicine();
        break;
    case 3:
        sell_strips();
        break;
    case 4:
        check_expiry();
        break;
    case 5:
        check_reorder();
        break;
    case 6:
        show_total_value();
        break;
    case 7:
        save_and_load();
        break;
    case 8:
        exit_program();
        break;
    default:
        printf("Invalid choice!\n");
        break;
    }
}
