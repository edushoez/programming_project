#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define NAME_LEN 50
#define OP_NAME_LEN 60
#define MAX_APPOINTMENTS 1000

typedef struct {
    char name[OP_NAME_LEN];
    float price;
    int duration;
} Operation;

typedef struct {
    char patientName[NAME_LEN];
    char patientSurname[NAME_LEN];
    int day;
    int month;
    int year;
    int hour;
    int minute;
    char operationName[OP_NAME_LEN];
    float price;
    int duration;
} Appointment;

Operation operations[] = {
    {"Consultation", 150.0f, 30},
    {"Professional Cleaning", 250.0f, 45},
    {"Dental Filling", 300.0f, 60},
    {"Root Canal Treatment", 700.0f, 90},
    {"Tooth Extraction", 400.0f, 45},
    {"Teeth Whitening", 800.0f, 60}
};

int operationCount = sizeof(operations) / sizeof(operations[0]);

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForEnter() {
    printf("\nPress Enter to continue...");
    getchar();
}

void trimNewline(char *s) {
    int len = (int)strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

void readString(const char *message, char *buffer, int size) {
    printf("%s", message);
    if (fgets(buffer, size, stdin) != NULL) {
        trimNewline(buffer);
    }
}

int readInt(const char *message, int min, int max) {
    char line[100];
    int value;

    while (1) {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            continue;
        }

        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }

        printf("Invalid input. Try again.\n");
    }
}

int isLeapYear(int year) {
    if (year % 400 == 0) return 1;
    if (year % 100 == 0) return 0;
    if (year % 4 == 0) return 1;
    return 0;
}

int daysInMonth(int month, int year) {
    if (month == 2) return isLeapYear(year) ? 29 : 28;
    if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
    return 31;
}

int validDate(int day, int month, int year) {
    if (year < 2024 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > daysInMonth(month, year)) return 0;
    return 1;
}

int timeToMinutes(int hour, int minute) {
    return hour * 60 + minute;
}

int appointmentsOverlap(int start1, int dur1, int start2, int dur2) {
    int end1 = start1 + dur1;
    int end2 = start2 + dur2;
    return (start1 < end2 && start2 < end1);
}

void showAppointmentsForDate(Appointment appointments[], int count, int day, int month, int year) {
    int i, found = 0;

    printf("\n--- Appointments on %02d/%02d/%04d ---\n", day, month, year);

    for (i = 0; i < count; i++) {
        if (appointments[i].day == day &&
            appointments[i].month == month &&
            appointments[i].year == year) {
            printf("%02d:%02d | %s %s | %s | %d min\n",
                   appointments[i].hour,
                   appointments[i].minute,
                   appointments[i].patientName,
                   appointments[i].patientSurname,
                   appointments[i].operationName,
                   appointments[i].duration);
            found = 1;
        }
    }

    if (!found) {
        printf("No appointments on this date.\n");
    }
}

int isSlotFree(Appointment appointments[], int count, int day, int month, int year, int hour, int minute, int duration) {
    int i;
    int start = timeToMinutes(hour, minute);
    int officeStart = 9 * 60;
    int officeEnd = 17 * 60;

    if (start < officeStart || start + duration > officeEnd) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (appointments[i].day == day &&
            appointments[i].month == month &&
            appointments[i].year == year) {
            int existingStart = timeToMinutes(appointments[i].hour, appointments[i].minute);
            if (appointmentsOverlap(start, duration, existingStart, appointments[i].duration)) {
                return 0;
            }
        }
    }

    return 1;
}

void operationsMenu() {
    int option;

    while (1) {
        clearScreen();
        printf("===== OPERATIONS OFFER =====\n\n");

        for (int i = 0; i < operationCount; i++) {
            printf("%d. %s | Price: %.2f RON | Duration: %d minutes\n",
                   i + 1,
                   operations[i].name,
                   operations[i].price,
                   operations[i].duration);
        }

        printf("\n0. Back\n\n");
        option = readInt("Choose option: ", 0, 0);

        if (option == 0) {
            clearScreen();
            return;
        }
    }
}

void checkAvailabilityMenu(Appointment appointments[], int count) {
    int option;

    while (1) {
        int day, month, year;

        clearScreen();
        printf("===== CHECK AVAILABILITY =====\n\n");
        printf("1. Check a date\n");
        printf("0. Back\n\n");

        option = readInt("Choose option: ", 0, 1);

        if (option == 0) {
            clearScreen();
            return;
        }

        day = readInt("Day: ", 1, 31);
        month = readInt("Month: ", 1, 12);
        year = readInt("Year: ", 2024, 2100);

        if (!validDate(day, month, year)) {
            printf("\nInvalid date.\n");
            waitForEnter();
            continue;
        }

        printf("\nOffice working hours: 09:00 - 17:00\n");
        showAppointmentsForDate(appointments, count, day, month, year);
        waitForEnter();
    }
}

