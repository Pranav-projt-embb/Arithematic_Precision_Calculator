#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	Dlist *temp2 = *tail2;
	int count = 0, carry, mul;
	Dlist *headResult1 = NULL, *tailResult1 = NULL;
	Dlist *headResult2 = NULL, *tailResult2 = NULL;

	while (temp2)
	{
		Dlist *temp1 = *tail1;
		carry = 0;

		for (int i = count; i > 0; i--)
			insert_at_first(&headResult2, &tailResult2, 0);

		while (temp1)
		{
			mul = temp1->data * temp2->data + carry;
			insert_at_first(&headResult2, &tailResult2, mul % 10);
			carry = mul / 10;
			temp1 = temp1->prev;
		}
		if (carry)
			insert_at_first(&headResult2, &tailResult2, carry);

		addition(&headResult1, &tailResult1, &headResult2, &tailResult2, headR, tailR);
		free_list(&headResult1, &tailResult1);
		free_list(&headResult2, &tailResult2);
		headResult1 = *headR;
		tailResult1 = *tailR;
		*headR = *tailR = NULL;

		count++;
		temp2 = temp2->prev;
	}

	*headR = headResult1;
	*tailR = tailResult1;

	/* remove leading zeros, keep at least one digit */
	while (*headR && (*headR)->data == 0 && (*headR)->next)
	{
		Dlist *del = *headR;
		*headR = del->next;
		(*headR)->prev = NULL;
		free(del);
	}
	return SUCCESS;
}