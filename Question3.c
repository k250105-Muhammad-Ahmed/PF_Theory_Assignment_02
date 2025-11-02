#include <stdio.h>
#define MAX 10
#define POWER_BIT 0
#define OVERLOAD_BIT 1
#define MAINTENANCE_BIT 2

int setBit(int num, int bit);
int clearBit(int num, int bit);
int checkBit(int num, int bit);
void updateSector(int grid[MAX][MAX], int rows, int cols);
void querySector(int grid[MAX][MAX], int rows, int cols);
void systemDiagnostic(int grid[MAX][MAX], int rows, int cols);

int main()
{
    int grid[MAX][MAX] = {0};
    int rows, cols, choice;

    printf("Enter number of rows: ");
    scanf("%d", &rows);
    printf("Enter number of columns: ");
    scanf("%d", &cols);

    while (1)
    {
        printf("\n1. Update Sector\n");
        printf("2. Query Sector\n");
        printf("3. System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            updateSector(grid, rows, cols);
        }
        else if (choice == 2)
        {
            querySector(grid, rows, cols);
        }
        else if (choice == 3)
        {
            systemDiagnostic(grid, rows, cols);
        }
        else if (choice == 4)
        {
            break;
        }
        else
        {
            printf("Invalid choice\n");
        }
    }
    return 0;
}

int setBit(int num, int bit)
{
    return num | (1 << bit);
}

int clearBit(int num, int bit)
{
    return num & (~(1 << bit));
}

int checkBit(int num, int bit)
{
    return (num >> bit) & 1;
}

void updateSector(int grid[MAX][MAX], int rows, int cols)
{
    int r, c, flag, action;
    printf("Enter row: ");
    scanf("%d", &r);
    printf("Enter column: ");
    scanf("%d", &c);
    printf("Enter flag (0=Power,1=Overload,2=Maintenance): ");
    scanf("%d", &flag);
    printf("Enter action (1=Set,0=Clear): ");
    scanf("%d", &action);

    if (r >= 0 && r < rows && c >= 0 && c < cols)
    {
        if (action == 1)
            grid[r][c] = setBit(grid[r][c], flag);
        else if (action == 0)
            grid[r][c] = clearBit(grid[r][c], flag);
    }
}

void querySector(int grid[MAX][MAX], int rows, int cols)
{
    int r, c;
    printf("Enter row: ");
    scanf("%d", &r);
    printf("Enter column: ");
    scanf("%d", &c);

    if (r >= 0 && r < rows && c >= 0 && c < cols)
    {
        printf("Power: %s\n", checkBit(grid[r][c], POWER_BIT) ? "ON" : "OFF");
        printf("Overload: %s\n", checkBit(grid[r][c], OVERLOAD_BIT) ? "YES" : "NO");
        printf("Maintenance: %s\n", checkBit(grid[r][c], MAINTENANCE_BIT) ? "YES" : "NO");
    }
}

void systemDiagnostic(int grid[MAX][MAX], int rows, int cols)
{
    int i, j;
    int overloadCount = 0, maintenanceCount = 0;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            if (checkBit(grid[i][j], OVERLOAD_BIT))
                overloadCount++;
            if (checkBit(grid[i][j], MAINTENANCE_BIT))
                maintenanceCount++;
        }
    }
    printf("Total Overloaded Sectors: %d\n", overloadCount);
    printf("Total Maintenance Sectors: %d\n", maintenanceCount);
}
