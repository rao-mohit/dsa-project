#include <stdio.h>
#include <string.h>

#define MAX 50
#define HISTORY 5

// Structure for Customer
struct Call {
    int id;
    char name[50];
    char issue[100];
};

// Normal Queue
struct Call queue[MAX];
int front = -1, rear = -1;

// Deque for Priority Calls
struct Call deque[MAX];
int dFront = -1, dRear = -1;

// Circular Queue for Call History
struct Call history[HISTORY];
int hFront = -1, hRear = -1;

int callID = 1;

// Add Normal Call
void addNormalCall() {
    if (rear == MAX - 1) {
        printf("\nNormal Call Queue is Full!\n");
        return;
    }

    struct Call c;

    c.id = callID++;

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter Customer Issue: ");
    scanf(" %[^\n]", c.issue);

    if (front == -1)
        front = 0;

    rear++;
    queue[rear] = c;

    printf("\nNormal Call Added Successfully!\n");
}

// Add Priority Call at Rear
void addPriorityCall() {
    if ((dFront == 0 && dRear == MAX - 1) ||
        (dFront == dRear + 1)) {
        printf("\nPriority Deque is Full!\n");
        return;
    }

    struct Call c;

    c.id = callID++;

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter Customer Issue: ");
    scanf(" %[^\n]", c.issue);

    if (dFront == -1) {
        dFront = dRear = 0;
    }
    else {
        dRear = (dRear + 1) % MAX;
    }

    deque[dRear] = c;

    printf("\nPriority Call Added Successfully!\n");
}

// Add Urgent Call at Front
void addUrgentCall() {
    if ((dFront == 0 && dRear == MAX - 1) ||
        (dFront == dRear + 1)) {
        printf("\nPriority Deque is Full!\n");
        return;
    }

    struct Call c;

    c.id = callID++;

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", c.name);

    printf("Enter Customer Issue: ");
    scanf(" %[^\n]", c.issue);

    if (dFront == -1) {
        dFront = dRear = 0;
    }
    else if (dFront == 0) {
        dFront = MAX - 1;
    }
    else {
        dFront--;
    }

    deque[dFront] = c;

    printf("\nUrgent Call Added Successfully!\n");
}

// Store Completed Call in Circular Queue
void addHistory(struct Call c) {

    if (hFront == -1) {
        hFront = hRear = 0;
    }
    else {
        hRear = (hRear + 1) % HISTORY;
    }

    history[hRear] = c;

    if ((hRear + 1) % HISTORY == hFront) {
        hFront = (hFront + 1) % HISTORY;
    }
}

// Attend Next Call
void attendCall() {

    struct Call c;

    // Priority calls get preference
    if (dFront != -1) {

        c = deque[dFront];

        if (dFront == dRear) {
            dFront = dRear = -1;
        }
        else {
            dFront = (dFront + 1) % MAX;
        }
    }

    // Otherwise attend normal call
    else if (front != -1) {

        c = queue[front];

        if (front == rear) {
            front = rear = -1;
        }
        else {
            front++;
        }
    }

    else {
        printf("\nNo Calls Waiting!\n");
        return;
    }

    printf("\n========== CALL ATTENDED ==========\n");
    printf("Call ID : %d\n", c.id);
    printf("Name    : %s\n", c.name);
    printf("Issue   : %s\n", c.issue);
    printf("Status  : Completed\n");

    addHistory(c);
}

// Display Waiting Calls
void displayCalls() {

    int i;

    printf("\n===== PRIORITY CALLS =====\n");

    if (dFront == -1) {
        printf("No Priority Calls.\n");
    }
    else {
        i = dFront;

        while (1) {
            printf("ID: %d | Name: %s | Issue: %s\n",
                   deque[i].id,
                   deque[i].name,
                   deque[i].issue);

            if (i == dRear)
                break;

            i = (i + 1) % MAX;
        }
    }

    printf("\n===== NORMAL CALLS =====\n");

    if (front == -1) {
        printf("No Normal Calls.\n");
    }
    else {
        for (i = front; i <= rear; i++) {
            printf("ID: %d | Name: %s | Issue: %s\n",
                   queue[i].id,
                   queue[i].name,
                   queue[i].issue);
        }
    }
}

// Display Completed Call History
void displayHistory() {

    if (hFront == -1) {
        printf("\nNo Completed Calls Yet!\n");
        return;
    }

    printf("\n===== COMPLETED CALL HISTORY =====\n");

    int i = hFront;

    while (1) {

        printf("ID: %d | Name: %s | Issue: %s\n",
               history[i].id,
               history[i].name,
               history[i].issue);

        if (i == hRear)
            break;

        i = (i + 1) % HISTORY;
    }
}

// Main Function
int main() {

    int choice;

    do {

        printf("\n\n==================================\n");
        printf("   CALL CENTER MANAGEMENT SYSTEM\n");
        printf("==================================\n");

        printf("1. Add Normal Call\n");
        printf("2. Add Priority Call\n");
        printf("3. Add Urgent Call\n");
        printf("4. Attend Next Call\n");
        printf("5. Display Waiting Calls\n");
        printf("6. Display Completed Call History\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addNormalCall();
                break;

            case 2:
                addPriorityCall();
                break;

            case 3:
                addUrgentCall();
                break;

            case 4:
                attendCall();
                break;

            case 5:
                displayCalls();
                break;

            case 6:
                displayHistory();
                break;

            case 7:
                printf("\nThank You for Using Call Center System!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    return 0;
}