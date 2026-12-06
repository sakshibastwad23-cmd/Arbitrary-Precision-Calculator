
#include "apc.h"

/* Insert a digit at the beginning */
Dlist *insert_first(Dlist *head, int digit)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return NULL;

    new->data = digit;
    new->link = head;

    return new;
}

/* Insert a digit at the end */
Dlist *insert_last(Dlist *head, int digit)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return head;

    new->data = digit;
    new->link = NULL;

    if (head == NULL)
        return new;

    Dlist *temp = head;

    while (temp->link != NULL)
        temp = temp->link;

    temp->link = new;

    return head;
}

/* Create a linked list from a number string */
Dlist *create_list(const char *num)
{
    if (num == NULL || num[0] == '\0')
        return NULL;

    Dlist *head = NULL;
    Dlist *tail = NULL;

    int len = strlen(num);

    for (int i = len - 1; i >= 0; i--)
    {
        if (num[i] < '0' || num[i] > '9')
        {
            free_list(head);
            return NULL;
        }

        Dlist *new = malloc(sizeof(Dlist));

        if (new == NULL)
        {
            free_list(head);
            return NULL;
        }

        new->data = num[i] - '0';
        new->link = NULL;

        if (head == NULL)
            head = new;
        else
            tail->link = new;

        tail = new;
    }

    return head;
}

/* Free the entire linked list */
void free_list(Dlist *head)
{
    while (head != NULL)
    {
        Dlist *temp = head;
        head = head->link;
        free(temp);
    }
}

/* Count digits */
static int count_nodes(const Dlist *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->link;
    }

    return count;
}

/* Get digit at a particular position */
static int get_digit(const Dlist *head, int position)
{
    int i = 0;

    while (head != NULL && i < position)
    {
        head = head->link;
        i++;
    }

    if (head == NULL)
        return 0;

    return head->data;
}

/* Compare two positive numbers */
int compare_lists(const Dlist *a, const Dlist *b)
{
    int len1 = count_nodes(a);
    int len2 = count_nodes(b);

    /* Remove unnecessary leading zeros */
    while (len1 > 1 && get_digit(a, len1 - 1) == 0)
        len1--;

    while (len2 > 1 && get_digit(b, len2 - 1) == 0)
        len2--;

    /* Compare number of digits */
    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    /* Compare from most significant digit */
    for (int i = len1 - 1; i >= 0; i--)
    {
        int d1 = get_digit(a, i);
        int d2 = get_digit(b, i);

        if (d1 > d2)
            return 1;

        if (d1 < d2)
            return -1;
    }

    return 0;
}

/* Print the complete number */
void print_number(const Dlist *head)
{
    if (head == NULL)
    {
        printf("0");
        return;
    }

    int len = count_nodes(head);

    /* Ignore unnecessary leading zeros */
    while (len > 1 && get_digit(head, len - 1) == 0)
        len--;

    /* Print from most significant digit */
    for (int i = len - 1; i >= 0; i--)
    {
        printf("%d", get_digit(head, i));
    }
}

/* Validate positive and negative numbers */
int validate_number(char *num)
{
    int i = 0;

    if (num == NULL || num[0] == '\0')
        return 0;

    /* Allow + or - sign */
    if (num[0] == '-' || num[0] == '+')
        i++;

    /* Sign alone is invalid */
    if (num[i] == '\0')
        return 0;

    /* Check remaining characters */
    while (num[i] != '\0')
    {
        if (num[i] < '0' || num[i] > '9')
            return 0;

        i++;
    }

    return 1;
}
