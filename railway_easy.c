#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEATS 3   /* confirmed seats */
#define WL    3   /* waiting list size */

/* Linked List: confirmed passengers */
struct Node {
    int pnr;
    char name[30];
    struct Node *next;
};
struct Node *head = NULL;
int confirmed = 0;

/* Circular Queue: waiting passengers */
int wlPnr[WL];
char wlName[WL][30];
int front = 0, rear = -1, count = 0;

int pnr = 100;

void addConfirmed(int p, char n[]) {
    struct Node *new = malloc(sizeof(struct Node));
    struct Node *t = head;
    new->pnr = p;
    strcpy(new->name, n);
    new->next = NULL;
    if (head == NULL) head = new;
    else {
        while (t->next != NULL) t = t->next;
        t->next = new;
    }
    confirmed++;
}

void book() {
    char n[30];
    printf("Name: ");
    scanf("%s", n);

    if (confirmed < SEATS) {
        addConfirmed(++pnr, n);
        printf("CONFIRMED. PNR = %d\n", pnr);
    } else if (count < WL) {
        rear = (rear + 1) % WL;
        wlPnr[rear] = ++pnr;
        strcpy(wlName[rear], n);
        count++;
        printf("WAITING LIST. PNR = %d\n", pnr);
    } else
        printf("Sorry, all full!\n");
}

void cancel() {
    int p;
    struct Node *cur = head, *prev = NULL;
    printf("PNR to cancel: ");
    scanf("%d", &p);

    while (cur != NULL && cur->pnr != p) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) { printf("PNR not found\n"); return; }

    if (prev == NULL) head = cur->next;
    else prev->next = cur->next;
    free(cur);
    confirmed--;
    printf("Cancelled.\n");

    if (count > 0) {   /* waiting wale ko confirm karo */
        addConfirmed(wlPnr[front], wlName[front]);
        printf("%s moved to CONFIRMED.\n", wlName[front]);
        front = (front + 1) % WL;
        count--;
    }
}

void show() {
    struct Node *t = head;
    int i;
    printf("\nCONFIRMED:\n");
    for (; t != NULL; t = t->next)
        printf("  %d  %s\n", t->pnr, t->name);
    printf("WAITING:\n");
    for (i = 0; i < count; i++)
        printf("  %d  %s\n", wlPnr[(front + i) % WL], wlName[(front + i) % WL]);
}

int main() {
    int ch;
    do {
        printf("\n1.Book  2.Cancel  3.Show  0.Exit : ");
        scanf("%d", &ch);
        if (ch == 1) book();
        else if (ch == 2) cancel();
        else if (ch == 3) show();
    } while (ch != 0);
    return 0;
}
