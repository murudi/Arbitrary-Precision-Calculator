/**************************************************************************************************************************************************************

*Name : Archana Murudi
*Date : 10/12/2025
*Name of the project : Arbitary Precision Calculator.
*ID : 25021_188

* Introduction of the project :
->The project implements an Arbitrary Precision Calculator capable of handling very large numbers beyond normal data-type limits.
->A doubly linked list is used to store each digit efficiently and perform operations like addition, subtraction, multiplication, 
  and division using digit-wise logic.
->The main function acts as the driver, taking input and invoking the respective big-number functions. 
->This approach ensures accurate results without overflow and demonstrates structured handling of large numeric data.


/**********************************************************************************************************************************************************
*Title		: main function(Driver function)
*Description	: This function is used as the driver function for the all the functions
***************************************************************************************************************************************************************/
#include "apc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

/* Include your list header here */

int main(int argc, char *argv[])
{
    char op; 
    char *num1, *num2;

    // Validate CLA and convert operator string to char
    if (read_validate_CLA(argc, argv, &op) != SUCCESS)
        return 1;

    num1 = argv[1];
    num2 = argv[3];

    int sign1 = 0, sign2 = 0; // 0 = positive, 1 = negative

    // ---------- Detect sign of first number ----------
    if (num1[0] == '-')
    {
        sign1 = 1;
        num1++;
    }
    else if (num1[0] == '+')
    {
        num1++;
    }

    // ---------- Detect sign of second number ----------
    if (num2[0] == '-')
    {
        sign2 = 1;
        num2++;
    }
    else if (num2[0] == '+')
    {
        num2++;
    }

    // ---------- Linked list declarations ----------
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    // ---------- Fill first number DLL ----------
    for (int i = 0; num1[i] != '\0'; i++)
        insert_last(&head1, &tail1, num1[i] - '0');

    // ---------- Fill second number DLL ----------
    for (int i = 0; num2[i] != '\0'; i++)
        insert_last(&head2, &tail2, num2[i] - '0');

    int result_sign = 0;

    // ---------- Perform operation ----------
    if (op == '+') //addition operation
    {
        if (sign1 == sign2)
        {
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            result_sign = sign1;
        }
        else
        {
            int cmp = compare_list(head1, head2);
            if (cmp >= 0)
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                result_sign = sign1;
            }
            else
            {
                subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                result_sign = sign2;
            }
        }
    }
    else if (op == '-') //subtraction operation
    {
        if (sign1 != sign2)
        {
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            result_sign = sign1;
        }
        else
        {
            int cmp = compare_list(head1, head2);
            if (cmp >= 0)
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                result_sign = sign1;
            }
            else
            {
                subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                result_sign = !sign1;
            }
        }
    }
    else if (op == 'x') //multiplication operation
    {
        multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);

        
	if (sign1 != sign2)
		result_sign = 1;
	else
		result_sign = 0;
        
    }
    else if (op == '/') //division operation
    {
        // Handle division 
        int status = division(head1, tail1, head2, tail2, &headR, &tailR);
        if (status == FAILURE)
        {
            printf("Error: Division by zero or invalid input\n");
            return 1;
        }

        // Set sign for division
        if (sign1 != sign2)
		result_sign = 1;
	else
		result_sign = 0;
	
    }
    else
    {
        printf("Invalid operator\n"); //check for invalid operator
        return 1;
    }

    // ---------- Output ----------
    printf("Result : ");
    if (result_sign)
        printf("-");

    print_res(headR);  // Print the result
    printf("\n");

    return 0;
}


