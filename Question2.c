#include <stdio.h>

#define MAX_INVENTORY 5
int codes[MAX_INVENTORY] = {101, 102, 103, 104, 105};
int stock[MAX_INVENTORY] = {20, 15, 10, 8, 12};
int price[MAX_INVENTORY] = {100, 150, 200, 250, 300};

#define MAX_CART 20
int cartCodes[MAX_CART];
int cartQty[MAX_CART];
int cartCount = 0;

char name[50];
long cnic;

void customerInfo();
void displayInventory();
void addToCart();
float calculateBill();
float process_discount(float total, int *discountApplied);
void showInvoice(float total, float finalTotal, int discountApplied);

int main()
{
    int choice;

    printf("____SUPERMARKET MENU____\n");

    while (1)
    {
        printf("\n");
        printf("1. Enter Customer Info\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill (Quick Check)\n");
        printf("5. Show Invoice (Finalize Sale)\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 3 && name[0] == '\0')
        {
            printf("\nALERT: Please enter Customer Info (Option 1) before starting a sale.\n");
            continue;
        }

        float total, finalTotal;
        int discountApplied;

        switch (choice)
        {
        case 1:
            customerInfo();
            break;
        case 2:
            displayInventory();
            break;
        case 3:
            addToCart();
            break;
        case 4:
            total = calculateBill();
            if (total == 0)
            {
                printf("\nCart is empty.\n");
                break;
            }
            finalTotal = process_discount(total, &discountApplied);
            printf("\nTotal Bill (without discount):\t%.2f PKR", total);
            printf("\nFinal Bill (after promo check):\t%.2f PKR\n", finalTotal);
            break;
        case 5:
            total = calculateBill();
            if (total == 0)
            {
                printf("\nCart is empty. Cannot generate invoice.\n");
                break;
            }
            finalTotal = process_discount(total, &discountApplied);
            showInvoice(total, finalTotal, discountApplied);
            break;
        case 6:
            printf("\nExiting system; Goodbye.\n");
            return 0;
        default:
            printf("\nInvalid choice. Try again.\n");
        }
    }

    return 0;
}

void customerInfo()
{
    printf("\n___CUSTOMER INFO___\n");
    printf("Enter customer name: ");
    scanf(" %49[^\n]", name);
    printf("Enter CNIC number: ");
    while (getchar() != '\n')
        ;
    scanf("%ld", &cnic);
    printf("Customer info saved: %s, CNIC: %ld\n", name, cnic);
}

void displayInventory()
{
    printf("\n___INVENTORY STOCK___\n");
    printf("Product Code\tStock\tPrice (PKR)\n");
    printf("____________________________________\n");
    for (int i = 0; i < MAX_INVENTORY; i++)
    {
        printf("%d\t\t%d\t%d\n", codes[i], stock[i], price[i]);
    }
    printf("__________________________________\n");
}

void addToCart()
{
    int code, qty, found = 0;

    printf("\n___ ADD ITEM TO CART ___\n");

    if (cartCount >= MAX_CART)
    {
        printf("Error: Cart is full.\n");
        return;
    }

    printf("Enter product code: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    if (qty <= 0)
    {
        printf("Error: Quantity must be positive.\n");
        return;
    }

    for (int i = 0; i < MAX_INVENTORY; i++)
    {
        if (codes[i] == code)
        {
            found = 1;
            if (stock[i] >= qty)
            {
                stock[i] -= qty;

                cartCodes[cartCount] = code;
                cartQty[cartCount] = qty;
                cartCount++;

                printf("Item %d added to cart. Remaining stock: %d\n", code, stock[i]);
            }
            else
            {
                printf("Not enough stock available. Current stock: %d\n", stock[i]);
            }
            break;
        }
    }

    if (!found)
    {
        printf("Invalid product code.\n");
    }
}

float calculateBill()
{
    float total = 0;
    for (int i = 0; i < cartCount; i++)
    {
        for (int j = 0; j < MAX_INVENTORY; j++)
        {
            if (cartCodes[i] == codes[j])
            {
                total += (float)price[j] * cartQty[i];
                break;
            }
        }
    }
    return total;
}

float process_discount(float total, int *discountApplied)
{
    char ans;
    float finalTotal = total;
    *discountApplied = 0;

    printf("\nDo you have promo code Eid2025? (Y/N): ");
    scanf(" %c", &ans);

    if (ans == 'Y' || ans == 'y')
    {
        finalTotal = total * 0.75;
        *discountApplied = 1;
        printf("25%% discount applied!\n");
    }
    else
    {
        printf("No discount applied.\n");
    }

    return finalTotal;
}

void showInvoice(float total, float finalTotal, int discountApplied)
{
    printf("\n\n============ INVOICE ============\n");
    printf("Customer Name: %s\n", name[0] != '\0' ? name : "N/A (Please enter info)");
    printf("CNIC: %ld\n", cnic);
    printf("_________________________________\n");

    printf("Cart Items:\n");
    for (int i = 0; i < cartCount; i++)
    {
        printf(" _ Code %d x %d\n", cartCodes[i], cartQty[i]);
    }
    printf("_________________________________\n");

    printf("Total (without discount):\t%.2f PKR\n", total);

    if (discountApplied)
    {
        float discount_amount = total - finalTotal;
        printf("Discount Applied (25%%):\t_%.2f PKR\n", discount_amount);
        printf("Promo Code 'Eid2025' Used\n");
    }

    printf("_________________________________\n");
    printf("FINAL BILL:\t\t\t%.2f PKR\n", finalTotal);
    printf("=================================\n");
}
