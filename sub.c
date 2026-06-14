#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow_flag = 0; // initialize borrow

    node *temp1 = tail1;
    node *temp2 = tail2;

    delete_list(headR, tailR); // clear result list before starting

    // traverse both lists from last digit
    while (temp1 != NULL || temp2 != NULL)
    {
        // get values, use 0 if node is NULL
        int val1 = (temp1 != NULL) ? temp1->data : 0;
        int val2 = (temp2 != NULL) ? temp2->data : 0;

        int sub = val1 - val2 - borrow_flag; // perform subtraction

        if (sub < 0)
        {
            sub += 10;
            borrow_flag = 1; // set borrow for next step
        }
        else
        {
            borrow_flag = 0;
        }

        insert_first(headR, tailR, sub); // insert result digit

        // move to previous nodes
        if (temp1 != NULL)
        {
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            temp2 = temp2->prev;
        }
    }

    remove_pre_zeros(headR); // remove leading zeros
}