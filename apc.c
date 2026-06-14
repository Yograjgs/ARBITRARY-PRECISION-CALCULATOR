#include "apc.h"
#include <ctype.h>

/*---------------- CREATE LIST ----------------*/
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;
    while (opr[i] != '\0')
    {
        int digit = opr[i] - '0';
        insert_last(head, tail, digit); 
        i++;
    }    
}

/*---------------- CLI VALIDATION ----------------*/
int is_number(char *str)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
        i = 1;

    if (str[i] == '\0')
        return FAILURE;

    for (; str[i] != '\0'; i++)
    {
        if (!isdigit(str[i]))
            return FAILURE;
    }

    return SUCCESS;
}

int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage: ./a.out <operand1> <operator> <operand2>\n");
        return FAILURE;
    }

    if (is_number(argv[1]) == FAILURE)
    {
        printf("Argument 1 (%s) is NOT numeric\n", argv[1]);
        return FAILURE;
    }

    if (is_number(argv[3]) == FAILURE)
    {
        printf("Argument 2 (%s) is NOT numeric\n", argv[3]);
        return FAILURE;
    }

    char oper = argv[2][0];

    if (!(oper == '+' || oper == '-' || oper == 'x' || oper == 'X' || oper == '/'))
    {
        printf("Invalid operator: %c\n", oper);
        return FAILURE;
    }

    return SUCCESS;
}


/*---------------- INSERT FIRST ----------------*/
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

/*---------------- INSERT LAST ----------------*/
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

/*---------------- DELETE LIST ----------------*/
int delete_list(node **head, node **tail)
{
    if (*head == NULL)
        return FAILURE;

    node *temp = *head;
    while (temp != NULL)
    {
        node *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = *tail = NULL;
    return SUCCESS;
}

/*---------------- PRINT LIST ----------------*/
void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

/*---------------- LIST LENGTH ----------------*/
int list_len(node *head)
{
    int count = 0;
    node *temp = head;
    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }
    return count;
}

/*---------------- COMPARE LIST ----------------*/
int compare_list(node *head1, node *head2)
{
    int len1 = 0, len2 = 0;
    node *temp1 = head1, *temp2 = head2;

    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }

    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    if (len1 > len2)
    {
        return OPERAND1;
    }
    else if (len2 > len1)
    {
        return OPERAND2;
    }
    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return OPERAND1;
        else if (head2->data > head1->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0; // equal
}

/*---------------- REMOVE INITIAL ZEROS ----------------*/
void remove_pre_zeros(node **head)
{
    node *temp;
    while (*head != NULL && (*head)->data == 0)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
        if (*head) (*head)->prev = NULL;
    }

    // Keep at least a single 0
    if (*head == NULL)
        insert_first(head, head, 0);
}

/*--------------- Operation Decident -------------------*/

int operation_decident(char *argv[], char oper, node *head1, node *tail1,
                       node *head2, node *tail2, node **headR, node **tailR)
{
    int pos_flag1 = 0, pos_flag2 = 0;
    int neg_flag1 = 0, neg_flag2 = 0;

    // identify sign of operand 1
    if (isdigit(argv[1][0]) || argv[1][0] == '+')
    {
        pos_flag1 = 1;
    }
    else if (argv[1][0] == '-')
    {
        neg_flag1 = 1;
    }

    // identify sign of operand 2
    if (isdigit(argv[3][0]) || argv[3][0] == '+')
    {
        pos_flag2 = 1;
    }
    else if (argv[3][0] == '-')
    {
        neg_flag2 = 1;
    }

    switch (oper)
    {
        // ================= ADDITION =================
        case '+':
        {
            if (pos_flag1 && pos_flag2)
            {
                addition(tail1, tail2, headR, tailR);
            }
            else if (pos_flag1 && neg_flag2)   // A + (-B)
            {
                int res = compare_list(head1, head2);

                if (res == OPERAND1)
                {
                    subtraction(tail1, tail2, headR, tailR);
                }
                else
                {
                    subtraction(tail2, tail1, headR, tailR);
                    printf("-");
                }
            }
            else if (neg_flag1 && pos_flag2)   // (-A) + B
            {
                int res = compare_list(head1, head2);

                if (res == OPERAND2)
                {
                    subtraction(tail2, tail1, headR, tailR);
                }
                else
                {
                    subtraction(tail1, tail2, headR, tailR);
                    printf("-");
                }
            }
            else if (neg_flag1 && neg_flag2)   // (-A) + (-B)
            {
                addition(tail1, tail2, headR, tailR);
                printf("-");
            }

            break;
        }

        // ================= SUBTRACTION =================
        case '-':
        {
            if (pos_flag1 && pos_flag2)
            {
                int res = compare_list(head1, head2);

                if (res == OPERAND1)
                {
                    subtraction(tail1, tail2, headR, tailR);
                }
                else
                {
                    subtraction(tail2, tail1, headR, tailR);
                    printf("-");
                }
            }
            else if (pos_flag1 && neg_flag2)   // A - (-B)
            {
                addition(tail1, tail2, headR, tailR);
            }
            else if (neg_flag1 && pos_flag2)   // (-A) - B
            {
                addition(tail1, tail2, headR, tailR);
                printf("-");
            }
            else if (neg_flag1 && neg_flag2)   // (-A) - (-B)
            {
                int res = compare_list(head1, head2);

                if (res == OPERAND2)
                {
                    subtraction(tail2, tail1, headR, tailR);
                }
                else
                {
                    subtraction(tail1, tail2, headR, tailR);
                    printf("-");
                }
            }
            break;
        }

        // ================= MULTIPLICATION =================
        case 'x':
        {
            multiplication(tail1, tail2, headR, tailR); // perform multiplication

            // sign handling
            if ((pos_flag1 && pos_flag2) || (neg_flag1 && neg_flag2))
            {
                printf("+");
            }
            else
            {
                printf("-");
            }
            break;
        }

        // ================= DIVISION =================
        case '/':
        {
            division(head1, head2, tail2, headR, tailR);

            // sign rule
            if ((pos_flag1 && pos_flag2) || (neg_flag1 && neg_flag2))
            {
                printf("+");
            }
            else
            {
                printf("-");
            }
            break;
        }

        default:
            printf("Invalid Operator\n");
    }

    return 0;
}