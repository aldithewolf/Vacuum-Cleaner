#include <stdio.h>
#include <string.h>

#define MAX_HISTORY 50
#define MAX_DURATION 3600

// Enumerations from Image 2
typedef enum {
    OFF,
    VACUUMING,
    SAFETY_STOP
} VacuumState;

typedef enum {
    FLOOR_BRUSH,
    CARPET_BRUSH,
    UPHOLSTERY_BRUSH
} BrushHead;

// Structures from Image 2
typedef struct {
    char name[50];
    int powerW;
    VacuumState state;
    int suctionLevel;
    char mode[30];
    BrushHead brushHead;
    int remainingTime;
    int dustBagFull;
    int filterClogged;
} VacuumCleaner;

typedef struct {
    char mode[30];
    int setting;
    int duration;
    int powerW;
} UsageHistory;

// Helper functions to display readable names
const char* getStateString(VacuumState state) {
    switch (state) {
        case OFF: return "OFF";
        case VACUUMING: return "ON (VACUUMING)";
        case SAFETY_STOP: return "SAFETY_STOP";
        default: return "UNKNOWN";
    }
}

const char* getBrushString(BrushHead brush) {
    switch (brush) {
        case FLOOR_BRUSH: return "Floor Brush";
        case CARPET_BRUSH: return "Carpet Brush";
        case UPHOLSTERY_BRUSH: return "Upholstery Brush";
        default: return "Unknown";
    }
}

const char* getSuctionString(int level) {
    switch (level) {
        case 1: return "1 (LOW)";
        case 2: return "2 (MEDIUM)";
        case 3: return "3 (HIGH)";
        default: return "INVALID";
    }
}

void updateModeAndPower(VacuumCleaner *v) {
    if (v->suctionLevel == 1) {
        strcpy(v->mode, "LOW");
        v->powerW = 600;
    } else if (v->suctionLevel == 2) {
        strcpy(v->mode, "MEDIUM");
        v->powerW = 1000;
    } else if (v->suctionLevel == 3) {
        strcpy(v->mode, "HIGH");
        v->powerW = 1400;
    }
}

void printStatus(const VacuumCleaner *v) {
    printf("\n--- %s Status ---\n", v->name);
    printf("State          : %s\n", getStateString(v->state));
    printf("Suction Level  : %s (%d W)\n", getSuctionString(v->suctionLevel), v->powerW);
    printf("Brush Head     : %s\n", getBrushString(v->brushHead));
    printf("Remaining Time : %d sec\n", v->remainingTime);
    printf("Dust Bag       : %s\n", v->dustBagFull ? "FULL" : "Normal");
    printf("Filter         : %s\n", v->filterClogged ? "CLOGGED" : "Clean");
    printf("---------------------------\n");
}

// State Machine Actions from Image 1
void powerOn(VacuumCleaner *v) {
    if (v->dustBagFull || v->filterClogged) {
        v->state = SAFETY_STOP;
        printf("[SAFETY STOP] Cannot start: Dust bag is full or filter is clogged.\n");
    } else if (v->state == OFF || v->state == SAFETY_STOP) {
        v->state = VACUUMING;
        printf("[ACTION] Power ON -> State changed to VACUUMING.\n");
    } else {
        printf("[INFO] Vacuum is already ON.\n");
    }
}

void powerOff(VacuumCleaner *v, UsageHistory history[], int *historyCount, int sessionDuration) {
    if (v->state != OFF) {
        if (v->state == VACUUMING && sessionDuration > 0 && *historyCount < MAX_HISTORY) {
            strcpy(history[*historyCount].mode, v->mode);
            history[*historyCount].setting = v->suctionLevel;
            history[*historyCount].duration = sessionDuration;
            history[*historyCount].powerW = v->powerW;
            (*historyCount)++;
        }
        v->state = OFF;
        printf("[ACTION] Power OFF -> Operation stopped.\n");
    } else {
        printf("[INFO] Vacuum is already OFF.\n");
    }
}

