#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    struct node *temp1 = tail1, *temp2 = tail2;
    int carry = 0; // initialize carry for addition

    // loop until both lists are fully traversed
    while (temp1 != NULL || temp2 != NULL)
    {
        int sum = 0, rem = 0;

        // use 0 if node is NULL
        int val1 = (temp1 != NULL) ? temp1->data : 0;
        int val2 = (temp2 != NULL) ? temp2->data : 0;

        sum = val1 + val2 + carry; // calculate sum including carry

        if (sum > 9)
        {
            rem = sum % 10;
            carry = sum / 10; // update carry
            insert_first(headR, tailR, rem); // insert result digit
        }
        else
        {
            carry = 0;
            rem = sum;
            insert_first(headR, tailR, rem);
        }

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

    // if carry remains, insert it
    if (carry == 1)
    {
        insert_first(headR, tailR, carry);
    }
}