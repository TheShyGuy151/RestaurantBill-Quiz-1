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
