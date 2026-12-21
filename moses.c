#include <stdio.h>

/* Rates and limits stored as named constants (const int) */
const int BAND1_MAX = 15;           /* units */
const int BAND2_MAX = 80;
const int RATE_BAND1 = 300;         /* UGX per unit */
const int RATE_BAND2 = 750;
const int RATE_BAND3 = 1000;
const int FIXED_DOMESTIC = 2000;    /* UGX */
const int FIXED_COMMERCIAL = 10000;
const int FIXED_WORKSHOP = 5000;
const int LEVY_PERCENT = 5;         /* commercial only */

int main(void)
{
    int category, units, rate, fixed, energy, levy, total;
    const char *catName;

    printf("=== Tenant Electricity Bill ===\n");
    printf("Client: <Landlord business name>   Group 14\n\n");

    printf("Category (1=Domestic, 2=Commercial, 3=Workshop): ");
    if (scanf("%d", &category) != 1 || category < 1 || category > 3) {
        printf("Error: unknown category code. Use 1, 2 or 3.\n");
        return 1;
    }
    printf("Units used (kWh): ");
    if (scanf("%d", &units) != 1 || units < 0) {
        printf("Error: units must be a number, 0 or more.\n");
        return 1;
    }

    if (units <= BAND1_MAX)      rate = RATE_BAND1;
    else if (units <= BAND2_MAX) rate = RATE_BAND2;
    else                         rate = RATE_BAND3;

    switch (category) {
        case 1:  fixed = FIXED_DOMESTIC;   catName = "Domestic";   break;
        case 2:  fixed = FIXED_COMMERCIAL; catName = "Commercial"; break;
        default: fixed = FIXED_WORKSHOP;   catName = "Workshop";   break;
    }

    energy = units * rate;
    levy = (category == 2) ? (energy + fixed) * LEVY_PERCENT / 100 : 0;
    total = energy + fixed + levy;

    printf("\n------ ELECTRICITY SLIP ------\n");
    printf("%-18s %10s\n", "Category:", catName);
    printf("%-18s %10d\n", "Units (kWh):", units);
    printf("%-18s %10d\n", "Rate (UGX):", rate);
    printf("%-18s %10d\n", "Energy charge:", energy);
    printf("%-18s %10d\n", "Fixed charge:", fixed);
    printf("%-18s %10d\n", "Levy:", levy);
    printf("------------------------------\n");
    printf("%-18s %10d UGX\n", "TOTAL:", total);
    return 0;
}
