#include <stdio.h>

int main()
{
    int slots[5] = {0};
    int vehicle, i;

    printf("Parking Slot Allocation\n");

    for(i = 0; i < 5; i++)
    {
        printf("\nEnter vehicle number: ");
        scanf("%d", &vehicle);

        if(slots[i] == 0)
        {
            slots[i] = vehicle;
            printf("Vehicle %d allocated to Slot %d\n",
                   vehicle, i + 1);
        }
    }

    printf("\nParking Status:\n");

    for(i = 0; i < 5; i++)
    {
        printf("Slot %d : %d\n", i + 1, slots[i]);
    }

    return 0;
}
