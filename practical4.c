#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head = NULL;

// Create a new node
struct node* createNode(int value)
{
    struct node *newnode;

    newnode = (struct node*)malloc(sizeof(struct node));

    newnode->data = value;
    newnode->prev = NULL;
    newnode->next = NULL;

    return newnode;
}

// Create list
void create()
{
    int n, i, value;
    struct node *newnode, *temp;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(i = 1; i <= n; i++)
    {
        printf("Enter data: ");
        scanf("%d", &value);

        newnode = createNode(value);

        if(head == NULL)
        {
            head = newnode;
        }
        else
        {
            temp = head;

            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newnode;
            newnode->prev = temp;
        }
    }

    printf("List created successfully.\n");
}

// Insert at beginning
void insertStart()
{
    int value;

    printf("Enter data: ");
    scanf("%d", &value);

    struct node *newnode = createNode(value);

    newnode->next = head;

    if(head != NULL)
        head->prev = newnode;

    head = newnode;

    printf("Node inserted at beginning.\n");
}

// Insert at middle / specific position
void insertMiddle()
{
    int value, pos, i;
    struct node *temp = head;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if(pos < 1)
    {
        printf("Invalid position!\n");
        return;
    }

    if(pos == 1)
    {
        insertStart();
        return;
    }

    for(i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if(temp == NULL)
    {
        printf("Invalid position!\n");
        return;
    }

    printf("Enter data: ");
    scanf("%d", &value);

    struct node *newnode = createNode(value);

    newnode->next = temp->next;
    newnode->prev = temp;

    if(temp->next != NULL)
        temp->next->prev = newnode;

    temp->next = newnode;

    printf("Node inserted successfully.\n");
}

// Insert at end
void insertEnd()
{
    int value;

    printf("Enter data: ");
    scanf("%d", &value);

    struct node *newnode = createNode(value);

    if(head == NULL)
    {
        head = newnode;
    }
    else
    {
        struct node *temp = head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
        newnode->prev = temp;
    }

    printf("Node inserted at end.\n");
}

// Delete from beginning
void deleteStart()
{
    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    struct node *temp = head;

    head = head->next;

    if(head != NULL)
        head->prev = NULL;

    free(temp);

    printf("First node deleted.\n");
}

// Delete from middle / specific position
void deleteMiddle()
{
    int pos, i;
    struct node *temp = head;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    if(pos < 1)
    {
        printf("Invalid position!\n");
        return;
    }

    if(pos == 1)
    {
        deleteStart();
        return;
    }

    for(i = 1; i < pos && temp != NULL; i++)
        temp = temp->next;

    if(temp == NULL)
    {
        printf("Invalid position!\n");
        return;
    }

    temp->prev->next = temp->next;

    if(temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);

    printf("Node deleted successfully.\n");
}

// Delete from end
void deleteEnd()
{
    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    struct node *temp = head;

    while(temp->next != NULL)
        temp = temp->next;

    if(temp->prev == NULL)
        head = NULL;
    else
        temp->prev->next = NULL;

    free(temp);

    printf("Last node deleted.\n");
}

// Display list
void display()
{
    struct node *temp = head;

    if(head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Doubly Linked List:\n");

    printf("NULL <-> ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Main function
int main()
{
    int choice;

    while(1)
    {
        printf("\n===== DOUBLY LINKED LIST =====\n");

        printf("1. Create\n");
        printf("2. Insert at Start\n");
        printf("3. Insert at Middle\n");
        printf("4. Insert at End\n");
        printf("5. Delete from Start\n");
        printf("6. Delete from Middle\n");
        printf("7. Delete from End\n");
        printf("8. Display\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                create();
                break;

            case 2:
                insertStart();
                break;

            case 3:
                insertMiddle();
                break;

            case 4:
                insertEnd();
                break;

            case 5:
                deleteStart();
                break;

            case 6:
                deleteMiddle();
                break;

            case 7:
                deleteEnd();
                break;

            case 8:
                display();
                break;

            case 9:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}