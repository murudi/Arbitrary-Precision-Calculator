#ifndef APC_H
#define APC_H
#define SUCCESS 0
#define FAILURE -1
#include <string.h>

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
}Dlist;

/* Include the prototypes here */
int read_validate_CLA(int argc, char *argv[], char* op);

int insert_last(Dlist **head, Dlist **tail, int data);

int insert_first(Dlist **head, Dlist **tail, int data);

void print_list(Dlist *head);

void print_res(Dlist *head);

int delete_first(Dlist **head, Dlist **tail);

void insert_digit(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, char* argv[]);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
void remove_zeros(Dlist **head, Dlist **tail);
int compare_list(Dlist *head1, Dlist *head2);
int delete_list(Dlist **head1, Dlist **tail1);
   
int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **quot_h, Dlist **quot_t);

#endif