void changeSuctionLevel(VacuumCleaner *v, int level) {
    if (v->state != OFF) {
        printf("[ERROR] Turn vacuum OFF before changing suction level.\n");
        return;
    }
    if (level >= 1 && level <= 3) {
        v->suctionLevel = level;
        updateModeAndPower(v);
        printf("[ACTION] Suction level changed to %s.\n", getSuctionString(level));
    } else {
        printf("[ERROR] Invalid level. Choose 1-3.\n");
    }
}

void changeBrushHead(VacuumCleaner *v, BrushHead newBrush) {
    if (v->state != OFF) {
        printf("[ERROR] Turn vacuum OFF before changing brush head.\n");
        return;
    }
    v->brushHead = newBrush;
    printf("[ACTION] Brush head changed to %s.\n", getBrushString(newBrush));
}

void setDuration(VacuumCleaner *v, int seconds) {
    if (v->state != OFF) {
        printf("[ERROR] Turn vacuum OFF before setting duration.\n");
        return;
    }
    if (seconds > 0 && seconds <= MAX_DURATION) {
        v->remainingTime = seconds;
        printf("[ACTION] Duration set to %d seconds.\n", seconds);
    } else {
        printf("[ERROR] Duration must be between 1 and %d seconds.\n", MAX_DURATION);
    }
}

void runOneSecond(VacuumCleaner *v, int *sessionDuration) {
    if (v->state != VACUUMING) {
        printf("[ERROR] Vacuum must be ON (VACUUMING) to run.\n");
        return;
    }
    if (v->remainingTime > 0) {
        v->remainingTime--;
        (*sessionDuration)++;
        printf("[RUN] Ran 1 second. Remaining time: %d sec.\n", v->remainingTime);
        if (v->remainingTime == 0) {
            v->state = OFF;
            printf("[INFO] Timer reached 0. Vacuum automatically turned OFF.\n");
        }
    } else {
        printf("[ERROR] Remaining time is 0. Set duration first.\n");
    }
}

void emptyDustBag(VacuumCleaner *v) {
    if (v->state != OFF) {
        printf("[ERROR] Turn vacuum OFF first.\n");
        return;
    }
    v->dustBagFull = 0;
    printf("[MAINTENANCE] Dust bag emptied (Status: Normal).\n");
}

void cleanFilter(VacuumCleaner *v) {
    if (v->state != OFF) {
        printf("[ERROR] Turn vacuum OFF first.\n");
        return;
    }
    v->filterClogged = 0;
    printf("[MAINTENANCE] Filter cleaned (Status: Clean).\n");
}

void triggerFullDustBag(VacuumCleaner *v) {
    if (v->state != OFF) {
        printf("[ERROR] Simulation trigger requires vacuum to be OFF.\n");
        return;
    }
    v->dustBagFull = 1;
    printf("[FAULT] Dust bag is now FULL.\n");
}

void triggerFilterClogged(VacuumCleaner *v) {
    if (v->state != OFF) {
        printf("[ERROR] Simulation trigger requires vacuum to be OFF.\n");
        return;
    }
    v->filterClogged = 1;
    printf("[FAULT] Filter is now CLOGGED.\n");
}

// Automated Case Study Runner from Image 3
void runCaseStudies() {
    printf("\n============================================\n");
    printf("       RUNNING TEST CASES (CASE STUDY)      \n");
    printf("============================================\n");

    VacuumCleaner testVac = {"SmartVac Pro", 600, OFF, 1, "LOW", FLOOR_BRUSH, 0, 0, 0};
    int dummySession = 0;

    // Case 1: Power ON when OFF, bag normal, filter clean
    printf("\n[Case 1] Input: Power ON | Initial: OFF, bag normal, filter clean\n");
    powerOn(&testVac);
    printf("Result -> State: %s\n", getStateString(testVac.state));

    // Reset to OFF for Case 2
    testVac.state = OFF;

    // Case 2: Suction level = 3 when OFF, suction level 1
    printf("\n[Case 2] Input: Suction level = 3 | Initial: OFF, suction level 1\n");
    changeSuctionLevel(&testVac, 3);
    printf("Result -> Suction Level: %s\n", getSuctionString(testVac.suctionLevel));

    // Case 3: Change brush head to carpet when OFF, floor brush selected
    printf("\n[Case 3] Input: Change brush to carpet | Initial: OFF, floor brush\n");
    changeBrushHead(&testVac, CARPET_BRUSH);
    printf("Result -> Brush Head: %s\n", getBrushString(testVac.brushHead));

    // Case 4: Set timer to 5, run 1 second
    printf("\n[Case 4] Input: Set timer to 5, Power ON, run 1 second\n");
    setDuration(&testVac, 5);
    powerOn(&testVac);
    runOneSecond(&testVac, &dummySession);
    printf("Result -> Remaining time: %d seconds\n", testVac.remainingTime);
    printf("============================================\n\n");
}

