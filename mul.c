#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR1, node **tailR1)
{
    struct node *temp1 = tail1, *temp2 = tail2;
    struct node *head_AR = NULL, *tail_AR = NULL;

    int carry, count = 0; // carry for multiplication, count for shifting

    // traverse second number digits
    while (temp2 != NULL)
    {
        carry = 0;
        temp1 = tail1;

        struct node *headR2 = NULL, *tailR2 = NULL;

        // add zeros based on position (shift)
        for (int i = 0; i < count; i++)
        {
            insert_first(&headR2, &tailR2, 0);
        }

        // multiply each digit of first number
        while (temp1 != NULL)
        {
            int product = temp2->data * temp1->data + carry;
            int rem;

            if (product > 9)
            {
                rem = product % 10;
                carry = product / 10; // update carry
            }
            else
            {
                rem = product;
                carry = 0;
            }

            insert_first(&headR2, &tailR2, rem); // store result digit
            temp1 = temp1->prev;
        }

        // insert remaining carry
        if (carry > 0)
        {
            insert_first(&headR2, &tailR2, carry);
        }

        // first partial result assignment
        if (count == 0)
        {
            *headR1 = headR2;
            *tailR1 = tailR2;
        }
        else
        {
            // add partial result to previous result
            addition(*tailR1, tailR2, &head_AR, &tail_AR);

            delete_list(headR1, tailR1); // clear old result

            *headR1 = head_AR;
            *tailR1 = tail_AR;

            head_AR = NULL;
            tail_AR = NULL;
        }

        temp2 = temp2->prev; // move to next digit
        count++;
    }
}