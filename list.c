#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

// Converts operator string into single character via op_char pointer
int read_validate_CLA(int argc, char *argv[], char *op_char)
{
    int i;

    // ---------- Check number of arguments ----------
    if (argc != 4)
    {
        printf("Usage: %s <num1> <operator> <num2>\n", argv[0]);
        return FAILURE;
    }

    // ---------- Validate operator ----------
    if (strcmp(argv[2], "+") == 0)
        *op_char = '+';
    else if (strcmp(argv[2], "-") == 0)
        *op_char = '-';
    else if (strcmp(argv[2], "x") == 0)       
        *op_char = 'x';
    else if (strcmp(argv[2], "/") == 0)
        *op_char = '/';
    else 
    {
        printf("Invalid operator! Only +, -, x, / allowed.\n");
        return FAILURE;
    }

    // ---------- Validate first operand ----------
    i = 0;
    if (argv[1][i] == '+' || argv[1][i] == '-')  // optional sign
        i++;

    if (argv[1][i] == '\0')
    {
        printf("Invalid number: %s\n", argv[1]);
        return FAILURE;
    }

    for (; argv[1][i] != '\0'; i++) 
    {
        if (argv[1][i] < '0' || argv[1][i] > '9') 
	{
            printf("Invalid number: %s\n", argv[1]);
            return FAILURE;
        }
    }

    // ---------- Validate second operand ----------
    i = 0;
    if (argv[3][i] == '+' || argv[3][i] == '-')  // optional sign
        i++;

    if (argv[3][i] == '\0') {
        printf("Invalid number: %s\n", argv[3]);
        return FAILURE;
    }

    for (; argv[3][i] != '\0'; i++) 
    {
        if (argv[3][i] < '0' || argv[3][i] > '9') 
	{
            printf("Invalid number: %s\n", argv[3]);
            return FAILURE;
        }
    }

    return SUCCESS;
}
void remove_zeros(Dlist **head, Dlist **tail)
{
    if (!head || !*head)
	    return;

    while (*head && (*head)->data == 0 && (*head)->next)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    // If list becomes empty, update tail
    if (!(*head)) *tail = NULL;
}

int compare_list(Dlist *head1, Dlist *head2)
{
    Dlist *p1 = head1, *p2 = head2;
    int len1 = 0, len2 = 0;
    while (p1) 
    {
	    len1++;
	    p1 = p1->next; 
    }
    while (p2) 
    { 
	    len2++; 
	    p2 = p2->next; 
    }
    if (len1 != len2) return len1 > len2 ? 1 : -1;

    p1 = head1;
    p2 = head2;
    while (p1 && p2) 
    {
        if (p1->data != p2->data) return p1->data > p2->data ? 1 : -1;
        p1 = p1->next;
       	p2 = p2->next;
    }
    return 0;
}
void print_res(Dlist *head)
{
    if (!head) 
    {
        printf("0");
        return;
    }
    Dlist *temp = head;
    while (temp) 
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
}
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = (Dlist*)malloc(sizeof(Dlist));
    if (!new) 
	    return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    if (*head == NULL) 
    {
        *head = new;
        *tail = new;
    }
    else 
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }
    return SUCCESS;
}

/* Insert at beginning of doubly linked list */
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)  // first node
    {
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
    }

    *head = new;
    return SUCCESS;
}

/* Delete first element of doubly linked list */
int delete_first(Dlist **head, Dlist **tail)
{
    if (*head == NULL)
        return FAILURE;

    Dlist *temp = *head;
    *head = (*head)->next;

    if (*head != NULL)
        (*head)->prev = NULL;
    else
        *tail = NULL;      // list becomes empty

    free(temp);
    return SUCCESS;
}

/* Delete entire list (free all nodes) */
int delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while (temp != NULL)
    {
        Dlist *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;
    return SUCCESS;
}

