
/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>



// Add two numbers stored in DLLs
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *p = *tail1;
    Dlist *q = *tail2;
    int carry = 0;

     // Loop until both lists and carry are fully processed
    while (p != NULL || q != NULL || carry != 0)
    {
        int num1, num2;

        if (p != NULL)
            num1 = p->data;
        else
            num1 = 0;

        if (q != NULL)
            num2 = q->data;
        else
            num2 = 0;

        int sum = num1 + num2 + carry;  // Add digits + carry
        int rem;

        // Handle carry manually
        if (sum > 9)
        {
            rem = sum - 10;
            carry = 1;
        }
        else
        {
            rem = sum;
            carry = 0;
        }

	 // Insert result digit at the front of result list
        if (insert_first(headR, tailR, rem) == FAILURE)
            return FAILURE;

	 // Move to previous digits
        if (p != NULL) 
		p = p->prev;
        if (q != NULL) 
		q = q->prev;
    }

    return SUCCESS;  // Addition completed successfully
}





