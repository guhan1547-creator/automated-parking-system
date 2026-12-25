#include <stdio.h>
#include <string.h>
#include <time.h>

#define TOTAL_SLOTS 10
#define FEE_PER_HOUR 20
#define MAX_RECORDS 50
#define REPORT_FILE "daily_report.txt"

// Active parking lot state (Outputs 1, 2, 3 & 4)
char activeVehicles[TOTAL_SLOTS][20];
int slotOccupied[TOTAL_SLOTS] = {0};   // 0 = Available, 1 = Occupied
time_t entryTimes[TOTAL_SLOTS];

// Daily parking records (Outputs 5 & 6)
char reportVehicles[MAX_RECORDS][20];
int slotNumbers[MAX_RECORDS];
int entryHours[MAX_RECORDS];
int entryMinutes[MAX_RECORDS];
int exitHours[MAX_RECORDS];
int exitMinutes[MAX_RECORDS];
int durations[MAX_RECORDS];            // Duration in minutes
int chargedHours[MAX_RECORDS];
int fees[MAX_RECORDS];

int slotUsed[TOTAL_SLOTS] = {0};       // Tracks unique slots used today
int recordCount = 0;
int totalRevenue = 0;
int totalMinutes = 0;

// Helper function to clear leftover input
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        // Discard remaining characters
    }
}

// Helper function to read valid 24-hour time (HH MM)
int readTime(const char label[], int *hour, int *minute)
{
    int result;

    while (1)
    {
        printf("Enter %s Time (HH MM, 24-hour format): ", label);
        result = scanf("%d %d", hour, minute);
        if (result == EOF)
        {
            return 0;
        }
        if (result == 2 &&
            *hour >= 0 && *hour <= 23 &&
            *minute >= 0 && *minute <= 59)
        {
            clearInputBuffer();
            return 1;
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

    if (durationMins <= 0)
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

// Helper function to calculate billable hours from seconds (min 1 hour, rounded up)
int calculateBillableHoursFromSeconds(long durationSecs)
{
    int hours;

    if (durationSecs <= 0)
    {
        return 1;
    }

    hours = (int)(durationSecs / 3600);
    if (durationSecs % 3600 != 0)
    {
        hours++;
    }

    return hours;
}

// Helper function to get today's date as YYYY-MM-DD
void getTodayDate(char buffer[], size_t size)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    if (t != NULL)
    {
        snprintf(buffer, size, "%04d-%02d-%02d",
                 t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
    }
    else
    {
        snprintf(buffer, size, "UNKNOWN");
    }
}

// Helper function to store a completed parking session for the daily report
void addDailyRecord(const char number[], int slot,
                    int inH, int inM, int outH, int outM,
                    int durationMins, int hours, int fee)
{
    slotUsed[slot - 1] = 1;

    if (recordCount >= MAX_RECORDS)
    {
        printf("WARNING: Daily record limit (%d) reached; record not added to report.\n",
               MAX_RECORDS);
        return;
    }

    strncpy(reportVehicles[recordCount], number, sizeof(reportVehicles[recordCount]) - 1);
    reportVehicles[recordCount][sizeof(reportVehicles[recordCount]) - 1] = '\0';
    slotNumbers[recordCount] = slot;
    entryHours[recordCount] = inH;
    entryMinutes[recordCount] = inM;
    exitHours[recordCount] = outH;
    exitMinutes[recordCount] = outM;
    durations[recordCount] = durationMins;
    chargedHours[recordCount] = hours;
    fees[recordCount] = fee;

    recordCount++;
    totalRevenue += fee;
    totalMinutes += durationMins;
}

// Search for an active parked vehicle by number plate
int findVehicle(const char number[])
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1 && strcmp(activeVehicles[i], number) == 0)
        {
            return i;
        }
    }

    return -1;
}

// OUTPUT 1 & 2: Display parking slot summary and individual slot allocation status
void displayParkingSummary(void)
{
    int i;
    int occupied = 0;
    int available;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1)
        {
            occupied++;
        }
    }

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
            printf("Slot %-2d : OCCUPIED - %s\n", i + 1, activeVehicles[i]);
        }
        else
        {
            printf("Slot %-2d : AVAILABLE\n", i + 1);
        }
    }
    printf("==================================\n");
}

