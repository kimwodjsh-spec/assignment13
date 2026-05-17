#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* head = NULL;

void addFront(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    newNode->data = value;
    newNode->next = head;
    head = newNode;
}

void addBack(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

void addIndex(int index, int value) {
    if (index == 0) {
        addFront(value);
        return;
    }

    Node* temp = head;

    for (int i = 0; i < index - 1; i++) {
        if (temp == NULL) {
            printf("Error\n");
            return;
        }

        temp = temp->next;
    }

    Node* newNode = (Node*)malloc(sizeof(Node));

    newNode->data = value;
    newNode->next = temp->next;
    temp->next = newNode;
}

void deleteIndex(int index) {
    if (head == NULL) {
        printf("Empty\n");
        return;
    }

    Node* temp = head;

    if (index == 0) {
        head = head->next;
        printf("Delete: %d\n", temp->data);
        free(temp);
        return;
    }

    for (int i = 0; i < index - 1; i++) {
        if (temp->next == NULL) {
            printf("Error\n");
            return;
        }

        temp = temp->next;
    }

    Node* del = temp->next;

    if (del == NULL) {
        printf("Error\n");
        return;
    }

    temp->next = del->next;

    printf("Delete: %d\n", del->data);

    free(del);
}

void printList() {
    Node* temp = head;

    if (temp == NULL) {
        printf("Empty\n");
        return;
    }

    printf("List: ");

    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

void countList() {
    int count = 0;
    Node* temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("Count: %d\n", count);
}

void destroy() {
    Node* temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    int menu;
    int value;
    int index;

    while (1) {
        printf("\n1.Add Front\n");
        printf("2.Add Back\n");
        printf("3.Add Index\n");
        printf("4.Delete Index\n");
        printf("5.Print\n");
        printf("6.Count\n");
        printf("0.Exit\n");
        printf("Select: ");

        scanf("%d", &menu);

        switch (menu) {

        case 1:
            printf("Value: ");
            scanf("%d", &value);
            addFront(value);
            break;

        case 2:
            printf("Value: ");
            scanf("%d", &value);
            addBack(value);
            break;

        case 3:
            printf("Index: ");
            scanf("%d", &index);

            printf("Value: ");
            scanf("%d", &value);

            addIndex(index, value);
            break;

        case 4:
            printf("Index: ");
            scanf("%d", &index);

            deleteIndex(index);
            break;

        case 5:
            printList();
            break;

        case 6:
            countList();
            break;

        case 0:
            destroy();
            printf("End\n");
            return 0;

        default:
            printf("Error\n");
        }
    }

    return 0;
}