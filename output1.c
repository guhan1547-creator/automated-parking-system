#include <stdio.h>

#define TOTAL_SLOTS 10

// Parking slot status
// 0 = Available
// 1 = Occupied

int slotOccupied[TOTAL_SLOTS] = {0};

// Function to display parking details
void displayParkingSummary()
{
    int i;
    int occupied = 0;
    int available;

    // Count occupied slots
    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1)
        {
            occupied++;
        }
    }

    // Calculate available slots
    available = TOTAL_SLOTS - occupied;

    printf("\n===== PARKING SLOT SUMMARY =====\n");

    printf("Total Parking Slots     : %d\n", TOTAL_SLOTS);
    printf("Occupied Parking Slots  : %d\n", occupied);
    printf("Available Parking Slots : %d\n", available);

    printf("\n===== INDIVIDUAL SLOT STATUS =====\n");

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1)
        {
            printf("Slot %d : OCCUPIED\n", i + 1);
        }
        else
        {
            printf("Slot %d : AVAILABLE\n", i + 1);
        }
    }

    printf("=================================\n");
}

int main()
{
    displayParkingSummary();

    return 0;
}