// OUTPUT 2 & 3: Vehicle entry, slot allocation, and duplicate prevention
void vehicleEntry(void)
{
    char number[20];
    int i;
    int slot = -1;

    printf("\nEnter vehicle number plate: ");
    if (scanf("%19s", number) != 1)
    {
        clearInputBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearInputBuffer();

    // Prevent duplicate vehicle entry
    if (findVehicle(number) != -1)
    {
        printf("\nERROR: Vehicle %s is already parked!\n", number);
        return;
    }

    // Find the first available slot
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
        printf("\nParking is FULL! No slots available.\n");
        return;
    }

    // Allocate slot and record system entry time
    strcpy(activeVehicles[slot], number);
    slotOccupied[slot] = 1;
    slotUsed[slot] = 1;
    time(&entryTimes[slot]);

    printf("\nVehicle successfully parked!\n");
    printf("Vehicle Number : %s\n", number);
    printf("Allocated Slot : %d\n", slot + 1);
    printf("Entry Time     : %s", ctime(&entryTimes[slot]));
}

// OUTPUT 4: Vehicle exit, automatic time tracking, parking bill, and slot release
void vehicleExit(void)
{
    char number[20];
    int slot;
    time_t exitTime;
    struct tm entryTm;
    struct tm exitTm;
    struct tm *tmp;
    double durationSecs;
    int durationMins;
    int hours;
    int fee;

    printf("\nEnter vehicle number plate: ");
    if (scanf("%19s", number) != 1)
    {
        clearInputBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearInputBuffer();

    slot = findVehicle(number);
    if (slot == -1)
    {
        printf("\nERROR: Vehicle %s not found!\n", number);
        return;
    }

    // Record exit time and copy localtime structs safely
    time(&exitTime);
    tmp = localtime(&entryTimes[slot]);
    entryTm = *tmp;
    tmp = localtime(&exitTime);
    exitTm = *tmp;

    // Calculate duration and fee
    durationSecs = difftime(exitTime, entryTimes[slot]);
    if (durationSecs < 0)
    {
        durationSecs = 0;
    }
    durationMins = (int)(durationSecs / 60);
    hours = calculateBillableHoursFromSeconds((long)durationSecs);
    fee = hours * FEE_PER_HOUR;

    printf("\n========== PARKING BILL ==========\n");
    printf("Vehicle Number : %s\n", number);
    printf("Slot Number    : %d\n", slot + 1);
    printf("Entry Time     : %s", ctime(&entryTimes[slot]));
    printf("Exit Time      : %s", ctime(&exitTime));
    printf("Duration       : %.0f seconds (%d min(s))\n", durationSecs, durationMins);
    printf("Charged Hours  : %d hr(s) (Min 1 hr, rounded up)\n", hours);
    printf("Rate Per Hour  : Rs. %d\n", FEE_PER_HOUR);
    printf("----------------------------------\n");
    printf("Parking Fee    : Rs. %d\n", fee);
    printf("==================================\n");

    // Save completed session into daily utilization report
    addDailyRecord(number, slot + 1,
                   entryTm.tm_hour, entryTm.tm_min,
                   exitTm.tm_hour, exitTm.tm_min,
                   durationMins, hours, fee);

    // Release parking slot
    slotOccupied[slot] = 0;
    activeVehicles[slot][0] = '\0';

    printf("\nParking slot %d is now AVAILABLE.\n", slot + 1);
}

// OUTPUT 5: Manual parking charge calculation (24-hour HH MM format)
void calculateParkingCharge(void)
{
    char number[20];
    int slot;
    int inH, inM, outH, outM;
    int durationMins, hours, fee;
    int result;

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

    // Read allocated slot number
    while (1)
    {
        printf("Enter allocated slot number (1-%d): ", TOTAL_SLOTS);
        result = scanf("%d", &slot);
        if (result == EOF)
        {
            return;
        }
        if (result == 1 && slot >= 1 && slot <= TOTAL_SLOTS)
        {
            clearInputBuffer();
            break;
        }
        clearInputBuffer();
        printf("Invalid slot! Please enter a number between 1 and %d.\n", TOTAL_SLOTS);
    }

    // Read entry and exit times
    if (!readTime("Entry", &inH, &inM))
    {
        return;
    }
    if (!readTime("Exit", &outH, &outM))
    {
        return;
    }

    durationMins = calculateDurationMinutes(inH, inM, outH, outM);
    while (durationMins < 0)
    {
        printf("ERROR: Exit time cannot be earlier than entry time (%02d:%02d)!\n", inH, inM);
        if (!readTime("Exit", &outH, &outM))
        {
            return;
        }
        durationMins = calculateDurationMinutes(inH, inM, outH, outM);
    }

    hours = calculateBillableHours(durationMins);
    fee = hours * FEE_PER_HOUR;

    addDailyRecord(number, slot, inH, inM, outH, outM, durationMins, hours, fee);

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

// Helper to print the daily report to any output stream (stdout or file)
void writeDailyReport(FILE *out, const char dateStr[],
                      int currentlyOccupied, int uniqueSlotsUsed,
                      double utilizationPercent, double averageDuration)
{
    int i;

    fprintf(out, "\n=========== DAILY PARKING UTILIZATION REPORT ===========\n");
    fprintf(out, "Date                   : %s\n", dateStr);
    fprintf(out, "Total Parking Slots    : %d\n", TOTAL_SLOTS);
    fprintf(out, "Currently Occupied     : %d / %d\n", currentlyOccupied, TOTAL_SLOTS);
    fprintf(out, "Unique Slots Used      : %d / %d\n", uniqueSlotsUsed, TOTAL_SLOTS);
    fprintf(out, "Slot Utilization Rate  : %.1f%%\n", utilizationPercent);
    fprintf(out, "Total Vehicles Billed  : %d\n", recordCount);
    fprintf(out, "Average Duration       : %.1f mins\n", averageDuration);
    fprintf(out, "Total Revenue          : Rs. %d\n", totalRevenue);
    fprintf(out, "--------------------------------------------------------\n");

    if (recordCount == 0)
    {
        fprintf(out, "No completed billing records yet today.\n");
    }
    else
    {
        fprintf(out, "%-4s %-5s %-12s %-6s %-6s %-6s %-4s %-6s\n",
                "No.", "Slot", "Vehicle", "Entry", "Exit", "Mins", "Hrs", "Fee");
        fprintf(out, "--------------------------------------------------------\n");

        for (i = 0; i < recordCount; i++)
        {
            fprintf(out, "%-4d S%-4d %-12s %02d:%02d  %02d:%02d  %-6d %-4d Rs.%d\n",
                    i + 1,
                    slotNumbers[i],
                    reportVehicles[i],
                    entryHours[i], entryMinutes[i],
                    exitHours[i], exitMinutes[i],
                    durations[i],
                    chargedHours[i],
                    fees[i]);
        }
    }

    fprintf(out, "========================================================\n");
}

// OUTPUT 6: Generate daily parking utilization report (console + file)
void generateDailyReport(void)
{
    FILE *fp;
    char dateStr[20];
    int i;
    int currentlyOccupied = 0;
    int uniqueSlotsUsed = 0;
    double utilizationPercent;
    double averageDuration = 0.0;

    getTodayDate(dateStr, sizeof(dateStr));

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slotOccupied[i] == 1)
        {
            currentlyOccupied++;
        }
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

    writeDailyReport(stdout, dateStr, currentlyOccupied, uniqueSlotsUsed,
                     utilizationPercent, averageDuration);

    fp = fopen(REPORT_FILE, "w");
    if (fp == NULL)
    {
        printf("WARNING: Could not save report to '%s'.\n", REPORT_FILE);
        return;
    }

    writeDailyReport(fp, dateStr, currentlyOccupied, uniqueSlotsUsed,
                     utilizationPercent, averageDuration);
    fclose(fp);

    printf("Report saved to '%s'.\n", REPORT_FILE);
}

int main(void)
{
    int choice;
    int result;

    while (1)
    {
        printf("\n===== AUTOMATED PARKING MANAGEMENT SYSTEM =====\n");
        printf("1. Display Parking Slot Summary     (Output 1 & 2)\n");
        printf("2. Vehicle Entry                    (Output 3)\n");
        printf("3. Vehicle Exit & Parking Bill      (Output 4)\n");
        printf("4. Calculate Parking Charge (HH MM) (Output 5)\n");
        printf("5. Generate Daily Utilization Report(Output 6)\n");
        printf("6. Exit Program\n");
        printf("Enter your choice (1-6): ");

        result = scanf("%d", &choice);
        if (result == EOF)
        {
            printf("\nInput ended. Exiting program.\n");
            break;
        }
        if (result != 1)
        {
            clearInputBuffer();
            printf("Invalid input! Please enter a number between 1 and 6.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
            case 1:
                displayParkingSummary();
                break;

            case 2:
                vehicleEntry();
                break;

            case 3:
                vehicleExit();
                break;

            case 4:
                calculateParkingCharge();
                break;

            case 5:
                generateDailyReport();
                break;

            case 6:
                printf("\nSaving daily report before exit...\n");
                generateDailyReport();
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice! Please enter a number between 1 and 6.\n");
        }
    }

    return 0;
}
