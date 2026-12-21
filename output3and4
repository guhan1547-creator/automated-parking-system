
#include <stdio.h>
#include <string.h>
#include <time.h>

#define TOTAL_SLOTS 10
#define FEE_PER_HOUR 20

// Parking records
char vehicleNumbers[TOTAL_SLOTS][20];
int slotOccupied[TOTAL_SLOTS] = {0};
time_t entryTimes[TOTAL_SLOTS];

// Function declarations
void vehicleEntry();
void vehicleExit();
void displayParking();
int findVehicle(char number[]);

// Search for a vehicle
int findVehicle(char number[])
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1 &&
            strcmp(vehicleNumbers[i], number) == 0)
        {
            return i;
        }
    }

    return -1;
}

// OUTPUT 3: Vehicle entry and duplicate prevention
void vehicleEntry()
{
    char number[20];
    int i, slot = -1;

    printf("\nEnter vehicle number plate: ");
    scanf("%19s", number);

    // Check duplicate vehicle
    if (findVehicle(number) != -1)
    {
        printf("\nERROR: Vehicle is already parked!\n");
        return;
    }

    // Find an available slot
    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 0)
        {
            slot = i;
            break;
        }
    }

    if (slot == -1)
    {
        printf("\nParking is FULL!\n");
        return;
    }

    // Allocate slot
    strcpy(vehicleNumbers[slot], number);
    slotOccupied[slot] = 1;

    // Automatically record entry time
    time(&entryTimes[slot]);

    printf("\nVehicle successfully parked!\n");
    printf("Vehicle Number: %s\n", number);
    printf("Allocated Slot: %d\n", slot + 1);

    printf("Entry Time: %s", ctime(&entryTimes[slot]));
}

// OUTPUT 4: Vehicle exit and parking fee
void vehicleExit()
{
    char number[20];
    int slot;
    time_t exitTime;
    double duration;
    int hours;
    int fee;

    printf("\nEnter vehicle number plate: ");
    scanf("%19s", number);

    // Search for vehicle
    slot = findVehicle(number);

    if (slot == -1)
    {
        printf("\nERROR: Vehicle not found!\n");
        return;
    }

    // Automatically record exit time
    time(&exitTime);

    // Calculate parking duration
    duration = difftime(exitTime, entryTimes[slot]);

    // Round up to the next complete hour
    hours = (int)(duration / 3600);

    if ((int)duration % 3600 != 0)
    {
        hours++;
    }

    if (hours == 0)
    {
        hours = 1;
    }

    // Calculate fee
    fee = hours * FEE_PER_HOUR;

    printf("\n========== PARKING BILL ==========\n");

    printf("Vehicle Number : %s\n", number);
    printf("Slot Number    : %d\n", slot + 1);

    printf("Entry Time     : %s", ctime(&entryTimes[slot]));
    printf("Exit Time      : %s", ctime(&exitTime));

    printf("Duration       : %.0f seconds\n", duration);
    printf("Charged Hours  : %d\n", hours);
    printf("Parking Fee    : Rs. %d\n", fee);

    printf("==================================\n");

    // Release parking slot
    slotOccupied[slot] = 0;
    strcpy(vehicleNumbers[slot], "");

    printf("\nParking slot %d is now AVAILABLE.\n", slot + 1);
}

// Display parking status
void displayParking()
{
    int i;

    printf("\n======= PARKING STATUS =======\n");

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1)
        {
            printf("Slot %d : OCCUPIED - %s\n",
                   i + 1, vehicleNumbers[i]);
        }
        else
        {
            printf("Slot %d : AVAILABLE\n", i + 1);
        }
    }
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== PARKING MANAGEMENT =====\n");
        printf("1. Vehicle Entry (Output 3)\n");
        printf("2. Vehicle Exit (Output 4)\n");
        printf("3. Display Parking Status\n");
        printf("4. Exit Program\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                vehicleEntry();
                break;

            case 2:
                vehicleExit();
                break;

            case 3:
                displayParking();
                break;

            case 4:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
