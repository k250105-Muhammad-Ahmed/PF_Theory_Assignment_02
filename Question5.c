#include <stdio.h>
#include <string.h>

void reverseString(char str[]);
void toggleBitsManual(char str[]);
void encodeMessage(char message[]);
void decodeMessage(char message[]);

int main()
{
    char message[200];
    int choice;

    while (1)
    {
        printf("\n___Message Encoder/Decoder___\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1)
        {
            printf("Enter message to encode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0';
            encodeMessage(message);
        }
        else if (choice == 2)
        {
            printf("Enter message to decode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0';
            decodeMessage(message);
        }
        else if (choice == 3)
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

void reverseString(char str[])
{
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void toggleBitsManual(char str[])
{
    int i;
    char TOGGLE_MASK = 18;
    for (i = 0; str[i] != '\0'; i++)
    {
        str[i] = str[i] ^ TOGGLE_MASK;
    }
}

void encodeMessage(char message[])
{
    reverseString(message);
    toggleBitsManual(message);
    printf("Encoded message: %s\n", message);
}

void decodeMessage(char message[])
{
    toggleBitsManual(message);
    reverseString(message);
    printf("Decoded message: %s\n", message);
}
