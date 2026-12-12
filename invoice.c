/* ================================================================
   TECHPARTS KENYA — INVOICE GENERATOR
   CAT 2: C Programming for Engineers
   Concepts: printf, scanf, variables, operators, control
             statements, loops, arrays, structures, functions
   ================================================================ */

#include <stdio.h>
#include <string.h>

/* ---- CONSTANTS ---- */
#define MAX_ITEMS  10       /* Maximum number of items allowed     */
#define TAX_RATE   0.16f    /* Kenya VAT rate: 16%                 */

/* ================================================================
   STRUCTURES
   ================================================================ */

/* Structure 1: Holds all customer information */
struct Customer {
    char name[50];
    char phone[20];
    char address[100];
    char email[50];
};

/* Structure 2: Holds a single invoice line item */
struct Item {
    char  name[30];
    int   quantity;
    float unitPrice;
    float subtotal;
};

/* ================================================================
   FUNCTION PROTOTYPES (declarations)
   ================================================================ */
void  printCompanyHeader();
void  printSeparator();
void  getCustomerDetails(struct Customer *c);
int   getItemDetails(struct Item items[]);
float calculateSubtotal(struct Item items[], int count);
float applyDiscount(float subtotal, float *discountAmount);
void  printInvoice(struct Customer c, struct Item items[], int count);
void  printFooter();

/* ================================================================
   MAIN FUNCTION
   ================================================================ */
int main()
{
    struct Customer customer;         /* Customer variable (struct) */
    struct Item     items[MAX_ITEMS]; /* Array of items (max 10)    */
    int             itemCount;        /* Number of items entered    */

    printCompanyHeader();             /* Display company banner     */
    getCustomerDetails(&customer);    /* Collect customer info      */
    itemCount = getItemDetails(items);/* Collect item info          */
    printInvoice(customer, items, itemCount); /* Print invoice      */
    printFooter();                    /* Display footer message     */

    return 0;
}

/* ================================================================
   FUNCTION 1: printCompanyHeader
   Prints the company banner at the top of the screen
   ================================================================ */
void printCompanyHeader()
{
    printf("\n");
    printf("============================================================\n");
    printf("         TECHPARTS KENYA — INVOICE GENERATOR               \n");
    printf("     Moi Avenue, Nairobi | Tel: +254 712 345 678           \n");
    printf("     Email: sales@techpartskenya.co.ke                     \n");
    printf("     PIN: P051234567X | VAT Reg: 101234567                 \n");
    printf("============================================================\n");
    printf("\n");
}

/* ================================================================
   FUNCTION 2: printSeparator
   Prints a dashed divider line for visual formatting
   ================================================================ */
void printSeparator()
{
    printf("------------------------------------------------------------\n");
}

/* ================================================================
   FUNCTION 3: getCustomerDetails
   Reads customer information from the keyboard using scanf.
   Uses a pointer so changes reflect back in main().
   ================================================================ */
void getCustomerDetails(struct Customer *c)
{
    printf("==================== CUSTOMER DETAILS ====================\n");

    printf("Enter Customer Name     : ");
    scanf(" %49[^\n]", c->name);

    printf("Enter Customer Phone    : ");
    scanf(" %19[^\n]", c->phone);

    printf("Enter Customer Address  : ");
    scanf(" %99[^\n]", c->address);

    printf("Enter Customer Email    : ");
    scanf(" %49[^\n]", c->email);

    printf("\n");
}

/* ================================================================
   FUNCTION 4: getItemDetails
   Reads item information from the keyboard into an array of Items.
   Returns the number of items entered.
   ================================================================ */
int getItemDetails(struct Item items[])
{
    int count;
    int i;

    printf("===================== ITEM DETAILS =======================\n");
    printf("How many items to invoice? (1 to %d): ", MAX_ITEMS);
    scanf("%d", &count);

    /* Control statement: validate item count */
    if (count < 1 || count > MAX_ITEMS)
    {
        printf("Invalid number. Defaulting to 1 item.\n");
        count = 1;
    }

    /* Loop: collect details for each item */
    for (i = 0; i < count; i++)
    {
        printf("\n--- Item %d of %d ---\n", i + 1, count);

        printf("  Item Name        : ");
        scanf(" %29[^\n]", items[i].name);

        printf("  Quantity         : ");
        scanf("%d", &items[i].quantity);

        printf("  Unit Price (KES) : ");
        scanf("%f", &items[i].unitPrice);

        /* Operator: calculate subtotal per item (quantity × unit price) */
        items[i].subtotal = items[i].quantity * items[i].unitPrice;
    }

    return count;
}

/* ================================================================
   FUNCTION 5: calculateSubtotal
   Loops through all items and sums their subtotals.
   Returns the total before discount and tax.
   ================================================================ */
float calculateSubtotal(struct Item items[], int count)
{
    float total = 0.0f;
    int   i;

    /* Loop: accumulate all item subtotals */
    for (i = 0; i < count; i++)
    {
        total = total + items[i].subtotal;  /* += operator */
    }

    return total;
}