void printUsageHistory(const UsageHistory history[], int count) {
    printf("\n=== Usage History (%d sessions) ===\n", count);
    if (count == 0) {
        printf("No completed sessions recorded yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. Mode: %-6s | Level: %d | Duration: %d sec | Power: %d W\n",
               i + 1, history[i].mode, history[i].setting,
               history[i].duration, history[i].powerW);
    }
}

int main() {
    VacuumCleaner vac = {"SmartVac Pro", 600, OFF, 1, "LOW", FLOOR_BRUSH, 0, 0, 0};
    UsageHistory history[MAX_HISTORY];
    int historyCount = 0;
    int currentSessionDuration = 0;
    int choice, val;

    while (1) {
        printStatus(&vac);
        printf("1.  Power ON\n");
        printf("2.  Power OFF\n");
        printf("3.  Change Suction Level (1-3)\n");
        printf("4.  Change Brush Head\n");
        printf("5.  Set Duration\n");
        printf("6.  Run 1 Second\n");
        printf("7.  Empty Dust Bag\n");
        printf("8.  Clean Filter\n");
        printf("9.  Simulate Full Dust Bag\n");
        printf("10. Simulate Filter Clogged\n");
        printf("11. View Usage History\n");
        printf("12. Run Case Studies (Table 1-4)\n");
        printf("0.  Exit\n");
        printf("Select option: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                powerOn(&vac);
                break;
            case 2:
                powerOff(&vac, history, &historyCount, currentSessionDuration);
                currentSessionDuration = 0;
                break;
            case 3:
                printf("Enter suction level (1=Low, 2=Med, 3=High): ");
                scanf("%d", &val);
                changeSuctionLevel(&vac, val);
                break;
            case 4:
                printf("Select brush (0=Floor, 1=Carpet, 2=Upholstery): ");
                scanf("%d", &val);
                if (val >= 0 && val <= 2) {
                    changeBrushHead(&vac, (BrushHead)val);
                } else {
                    printf("[ERROR] Invalid brush choice.\n");
                }
                break;
            case 5:

printf("Enter duration in seconds: ");
scanf("%d", &val);
setDuration(&vac, val);
break;
case 6:
runOneSecond(&vac, &currentSessionDuration);
if (vac.state == OFF && currentSessionDuration > 0) {
// Log session if timer ran out automatically
if (historyCount < MAX_HISTORY) {
strcpy(history[historyCount].mode, vac.mode);
history[historyCount].setting = vac.suctionLevel;
history[historyCount].duration = currentSessionDuration;
history[historyCount].powerW = vac.powerW;
historyCount++;
}
currentSessionDuration = 0;
}
break;
case 7:
emptyDustBag(&vac);
break;
case 8:
cleanFilter(&vac);
break;
case 9:
triggerFullDustBag(&vac);
break;
case 10:
triggerFilterClogged(&vac);
break;
case 11:
printUsageHistory(history, historyCount);
break;
case 12:
runCaseStudies();
break;
case 0:
if (vac.state == OFF) {
printf("Exiting program. Goodbye!\n");
return 0;
} else {
printf("[ERROR] Turn vacuum OFF before exiting.\n");
}
break;
default:
printf("[ERROR] Invalid option.\n");
}
}
return 0;
}