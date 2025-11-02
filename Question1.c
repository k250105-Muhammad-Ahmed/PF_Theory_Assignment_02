#include <stdio.h>
#include <string.h>

#define SIZE 100
#define LENGTH 50

int add_new_book(int isbns[], char titles[][LENGTH], float prices[], int quantities[], int size, int *current_count);
int process_a_sale(int isbns[], int quantities[], int current_count);
int generate_low_stock_report(int isbns[], char titles[][LENGTH], int quantities[], int current_count);

int main()
{
    int isbns[SIZE];
    char titles[SIZE][LENGTH];
    float prices[SIZE];
    int quantities[SIZE];

    int current_count = 0;
    int menu_choice = 0;

    while (menu_choice != 4)
    {
        printf("___Main Menu___\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &menu_choice);

        switch (menu_choice)
        {
        case 1:
            add_new_book(isbns, titles, prices, quantities, SIZE, &current_count);
            break;

        case 2:
            process_a_sale(isbns, quantities, current_count);
            break;

        case 3:
            generate_low_stock_report(isbns, titles, quantities, current_count);
            break;

        case 4:
            printf("\nExiting the system.\n");
            break;

        default:
            printf("\nInvalid choice. Please enter a number between 1 and 4.\n");
            break;
        }
    }
    return 0;
}

int add_new_book(int isbns[], char titles[][LENGTH], float prices[], int quantities[], int size, int *current_count)
{
    int isbn_input;
    int current_index = *current_count;

    if (current_index >= size)
    {
        printf("Inventory is full (Max %d books).\n", size);
        return -1;
    }

    printf("Enter ISBN (Integer): ");
    scanf("%d", &isbn_input);

    for (int i = 0; i < current_index; i++)
    {
        if (isbns[i] == isbn_input)
        {
            printf("Book with ISBN %d already exists.\n", isbn_input);
            return -1;
        }
    }

    isbns[current_index] = isbn_input;

    printf("Enter Title (Max %d chars): ", LENGTH - 1);
    getchar();
    scanf("%49[^\n]", titles[current_index]);

    printf("Enter Price: ");
    scanf("%f", &prices[current_index]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[current_index]);

    if (quantities[current_index] < 0)
    {
        printf("Quantity cannot be negative. Book not added.\n");
        return -1;
    }

    (*current_count)++;
    printf("\nBook %d: '%s' added to inventory.\n", isbn_input, titles[current_index]);

    return 0;
}

int process_a_sale(int isbns[], int quantities[], int current_count)
{
    int isbn_input, quantity_sold;
    int found_index = -1;

    printf("Enter ISBN of the book sold: ");
    scanf("%d", &isbn_input);

    for (int i = 0; i < current_count; i++)
    {
        if (isbns[i] == isbn_input)
        {
            found_index = i;
            break;
        }
    }

    if (found_index == -1)
    {
        printf("Error: Book with ISBN %d not found in inventory.\n", isbn_input);
        return -1;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &quantity_sold);

    if (quantity_sold <= 0)
    {
        printf("Quantity sold must be a positive number.\n");
        return -1;
    }

    if (quantity_sold > quantities[found_index])
    {
        printf("Out of stock. Cannot sell %d copies. Current stock: %d.\n",
               quantity_sold, quantities[found_index]);
        return -1;
    }

    quantities[found_index] -= quantity_sold;

    printf("\nSale successful for ISBN %d. New stock: %d.\n", isbn_input, quantities[found_index]);

    if (quantities[found_index] == 0)
    {
        printf("This book is now out of stock.\n");
    }

    return 0;
}

int generate_low_stock_report(int isbns[], char titles[][LENGTH], int quantities[], int current_count)
{
    int low_stock_found = 0;

    for (int i = 0; i < current_count; i++)
    {
        if (quantities[i] < 5)
        {
            printf("%d\t%d\t\t%s\n", isbns[i], quantities[i], titles[i]);
            low_stock_found++;
        }
    }

    if (low_stock_found == 0)
    {
        printf("No books currently below the low-stock threshold of 5.\n");
    }
    else
    {
        printf("Total low-stock items found: %d\n", low_stock_found);
    }

    return 0;
}
