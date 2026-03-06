/*
Restaurant Bill
-----------------
Outline:
1) accept tax and tip %
 - from command line arguments
 - if not then read two numbers 

2) Randomly choose a meal from:
 - Salad: 9.95
 - Soup: 4.55
 - Sandwich: 13.25
 - Pizza: 22.35

3) Compute:
- taxAmount = mealCost *(taxPercent/100)
- tipAmount = mealCost *(tipPercent/100)
- total = mealCost + taxAmount + tipAmount

4) Output requirements:
     Part (a): display meal cost, tax, tip, total.
     Part (b): modify so STDERR outputs only the tip, leave STDOUT as is.
       => We'll print:
          - Meal + meal cost + tax + total to STDOUT
          - Tip line ONLY to STDERR

 5) Make output friendly:
     - Print selected meal name
     - Show amounts to 2 decimals

 6) Validate inputs:
     - percentages must be >= 0

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <string.h>

typedef struct{
    const char *name;
    double price;
} Meal;

static int parse_double(const char *s, double *out) {
    if (s == NULL || out == NULL) return 0;

    errno = 0;
    char *end = NULL;
    double val = strtod(s, &end);

    if (errno != 0) return 0;
    if (end == s) return 0;                 // no conversion
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return 0;            // trailing junk

    *out = val;
    return 1;
}

static int read_two_doubles_from_stdin(double *a, double *b) {
    if (!a || !b) return 0;
    if (scanf("%lf %lf", a, b) != 2) return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    // Meal options (fixed list)
    Meal meals[] = {
        {"Salad", 9.95},
        {"Soup", 4.55},
        {"Sandwich", 13.25},
        {"Pizza", 22.35}
    };
    const int mealCount = (int)(sizeof(meals) / sizeof(meals[0]));

    // Get tax% and tip%
    double taxPercent = 0.0;
    double tipPercent = 0.0;

    if (argc >= 3) {
        if (!parse_double(argv[1], &taxPercent) || !parse_double(argv[2], &tipPercent)) {
            fprintf(stderr, "Error: invalid percentages.\n");
            fprintf(stderr, "Usage: %s <taxPercent> <tipPercent>\n", argv[0]);
            fprintf(stderr, "   or: echo \"<taxPercent> <tipPercent>\" | %s\n", argv[0]);
            return 1;
        }
    } else {
        // Fallback to STDIN (supports piping via echo)
        if (!read_two_doubles_from_stdin(&taxPercent, &tipPercent)) {
            fprintf(stderr, "Error: expected two numbers for tax%% and tip%%.\n");
            fprintf(stderr, "Usage: %s <taxPercent> <tipPercent>\n", argv[0]);
            fprintf(stderr, "   or: echo \"<taxPercent> <tipPercent>\" | %s\n", argv[0]);
            return 1;
        }
    }

    if (taxPercent < 0.0 || tipPercent < 0.0) {
        fprintf(stderr, "Error: percentages must be non-negative.\n");
        return 1;
    }

    // Randomly pick a meal
    srand((unsigned)time(NULL));
    int idx = rand() % mealCount;

    const char *mealName = meals[idx].name;
    double mealCost = meals[idx].price;

    // Compute amounts
    double taxAmount = mealCost * (taxPercent / 100.0);
    double tipAmount = mealCost * (tipPercent / 100.0);
    double totalBill = mealCost + taxAmount + tipAmount;

    // STDOUT: keep as the main output 
    printf("Meal selected: %s\n", mealName);
    printf("Meal cost:     $%.2f\n", mealCost);
    printf("Tax (%.2f%%):   $%.2f\n", taxPercent, taxAmount);
    printf("Total bill:    $%.2f\n", totalBill);

    // STDERR: tip only 
    fprintf(stderr, "Tip (%.2f%%):   $%.2f\n", tipPercent, tipAmount);

    return 0;
}