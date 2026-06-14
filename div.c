#include "apc.h"

void division(node *head_l1, node *head_opr2, node *tail_opr2, node **headR, node **tailR)
{
    //Division by zero check
    if (head_opr2 == NULL || (head_opr2->data == 0 && head_opr2->next == NULL))
    {
        printf("Error: Division by zero\n");
        return;
    }

    node *temp = head_l1;

    node *head_opr1 = NULL, *tail_opr1 = NULL; 
    node *head_sub = NULL, *tail_sub = NULL;

    int count;
    int started = 0;   // To avoid leading zeros in quotient

    while (temp != NULL)
    {
        // To Bring down next digit
        insert_last(&head_opr1, &tail_opr1, temp->data);

        // Remove leading zeros
        remove_pre_zeros(&head_opr1);

        count = 0;

        // To Subtract divisor until remainder < divisor
        while (head_opr1 != NULL && compare_list(head_opr1, head_opr2) != OPERAND2)
        {
            if (count == 9)   // single digit only
                break;

            subtraction(tail_opr1, tail_opr2, &head_sub, &tail_sub);

            delete_list(&head_opr1, &tail_opr1);

            head_opr1 = head_sub;
            tail_opr1 = tail_sub;

            head_sub = NULL;
            tail_sub = NULL;

            count++;
        }

        // To store quotient digit (skip leading zero)
        if (count != 0 || started)
        {
            insert_last(headR, tailR, count);
            started = 1;
        }

        temp = temp->next;
    }

    // If result is zero
    if (!started)
    {
        insert_last(headR, tailR, 0);
    }
   
}