void createAppointmentMenu(Appointment appointments[], int *count) {
    int option;

    while (1) {
        Appointment app;
        int operationIndex;

        clearScreen();
        printf("===== CREATE APPOINTMENT =====\n\n");
        printf("1. Create new appointment\n");
        printf("0. Back\n\n");

        option = readInt("Choose option: ", 0, 1);

        if (option == 0) {
            clearScreen();
            return;
        }

        if (*count >= MAX_APPOINTMENTS) {
            printf("Maximum number of appointments reached.\n");
            waitForEnter();
            continue;
        }

        readString("Patient name: ", app.patientName, NAME_LEN);
        readString("Patient surname: ", app.patientSurname, NAME_LEN);

        printf("\n--- Available Operations ---\n");
        for (int i = 0; i < operationCount; i++) {
            printf("%d. %s | Price: %.2f RON | Duration: %d minutes\n",
                   i + 1,
                   operations[i].name,
                   operations[i].price,
                   operations[i].duration);
        }

        operationIndex = readInt("\nChoose operation: ", 1, operationCount) - 1;

        strcpy(app.operationName, operations[operationIndex].name);
        app.price = operations[operationIndex].price;
        app.duration = operations[operationIndex].duration;

        app.day = readInt("Day: ", 1, 31);
        app.month = readInt("Month: ", 1, 12);
        app.year = readInt("Year: ", 2024, 2100);

        if (!validDate(app.day, app.month, app.year)) {
            printf("\nInvalid date.\n");
            waitForEnter();
            continue;
        }

        app.hour = readInt("Hour: ", 0, 23);
        app.minute = readInt("Minute (0/15/30/45): ", 0, 59);

        if (!(app.minute == 0 || app.minute == 15 || app.minute == 30 || app.minute == 45)) {
            printf("\nAppointments can start only at 00, 15, 30 or 45 minutes.\n");
            waitForEnter();
            continue;
        }

        if (!isSlotFree(appointments, *count, app.day, app.month, app.year, app.hour, app.minute, app.duration)) {
            printf("\nThis slot is not free.\n");
            waitForEnter();
            continue;
        }

        appointments[*count] = app;
        (*count)++;

        printf("\nAppointment created successfully.\n");
        printf("%s %s | %02d/%02d/%04d | %02d:%02d | %s | %.2f RON | %d min\n",
               app.patientName,
               app.patientSurname,
               app.day,
               app.month,
               app.year,
               app.hour,
               app.minute,
               app.operationName,
               app.price,
               app.duration);

        waitForEnter();
    }
}

void historyMenu(Appointment appointments[], int count) {
    int option;

    while (1) {
        clearScreen();
        printf("===== APPOINTMENT HISTORY =====\n\n");

        if (count == 0) {
            printf("No appointments found.\n");
        } else {
            for (int i = 0; i < count; i++) {
                printf("%d. %s %s | %02d/%02d/%04d | %02d:%02d | %s | %.2f RON | %d min\n",
                       i + 1,
                       appointments[i].patientName,
                       appointments[i].patientSurname,
                       appointments[i].day,
                       appointments[i].month,
                       appointments[i].year,
                       appointments[i].hour,
                       appointments[i].minute,
                       appointments[i].operationName,
                       appointments[i].price,
                       appointments[i].duration);
            }
        }

        printf("\n0. Back\n\n");
        option = readInt("Choose option: ", 0, 0);

        if (option == 0) {
            clearScreen();
            return;
        }
    }
}

void appointmentsForDateMenu(Appointment appointments[], int count) {
    int option;

    while (1) {
        int day, month, year;

        clearScreen();
        printf("===== APPOINTMENTS FOR A DATE =====\n\n");
        printf("1. View appointments for a date\n");
        printf("0. Back\n\n");

        option = readInt("Choose option: ", 0, 1);

        if (option == 0) {
            clearScreen();
            return;
        }

        day = readInt("Day: ", 1, 31);
        month = readInt("Month: ", 1, 12);
        year = readInt("Year: ", 2024, 2100);

        if (!validDate(day, month, year)) {
            printf("\nInvalid date.\n");
            waitForEnter();
            continue;
        }

        showAppointmentsForDate(appointments, count, day, month, year);
        waitForEnter();
    }
}

void menu() {
    Appointment appointments[MAX_APPOINTMENTS];
    int count = 0;
    int option;

    while (1) {
        clearScreen();
        printf("===== DENTAL OFFICE APPOINTMENT SYSTEM =====\n\n");
        printf("1. View operations offer\n");
        printf("2. Check office availability\n");
        printf("3. Create appointment\n");
        printf("4. View appointment history\n");
        printf("5. View appointments for a date\n");
        printf("0. Exit\n\n");

        option = readInt("Choose option: ", 0, 5);

        switch (option) {
            case 1:
                operationsMenu();
                break;
            case 2:
                checkAvailabilityMenu(appointments, count);
                break;
            case 3:
                createAppointmentMenu(appointments, &count);
                break;
            case 4:
                historyMenu(appointments, count);
                break;
            case 5:
                appointmentsForDateMenu(appointments, count);
                break;
            case 0:
                clearScreen();
                printf("Program closed.\n");
                return;
        }
    }
}

int main() {
    menu();
    return 0;
}