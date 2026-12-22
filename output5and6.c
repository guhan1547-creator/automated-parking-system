#include <stdio.h>
#include <string.h>
#include <time.h>

#define TOTAL_SLOTS 10
#define FEE_PER_HOUR 20
#define MAX_RECORDS 50
#define REPORT_FILE "daily_report.txt"

// Daily parking records
char vehicleNumbers[MAX_RECORDS][20];
int slotNumbers[MAX_RECORDS];
int entryHours[MAX_RECORDS];
int entryMinutes[MAX_RECORDS];
int exitHours[MAX_RECORDS];
int exitMinutes[MAX_RECORDS];
int durations[MAX_RECORDS];     // Duration in minutes
int chargedHours[MAX_RECORDS];
int fees[MAX_RECORDS];

int slotUsed[TOTAL_SLOTS] = {0}; // Tracks unique slots used today
int recordCount = 0;
int totalRevenue = 0;
int totalMinutes = 0;

// Helper function to clear leftover input
void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // Discard invalid characters
    }
}

// Helper function to read valid 24-hour time (HH MM)
void readTime(const char label[], int *hour, int *minute)
{
    while (1)
    {
        printf("Enter %s Time (HH MM, 24-hour format): ", label);
        if (scanf("%d %d", hour, minute) == 2 &&
            *hour >= 0 && *hour <= 23 &&
            *minute >= 0 && *minute <= 59)
        {
            clearInputBuffer();
            break;
        }
        clearInputBuffer();
        printf("Invalid time! Hour must be 0-23 and Minute must be 0-59.\n");
    }
}

// Helper function to calculate duration in minutes
int calculateDurationMinutes(int inH, int inM, int outH, int outM)
{
    int entryTotal = inH * 60 + inM;
    int exitTotal = outH * 60 + outM;

    if (exitTotal < entryTotal)
    {
        return -1;
    }

    return exitTotal - entryTotal;
}

// Helper function to calculate billable hours (min 1 hour, rounded up)
int calculateBillableHours(int durationMins)
{
    int hours;

    if (durationMins == 0)
    {
        return 1;
    }

    hours = durationMins / 60;
    if (durationMins % 60 != 0)
    {
        hours++;
    }

    return hours;
}

// Helper function to get today's date as YYYY-MM-DD
void getTodayDate(char buffer[], int size)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    snprintf(buffer, size, "%04d-%02d-%02d",
             t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}

