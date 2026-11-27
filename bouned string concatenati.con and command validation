#include <stdio.h>
#include <string.h>

#define SIZE 32

/* Read a complete line safely */
int readLine(char str[], int size)
{
    int ch, i = 0, overflow = 0;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (i < size - 1)
            str[i++] = (char)ch;
        else
            overflow = 1;
    }

    str[i] = '\0';

    if (overflow)
        return 0;

    return 1;
}

/* Check whether the command is valid */
int validCommand(char command[])
{
    char token[SIZE];
    char extra;

    if (sscanf(command, " %31s %c", token, &extra) != 1)
        return 0;

    if (strcmp(token, "START") == 0 ||
        strcmp(token, "STOP") == 0 ||
        strcmp(token, "STATUS") == 0)
        return 1;

    return 0;
}

/* Safely construct acknowledgement */
int buildAck(char dest[], int capacity,
             char station[], char command[])
{
    char temp[SIZE];
    int required;

    required = strlen("ACK ") +
               strlen(station) +
               strlen(" ") +
               strlen(command);

    if (required >= capacity)
        return 0;

    strcpy(temp, "ACK ");
    strcat(temp, station);
    strcat(temp, " ");
    strcat(temp, command);

    strcpy(dest, temp);

    return 1;
}

int main()
{
    char station[SIZE];
    char command[SIZE];
    char ack[SIZE];

    printf("Enter station name: ");

    if (!readLine(station, SIZE))
    {
        printf("Station name too long\n");
        return 0;
    }

    printf("Enter command: ");

    if (!readLine(command, SIZE))
    {
        printf("Command too long\n");
        return 0;
    }

    if (!validCommand(command))
    {
        printf("Invalid command or unexpected tokens\n");
        return 0;
    }

    ack[0] = '\0';

    if (!buildAck(ack, SIZE, station, command))
    {
        printf("Acknowledgement exceeds buffer capacity\n");
        return 0;
    }

    printf("\nAcknowledgement: %s\n", ack);

    return 0;
}
