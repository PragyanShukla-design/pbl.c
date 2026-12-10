 #include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10

struct Vehicle {
    char number[20];
    char type[10];
    int entryTime;
    int occupied;
};

struct Vehicle parking[MAX_SLOTS];

void initializeParking() {
    for (int i = 0; i < MAX_SLOTS; i++) {
        parking[i].occupied = 0;
    }
}

void parkVehicle() {
    char number[20], type[10];
    int entryTime;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    printf("Enter Vehicle Type (Car/Bike): ");
    scanf("%9s", type);

    printf("Enter Entry Time (0-23): ");
    scanf("%d", &entryTime);

    if (entryTime < 0 || entryTime > 23) {
        printf("Invalid entry time!\n");
        return;
    }

    for (int i = 0; i < MAX_SLOTS; i++) {

        if (parking[i].occupied == 0) {

            strcpy(parking[i].number, number);
            strcpy(parking[i].type, type);
            parking[i].entryTime = entryTime;
            parking[i].occupied = 1;

            printf("\nVehicle parked successfully!\n");
            printf("Allocated Slot: %d\n", i + 1);

            return;
        }
    }

    printf("\nParking is FULL!\n");
}

void removeVehicle() {
    char number[20];
    int exitTime;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    for (int i = 0; i < MAX_SLOTS; i++) {

        if (parking[i].occupied &&
            strcmp(parking[i].number, number) == 0) {

            printf("Enter Exit Time (0-23): ");
            scanf("%d", &exitTime);

            if (exitTime < 0 || exitTime > 23) {
                printf("Invalid exit time!\n");
                return;
            }

            int hours = exitTime - parking[i].entryTime;

            // If exit time is after midnight
            if (hours < 0)
                hours += 24;

            if (hours == 0)
                hours = 1;

            int rate;

            if (strcmp(parking[i].type, "Car") == 0 ||
                strcmp(parking[i].type, "car") == 0)
                rate = 50;
            else
                rate = 20;

            int bill = hours * rate;

            printf("\n------ PARKING BILL ------\n");
            printf("Vehicle Number : %s\n", parking[i].number);
            printf("Vehicle Type   : %s\n", parking[i].type);
            printf("Parking Hours  : %d\n", hours);
            printf("Rate/Hour      : Rs.%d\n", rate);
            printf("Total Bill     : Rs.%d\n", bill);
            printf("--------------------------\n");

            parking[i].occupied = 0;

            printf("Vehicle removed from Slot %d.\n", i + 1);

            return;
        }
    }

    printf("\nVehicle not found!\n");
}

void displayParking() {

    printf("\n========== PARKING STATUS ==========\n");

    for (int i = 0; i < MAX_SLOTS; i++) {

        printf("Slot %d : ", i + 1);

        if (parking[i].occupied) {
            printf("%s | %s | Entry: %d:00\n",
                   parking[i].number,
                   parking[i].type,
                   parking[i].entryTime);
        } else {
            printf("EMPTY\n");
        }
    }

    printf("====================================\n");
}

void availableSlots() {

    int count = 0;

    for (int i = 0; i < MAX_SLOTS; i++) {
        if (parking[i].occupied == 0)
            count++;
    }

    printf("\nAvailable Slots: %d/%d\n",
           count, MAX_SLOTS);
}

void searchVehicle() {

    char number[20];

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    for (int i = 0; i < MAX_SLOTS; i++) {

        if (parking[i].occupied &&
            strcmp(parking[i].number, number) == 0) {

            printf("\nVehicle Found!\n");
            printf("Slot Number    : %d\n", i + 1);
            printf("Vehicle Number : %s\n", parking[i].number);
            printf("Vehicle Type   : %s\n", parking[i].type);
            printf("Entry Time     : %d:00\n",
                   parking[i].entryTime);

            return;
        }
    }

    printf("\nVehicle not found!\n");
}

int main() {

    int choice;

    initializeParking();

    do {

        printf("\n====================================\n");
        printf("   SMART PARKING MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Park Vehicle\n");
        printf("2. Remove Vehicle & Generate Bill\n");
        printf("3. Display Parking Status\n");
        printf("4. Check Available Slots\n");
        printf("5. Search Vehicle\n");
        printf("6. Exit\n");

        printf("------------------------------------\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch (choice) {

            case 1:
                parkVehicle();
                break;

            case 2:
                removeVehicle();
                break;

            case 3:
                displayParking();
                break;

            case 4:
                availableSlots();
                break;

            case 5:
                searchVehicle();
                break;

            case 6:
                printf("\nThank you for using Smart Parking System!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}