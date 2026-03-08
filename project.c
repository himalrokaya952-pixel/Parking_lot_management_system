#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Vehicle
{
    char plate[20];
    char type[10];
    char owner[50];
    int slot;
    time_t entryTime;
};

int bikeSlots = 25;
int carSlots = 15;

void addVehicle();
void displayVehicles();
void searchVehicle();
void processExit();
void deleteRecord();
int plateExists(char plate[]);

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== Parking Lot Management System =====\n");
        printf("1. Add Vehicle Entry\n");
        printf("2. Display All Vehicles\n");
        printf("3. Search Vehicle\n");
        printf("4. Process Exit\n");
        printf("5. Delete Record\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1:
            addVehicle();
            break;
        case 2:
            displayVehicles();
            break;
        case 3:
            searchVehicle();
            break;
        case 4:
            processExit();
            break;
        case 5:
            deleteRecord();
            break;
        case 6:
            printf("All data saved successfully.\n");
            printf("Exiting program...\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
}

// Check duplicate plate number

int plateExists(char plate[])
{
    struct Vehicle v;
    FILE *fp = fopen("parking.txt", "rb");

    if (fp == NULL)
        return 0;

    while (fread(&v, sizeof(v), 1, fp))
    {
        if (strcmp(v.plate, plate) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add vehicle

void addVehicle()
{
    struct Vehicle v;
    FILE *fp = fopen("parking.txt", "ab");

    if (fp == NULL)
    {
        printf("File error!\n");
        return;
    }

    printf("\nAvailable Car Slots: %d\n", carSlots);
    printf("Available Bike Slots: %d\n", bikeSlots);

    printf("\nEnter vehicle type (Car/Bike): ");
    fgets(v.type, sizeof(v.type), stdin);
    v.type[strcspn(v.type, "\n")] = 0;

    if (strcmp(v.type, "Bike") == 0)
    {
        if (bikeSlots <= 0)
        {
            printf("No bike slots available!\n");
            fclose(fp);
            return;
        }
        v.slot = bikeSlots;
        bikeSlots--;
    }
    else if (strcmp(v.type, "Car") == 0)
    {
        if (carSlots <= 0)
        {
            printf("No car slots available!\n");
            fclose(fp);
            return;
        }
        v.slot = carSlots;
        carSlots--;
    }
    else
    {
        printf("Invalid vehicle type!\n");
        fclose(fp);
        return;
    }

    printf("Enter plate number: ");
    fgets(v.plate, sizeof(v.plate), stdin);
    v.plate[strcspn(v.plate, "\n")] = 0;

    if (plateExists(v.plate))
    {
        printf("Vehicle with this plate number is already parked!\n");
        fclose(fp);
        return;
    }

    printf("Enter owner name: ");
    fgets(v.owner, sizeof(v.owner), stdin);
    v.owner[strcspn(v.owner, "\n")] = 0;

    v.entryTime = time(NULL);

    fwrite(&v, sizeof(v), 1, fp);
    fclose(fp);

    printf("\nVehicle added successfully!\n");
    printf("Assigned Slot Number: %d\n", v.slot);
}

// Display vehicles

void displayVehicles()
{
    struct Vehicle v;
    int count = 0;

    FILE *fp = fopen("parking.txt", "rb");

    if (fp == NULL)
    {
        printf("\nNo vehicles are currently parked.\n");
        return;
    }

    printf("\n--- Parked Vehicles ---\n");

    while (fread(&v, sizeof(v), 1, fp))
    {
        count++;

        printf("\n============================\n");
        printf("Plate: %s\n", v.plate);
        printf("Type: %s\n", v.type);
        printf("Owner: %s\n", v.owner);
        printf("Slot: %d\n", v.slot);
        printf("Entry Time: %s", ctime(&v.entryTime));
    }

    if (count == 0)
        printf("\nNo vehicles are currently parked.\n");
    else
        printf("\nTotal Vehicles Parked: %d\n", count);

    fclose(fp);
}

// Search vehicle

void searchVehicle()
{
    struct Vehicle v;
    char plate[20];
    int found = 0;

    FILE *fp = fopen("parking.txt", "rb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter plate number to search: ");
    scanf("%s", plate);

    while (fread(&v, sizeof(v), 1, fp))
    {
        if (strcmp(v.plate, plate) == 0)
        {
            printf("\nVehicle Found!\n");
            printf("Type: %s\n", v.type);
            printf("Owner: %s\n", v.owner);
            printf("Slot: %d\n", v.slot);
            printf("Entry Time: %s", ctime(&v.entryTime));
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found!\n");

    fclose(fp);
}

// Process exit

void processExit()
{
    struct Vehicle v;
    char plate[20];
    int found = 0;

    FILE *fp = fopen("parking.txt", "rb");
    FILE *temp = fopen("temp.txt", "wb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter plate number for exit: ");
    scanf("%s", plate);

    while (fread(&v, sizeof(v), 1, fp))
    {
        if (strcmp(v.plate, plate) == 0)
        {
            found = 1;

            time_t exitTime = time(NULL);

            double duration = difftime(exitTime, v.entryTime);
            double hours = duration / 3600;

            double fee;

            if (strcmp(v.type, "Bike") == 0)
                fee = hours * 20;
            else
                fee = hours * 40;

            printf("\nVehicle Found!\n");
            printf("Parking Duration: %.2f hours\n", hours);
            printf("Total Fee: Rs. %.2f\n", fee);

            if (strcmp(v.type, "Bike") == 0)
                bikeSlots++;
            else
                carSlots++;
        }
        else
        {
            fwrite(&v, sizeof(v), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("parking.txt");
    rename("temp.txt", "parking.txt");

    if (!found)
        printf("Record not found!\n");
}

// Delete record

void deleteRecord()
{
    struct Vehicle v;
    char plate[20];
    int found = 0;

    FILE *fp = fopen("parking.txt", "rb");
    FILE *temp = fopen("temp.txt", "wb");

    if (fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter plate number to delete: ");
    scanf("%s", plate);

    while (fread(&v, sizeof(v), 1, fp))
    {
        if (strcmp(v.plate, plate) == 0)
        {
            found = 1;

            if (strcmp(v.type, "Bike") == 0)
                bikeSlots++;
            else
                carSlots++;
        }
        else
        {
            fwrite(&v, sizeof(v), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("parking.txt");
    rename("temp.txt", "parking.txt");

    if (found)
        printf("Record deleted successfully!\n");
    else
        printf("Record not found!\n");
}