// OUTPUT 5: Calculate parking charges based on parking duration
void calculateParkingCharge()
{
    char number[20];
    int slot;
    int inH, inM, outH, outM;
    int durationMins, hours, fee;

    if (recordCount >= MAX_RECORDS)
    {
        printf("\nERROR: Daily record limit (%d) reached!\n", MAX_RECORDS);
        return;
    }

    printf("\n----- CALCULATE PARKING CHARGE -----\n");

    printf("Enter vehicle number plate: ");
    if (scanf("%19s", number) != 1)
    {
        clearInputBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearInputBuffer();

    // Read parking slot number
    while (1)
    {
        printf("Enter allocated slot number (1-%d): ", TOTAL_SLOTS);
        if (scanf("%d", &slot) == 1 && slot >= 1 && slot <= TOTAL_SLOTS)
        {
            clearInputBuffer();
            break;
        }
        clearInputBuffer();
        printf("Invalid slot! Please enter a number between 1 and %d.\n", TOTAL_SLOTS);
    }

    // Read entry and exit times
    readTime("Entry", &inH, &inM);
    readTime("Exit", &outH, &outM);

    durationMins = calculateDurationMinutes(inH, inM, outH, outM);
    while (durationMins < 0)
    {
        printf("ERROR: Exit time cannot be earlier than entry time (%02d:%02d)!\n", inH, inM);
        readTime("Exit", &outH, &outM);
        durationMins = calculateDurationMinutes(inH, inM, outH, outM);
    }

    // Calculate billable hours and fee
    hours = calculateBillableHours(durationMins);
    fee = hours * FEE_PER_HOUR;

    // Save record for daily report
    strcpy(vehicleNumbers[recordCount], number);
    slotNumbers[recordCount] = slot;
    entryHours[recordCount] = inH;
    entryMinutes[recordCount] = inM;
    exitHours[recordCount] = outH;
    exitMinutes[recordCount] = outM;
    durations[recordCount] = durationMins;
    chargedHours[recordCount] = hours;
    fees[recordCount] = fee;
    recordCount++;

    slotUsed[slot - 1] = 1;
    totalRevenue += fee;
    totalMinutes += durationMins;

    // Print parking bill
    printf("\n========== PARKING BILL ==========\n");
    printf("Vehicle Number : %s\n", number);
    printf("Slot Number    : %d\n", slot);
    printf("Entry Time     : %02d:%02d\n", inH, inM);
    printf("Exit Time      : %02d:%02d\n", outH, outM);
    printf("Duration       : %d hr(s) %d min(s) (%d mins)\n",
           durationMins / 60, durationMins % 60, durationMins);
    printf("Charged Hours  : %d hr(s) (Min 1 hr, rounded up)\n", hours);
    printf("Rate Per Hour  : Rs. %d\n", FEE_PER_HOUR);
    printf("----------------------------------\n");
    printf("Total Fee      : Rs. %d\n", fee);
    printf("==================================\n");
}

// OUTPUT 6: Generate daily parking utilization report
void generateDailyReport()
{
    FILE *fp;
    char dateStr[20];
    int i;
    int uniqueSlotsUsed = 0;
    double utilizationPercent;
    double averageDuration = 0.0;

    getTodayDate(dateStr, sizeof(dateStr));

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotUsed[i] == 1)
        {
            uniqueSlotsUsed++;
        }
    }

    utilizationPercent = ((double)uniqueSlotsUsed / TOTAL_SLOTS) * 100.0;

    if (recordCount > 0)
    {
        averageDuration = (double)totalMinutes / recordCount;
    }

    // Print report on screen
    printf("\n=========== DAILY PARKING UTILIZATION REPORT ===========\n");
    printf("Date                   : %s\n", dateStr);
    printf("Total Parking Slots    : %d\n", TOTAL_SLOTS);
    printf("Unique Slots Used      : %d / %d\n", uniqueSlotsUsed, TOTAL_SLOTS);
    printf("Slot Utilization Rate  : %.1f%%\n", utilizationPercent);
    printf("Total Vehicles Billed  : %d\n", recordCount);
    printf("Average Duration       : %.1f mins\n", averageDuration);
    printf("Total Revenue          : Rs. %d\n", totalRevenue);
    printf("--------------------------------------------------------\n");

    if (recordCount == 0)
    {
        printf("No parking records entered yet today.\n");
    }
    else
    {
        printf("%-4s %-5s %-12s %-6s %-6s %-6s %-4s %-6s\n",
               "No.", "Slot", "Vehicle", "Entry", "Exit", "Mins", "Hrs", "Fee");
        printf("--------------------------------------------------------\n");

        for (i = 0; i < recordCount; i++)
        {
            printf("%-4d S%-4d %-12s %02d:%02d  %02d:%02d  %-6d %-4d Rs.%d\n",
                   i + 1,
                   slotNumbers[i],
                   vehicleNumbers[i],
                   entryHours[i], entryMinutes[i],
                   exitHours[i], exitMinutes[i],
                   durations[i],
                   chargedHours[i],
                   fees[i]);
        }
    }

    printf("========================================================\n");

    // Save report to file
    fp = fopen(REPORT_FILE, "w");
    if (fp == NULL)
    {
        printf("WARNING: Could not save report to '%s'.\n", REPORT_FILE);
        return;
    }

    fprintf(fp, "=========== DAILY PARKING UTILIZATION REPORT ===========\n");
    fprintf(fp, "Date                   : %s\n", dateStr);
    fprintf(fp, "Total Parking Slots    : %d\n", TOTAL_SLOTS);
    fprintf(fp, "Unique Slots Used      : %d / %d\n", uniqueSlotsUsed, TOTAL_SLOTS);
    fprintf(fp, "Slot Utilization Rate  : %.1f%%\n", utilizationPercent);
    fprintf(fp, "Total Vehicles Billed  : %d\n", recordCount);
    fprintf(fp, "Average Duration       : %.1f mins\n", averageDuration);
    fprintf(fp, "Total Revenue          : Rs. %d\n", totalRevenue);
    fprintf(fp, "--------------------------------------------------------\n");

    if (recordCount == 0)
    {
        fprintf(fp, "No parking records entered yet today.\n");
    }
    else
    {
        fprintf(fp, "%-4s %-5s %-12s %-6s %-6s %-6s %-4s %-6s\n",
                "No.", "Slot", "Vehicle", "Entry", "Exit", "Mins", "Hrs", "Fee");
        fprintf(fp, "--------------------------------------------------------\n");

        for (i = 0; i < recordCount; i++)
        {
            fprintf(fp, "%-4d S%-4d %-12s %02d:%02d  %02d:%02d  %-6d %-4d Rs.%d\n",
                    i + 1,
                    slotNumbers[i],
                    vehicleNumbers[i],
                    entryHours[i], entryMinutes[i],
                    exitHours[i], exitMinutes[i],
                    durations[i],
                    chargedHours[i],
                    fees[i]);
        }
    }

    fprintf(fp, "========================================================\n");
    fclose(fp);

    printf("Report saved to '%s'.\n", REPORT_FILE);
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== PARKING BILLING & DAILY REPORT =====\n");
        printf("1. Calculate Parking Charge (Output 5)\n");
        printf("2. Generate Daily Utilization Report (Output 6)\n");
        printf("3. Exit Program\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("Invalid input! Please enter 1, 2, or 3.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
            case 1:
                calculateParkingCharge();
                break;

            case 2:
                generateDailyReport();
                break;

            case 3:
                printf("\nSaving daily report before exit...\n");
                generateDailyReport();
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice! Please enter 1, 2, or 3.\n");
        }
    }
}
