/*
	NAME    :  Arbitrary Precision Calculator
	AUTHOR  :  Yograj G S
	
	Project Description  :  To perform Addition, Subtraction, Multiplication and Division.
*/


//--------------------> Validation <--------------------------------//

	// 1) It must contain 4 arguments
	// 2) if no print an error and usage message then return FAILURE

	//-->Check both Operands

	//3)It must contain numerical charater
	//4)If no print an error and return FAILURE

	// Create 2 lists of operands
	//1)head1 , tail1->operand1;
	//2)head2 , tail2 -> operand2;

	//3)Fetch character by character
	//4)Convert a char into a digit

	//5)Store the digit into linked list using insert_last	
    // Remove pre zeros

//--------------------------------------------------------------------//


#include <stdio.h>
#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    // validate command line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return 0;
    }

    // skip sign if present and store first number
    int i = (argv[1][0] == '-' || argv[1][0] == '+') ? 1 : 0;
    for (; argv[1][i] != '\0'; i++)
    {
        insert_last(&head1, &tail1, argv[1][i] - '0');
    }

    // skip sign if present and store second number
    i = (argv[3][0] == '-' || argv[3][0] == '+') ? 1 : 0;
    for (; argv[3][i] != '\0'; i++)
    {
        insert_last(&head2, &tail2, argv[3][i] - '0');
    }

    char oper = argv[2][0]; // get operator (+, -, *)

    // decide and perform operation
    operation_decident(argv, oper, head1, tail1, head2, tail2, &headR, &tailR);

    print_list(headR); // display result

    return 0;
}