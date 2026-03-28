/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the first node ot the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    Dlist *p = *tail1;  // larger number
    Dlist *q = *tail2;  // smaller number
    int borrow = 0;

    while (p != NULL || q != NULL) // // Process digits from right to left
    {
        int num1, num2;

        if (p != NULL)
            num1 = p->data;
        else
            num1 = 0;

        if (q != NULL)
            num2 = q->data;  // Fetch digits (use 0 if list has ended)
        else
            num2 = 0;

        // Apply previous borrow
        if (borrow == 1)
        {
            num1 = num1 - 1;
            borrow = 0;
        }

        int sub;

        // Handle borrowing manually
        if (num1 < num2)
        {
            num1 = num1 + 10; //// borrow from next digit
            borrow = 1;
        }

        sub = num1 - num2;

	// Insert result at the front of result list
        if (insert_first(headR, tailR, sub) == FAILURE)
            return FAILURE;

	 // Move to the previous digits
        if (p != NULL) 
		p = p->prev;
        if (q != NULL)
	       	q = q->prev;
    }

    // Remove leading zeros
    while (*headR != NULL && (*headR)->next != NULL && (*headR)->data == 0)
    {
        delete_first(headR, tailR);
    }

    return SUCCESS; // Subtraction completed successfully
}