/* ================================================================
   FUNCTION 6: applyDiscount
   Applies a tiered discount using an else-if ladder.
   Discount rules:
     >= KES 100,000  →  15%
     >= KES  50,000  →  10%
     >= KES  20,000  →   5%
     <  KES  20,000  →   0% (no discount)
   Stores the discount amount via pointer and returns the rate (%).
   ================================================================ */
float applyDiscount(float subtotal, float *discountAmount)
{
    float discountRate;

    /* Control statement: else-if ladder for discount tiers */
    if (subtotal >= 100000.0f)
    {
        discountRate = 0.15f;   /* 15% discount */
    }
    else if (subtotal >= 50000.0f)
    {
        discountRate = 0.10f;   /* 10% discount */
    }
    else if (subtotal >= 20000.0f)
    {
        discountRate = 0.05f;   /* 5%  discount */
    }
    else
    {
        discountRate = 0.0f;    /* No discount  */
    }

    /* Operator: calculate discount amount */
    *discountAmount = subtotal * discountRate;

    return discountRate * 100.0f;  /* Return as percentage e.g. 15.0 */
}

/* ================================================================
   FUNCTION 7: printInvoice
   Assembles and prints the complete formatted invoice.
   ================================================================ */
void printInvoice(struct Customer c, struct Item items[], int count)
{
    int   i;
    float subtotal;
    float discountAmount;
    float discountPercent;
    float afterDiscount;
    float taxAmount;
    float grandTotal;

    /* ---- INVOICE HEADER ---- */
    printf("\n");
    printf("============================================================\n");
    printf("                    TAX INVOICE                             \n");
    printf("============================================================\n");

    /* ---- CUSTOMER SECTION ---- */
    printf("BILL TO:\n");
    printf("  Name    : %s\n", c.name);
    printf("  Phone   : %s\n", c.phone);
    printf("  Address : %s\n", c.address);
    printf("  Email   : %s\n", c.email);

    printSeparator();

    /* ---- ITEMS TABLE HEADER ---- */
    printf("%-4s %-22s %5s %12s %12s\n",
           "No.", "Description", "Qty", "Unit(KES)", "Total(KES)");
    printSeparator();

    /* Loop: print each item row */
    for (i = 0; i < count; i++)
    {
        printf("%-4d %-22s %5d %12.2f %12.2f\n",
               i + 1,
               items[i].name,
               items[i].quantity,
               items[i].unitPrice,
               items[i].subtotal);
    }

    printSeparator();

    /* ---- CALCULATIONS ---- */
    subtotal        = calculateSubtotal(items, count);
    discountPercent = applyDiscount(subtotal, &discountAmount);
    afterDiscount   = subtotal - discountAmount;   /* subtraction operator */
    taxAmount       = afterDiscount * TAX_RATE;    /* multiplication operator */
    grandTotal      = afterDiscount + taxAmount;   /* addition operator */

    /* ---- TOTALS SECTION ---- */
    printf("%-46s %12.2f\n", "SUBTOTAL (KES):", subtotal);

    /* Control statement: only show discount line if discount was applied */
    if (discountAmount > 0)
    {
        printf("%-46s %11.0f%%\n", "DISCOUNT RATE:", discountPercent);
        printf("%-46s %12.2f\n",  "DISCOUNT AMOUNT (KES):", discountAmount);
    }
    else
    {
        printf("%-46s %12s\n", "DISCOUNT:", "NIL");
    }

    printf("%-46s %12.2f\n", "AMOUNT AFTER DISCOUNT (KES):", afterDiscount);
    printf("%-46s %12.2f\n", "VAT @ 16% (KES):", taxAmount);

    printSeparator();

    printf("%-46s %12.2f\n", "GRAND TOTAL (KES):", grandTotal);
    printf("============================================================\n");

    /* Control statement: payment status message */
    printf("\nPAYMENT STATUS  : ");
    if (grandTotal > 0)
    {
        printf("AMOUNT DUE — KES %.2f\n", grandTotal);
    }
    else
    {
        printf("NO AMOUNT DUE\n");
    }
}

/* ================================================================
   FUNCTION 8: printFooter
   Prints the closing thank-you and payment instructions.
   ================================================================ */
void printFooter()
{
    printf("\n");
    printf("============================================================\n");
    printf("  Thank you for choosing TechParts Kenya!                   \n");
    printf("  Payment Terms : Net 30 Days from Invoice Date             \n");
    printf("  Bank          : KCB Bank Kenya                            \n");
    printf("  Account No    : 1234567890  |  Branch: Nairobi CBD        \n");
    printf("  Swift Code    : KCBLKENX                                  \n");
    printf("  Queries?  support@techpartskenya.co.ke | +254 712 345 678 \n");
    printf("============================================================\n");
    printf("             ** THIS IS A COMPUTER-GENERATED INVOICE **     \n");
    printf("============================================================\n\n");
}
