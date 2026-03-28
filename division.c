/*******************************************************************************************************************************************************************
*Title                  : Division
*Description            : This function performs division of two given large numbers and store the result in the resultant list.
*Prototype              : int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters       : head1: Pointer to the first node of the first double linked list.
                        : tail1: Pointer to the last node of the first double linked list.
                        : head2: Pointer to the first node of the second double linked list.
                        : tail2: Pointer to the last node of the second double linked list.
                        : headR: Pointer to the first node of the resultant double linked list.
*Output                 : Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

/* Division of two big integers using linked lists
   head1 / head2 → quotient stored in quot_h / quot_t */
int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **quot_h, Dlist **quot_t)
{
	/* Check for division by zero */
    if (!head2 || (head2->data == 0 && !head2->next)) 
    { 
        printf("Division by zero\n"); 
        return FAILURE; 
    }
    /* If dividend is zero → quotient = 0 */

    if (!head1 || (head1->data == 0 && !head1->next)) 
    { 
        insert_last(quot_h, quot_t, 0); 
        return SUCCESS; 
    }

    Dlist *rem_h = NULL; // remainder list head
    Dlist *rem_t = NULL;  // remainder list tail
    Dlist *curr = head1; // pointer to traverse dividend

    while (curr) 
    {
	    /* Bring down the next digit into remainder */
        insert_last(&rem_h, &rem_t, curr->data);
	 /* Remove unwanted leading zeros */
        remove_zeros(&rem_h, &rem_t);

        int q_digit = 0;

        while (compare_list(rem_h, head2) >= 0) 
	{
            Dlist *temp_rem_h = NULL, *temp_rem_t = NULL;
            subtraction(&rem_h, &rem_t, &head2, &tail2, &temp_rem_h, &temp_rem_t);
            delete_list(&rem_h, &rem_t);
            rem_h = temp_rem_h;
            rem_t = temp_rem_t;
            q_digit++;
        }

        insert_last(quot_h, quot_t, q_digit);
        curr = curr->next;
    }
     /* Remove leading zeros from final quotient */

    remove_zeros(quot_h, quot_t);
    delete_list(&rem_h, &rem_t);

    return SUCCESS;
}

