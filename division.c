#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* divide by zero check */
	Dlist *chk = *head2;
	while (chk && chk->data == 0)
		chk = chk->next;
	if (chk == NULL)
	{
		printf("Error: Division by zero is not allowed\n");
		return FAILURE;
	}

	Dlist *head3 = NULL, *tail3 = NULL;      /* running remainder (LIST3) */
	Dlist *headT = NULL, *tailT = NULL;      /* subtraction result */
	Dlist *temp = *head1;
	int count;

	while (temp)
	{
		/* bring down next digit; replace a lone 0 instead of building "03" */
		if (head3 && head3 == tail3 && head3->data == 0)
			head3->data = temp->data;
		else
			insert_at_last(&head3, &tail3, temp->data);

		count = 0;
		while (list_compare(&head3, &tail3, head2, tail2) == 1)   /* LIST3 >= LIST2 */
		{
			subtraction(&head3, &tail3, head2, tail2, &headT, &tailT);
			free_list(&head3, &tail3);
			head3 = headT;
			tail3 = tailT;
			headT = tailT = NULL;
			count++;
		}
		insert_at_last(headR, tailR, count);   /* one quotient digit per bring-down */
		temp = temp->next;
	}
	free_list(&head3, &tail3);                 /* head3 held the remainder */

	/* remove leading zeros from quotient, keep at least one digit */
	while (*headR && (*headR)->data == 0 && (*headR)->next)
	{
		Dlist *del = *headR;
		*headR = del->next;
		(*headR)->prev = NULL;
		free(del);
	}
	return SUCCESS;
}