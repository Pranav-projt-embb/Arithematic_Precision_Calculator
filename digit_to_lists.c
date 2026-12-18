#include "apc.h"

/* Validate one string and store its digits (insert at last) */
int store_number(Dlist **head, Dlist **tail, char *str)
{
	if (str[0] == '\0')
	{
		printf("Invalid Input: Empty operand!!!\n");
		return FAILURE;
	}
	for (int i = 0; str[i] != '\0'; i++)
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
		{
			printf("Invalid Input: Only digits are allowed!!!\n");
			return FAILURE;
		}
		if (insert_at_last(head, tail, str[i] - '0') == FAILURE)
		{
			printf("Memory allocation failed\n");
			return FAILURE;
		}
	}
	return SUCCESS;
}

int digit_to_list(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,char *argv[])
{
	if (store_number(head1, tail1, argv[1]) == FAILURE ||
	    store_number(head2, tail2, argv[3]) == FAILURE)
	{
		free_list(head1, tail1);
		free_list(head2, tail2);
		return FAILURE;
	}
	return SUCCESS;
}

int insert_at_last(Dlist **head, Dlist **tail, int data)
{
	Dlist *new_node = malloc(sizeof(Dlist));
	if (new_node == NULL)
		return FAILURE;

	new_node->data = data;
	new_node->prev = NULL;
	new_node->next = NULL;

	if (*head == NULL)
		*head = *tail = new_node;
	else
	{
		new_node->prev = *tail;
		(*tail)->next = new_node;
		*tail = new_node;
	}
	return SUCCESS;
}
int insert_at_first(Dlist **head, Dlist **tail, int data)
{
	Dlist *new_node = malloc(sizeof(Dlist));
	if (new_node == NULL)
		return FAILURE;

	new_node->data = data;
	new_node->prev = NULL;
	new_node->next = NULL;

	if (*head == NULL)
		*head = *tail = new_node;
	else
	{
		new_node->next = *head;
		(*head)->prev = new_node;
		*head = new_node;
	}
	return SUCCESS;
}

int list_compare(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2)
{
	Dlist *temp1 = *head1;
	Dlist *temp2 = *head2;
	int list1_count = 0,list2_count = 0;
	while(temp1)
	{
		list1_count++;
		temp1 = temp1->next;
	}
	while(temp2)
	{
		list2_count++;
		temp2 = temp2->next;
	}
	if(list1_count > list2_count)
		return 1;
	else if(list1_count < list2_count)
		return 0;
	else
	{
		temp1 = *head1, temp2 = *head2;
		if(temp1->data > temp2->data)
			return 1;
		else if(temp1->data < temp2->data)
			return 0;
		else                           
		{
			while(temp1 && temp2)
			{
				if(temp1->data > temp2->data)
					return 1;
				else if(temp1->data < temp2->data)
					return 0;
				temp1 = temp1->next;
				temp2 = temp2->next;
			}
			return 1;               /* all digits equal */
		}
	}
}

void free_list(Dlist **head, Dlist **tail)
{
	Dlist *temp;
	while (*head)
	{
		temp = *head;
		*head = (*head)->next;
		free(temp);
	}
	*tail = NULL;
}

void print_list(Dlist *head)
{
	for (; head; head = head->next)
		printf("%d", head->data);
	printf("\n");
}