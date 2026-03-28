/*******************************************************************************************************************************************************************
 * 
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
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
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    Dlist *temp2 = *tail2;  // Pointer for second number (multiplier)
    Dlist *tempR = NULL;    // Temporary result for each partial product
    Dlist *tailTempR = NULL;  // Tail pointer for tempR
    Dlist *backup_head = NULL, *backup_tail = NULL;  // Stores intermediate sum result
    int carry = 0, count = 0;

    while (temp2 != NULL)
    {
        int n2 = temp2->data;
        Dlist *temp1 = *tail1;
        carry = 0;

        
        for (int k = 0; k < count; k++)
            insert_last(&tempR, &tailTempR, 0);

        /* Multiply each digit of multiplicand with current multiplier digit */
        while (temp1 != NULL)
        {
            int mul = temp1->data * n2 + carry;
            int digit = mul % 10;
            carry = mul / 10;

            insert_first(&tempR, &tailTempR, digit);  // Insert digit at front
            temp1 = temp1->prev;
        }

        if (carry)
            insert_first(&tempR, &tailTempR, carry);

        
        if (*headR == NULL)
        {
            *headR = tempR;
            *tailR = tailTempR;
            tempR = tailTempR = NULL;
        }
        else
        {
            
            addition(headR, tailR, &tempR, &tailTempR, &backup_head, &backup_tail);

            delete_list(headR, tailR);        /* Delete old result and tempR lists */ 
            delete_list(&tempR, &tailTempR);  

            *headR = backup_head;    /* Replace with updated (summed) result */
            *tailR = backup_tail;
            backup_head = backup_tail = NULL;
        }

        temp2 = temp2->prev;  
        count++;             // Increase shift count
    }

    remove_zeros(headR, tailR);  /* Remove unwanted leading zeros */
    return SUCCESS;
}

