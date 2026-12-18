#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	Dlist *temp1 = *tail1;
	Dlist *temp2 = *tail2;
	int borrow = 0, diffr;

	while (temp1)
	{
		diffr = temp1->data - borrow;
		if (temp2)
		{
			diffr -= temp2->data;
			temp2 = temp2->prev;
		}
		if (diffr < 0)
		{
			diffr += 10;
			borrow = 1;
		}
		else
			borrow = 0;

		if (insert_at_first(headR, tailR, diffr) == FAILURE)
			return FAILURE;
		temp1 = temp1->prev;
	}

	/* remove leading zeros, but keep at least one digit */
	while (*headR && (*headR)->data == 0 && (*headR)->next)
	{
		Dlist *del = *headR;
		*headR = del->next;
		(*headR)->prev = NULL;
		free(del);
	}
	return SUCCESS;
}