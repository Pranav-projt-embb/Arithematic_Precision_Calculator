/*
Name : Pranav More
Batch id: 26018f_380
Project Name : APC
Project Discrpition : Performing arithematic operations(addition,subtraction,multiplication,division)
 on two user given integer type numbers only which can be of any length that normal calculator cannot
 calulate.Storing each digit of two operands in doubly linked list then performing calculation.

*/


#include "apc.h"

/* print '-' only when result is negative and not zero */
static void print_result(Dlist *headR, int sign)
{
	if (sign && headR && !(headR->data == 0 && headR->next == NULL))
		printf("-");
	print_list(headR);
}

int main(int argc,char *argv[])
{
	/* Declare the pointers */
	Dlist *head1=NULL, *tail1=NULL;
	Dlist *head2=NULL, *tail2=NULL;
	Dlist *headR=NULL, *tailR=NULL;
	int sign1 = 0, sign2 = 0, signR = 0;      /* 0 = positive, 1 = negative */

	if(argc != 4)
	{
		printf("Invaild Input: Only two operands and one operator allowed\n");
		return FAILURE;
	}

	/* take the sign out of the operands, then only digits remain */
	if (argv[1][0] == '-')
	{
		sign1 = 1;
		argv[1]++;
	}
	if (argv[3][0] == '-')
	{
		sign2 = 1;
		argv[3]++;
	}

	if((digit_to_list(&head1,&tail1,&head2,&tail2,argv)) == FAILURE)
		return FAILURE;

	char operator=argv[2][0];

	switch (operator)
	{
		case '+':
		case '-':
			if (operator == '-')
				sign2 = !sign2;               /* a - b  =  a + (-b) */

			if (sign1 == sign2)               /* same sign: add, keep the sign */
			{
				addition(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				signR = sign1;
			}
			else if (list_compare(&head1,&tail1,&head2,&tail2) == 1)
			{                                 /* different sign: bigger - smaller */
				subtraction(&head1,&tail1,&head2,&tail2,&headR,&tailR);
				signR = sign1;                /* sign of the bigger number */
			}
			else
			{
				subtraction(&head2,&tail2,&head1,&tail1,&headR,&tailR);
				signR = sign2;
			}
			print_result(headR, signR);
			break;
		case 'x':
		case 'X':
			multiplication(&head1,&tail1,&head2,&tail2,&headR,&tailR);
			signR = sign1 ^ sign2;            /* same sign +, different sign - */
			print_result(headR, signR);
			break;
		case '/':
			if (division(&head1,&tail1,&head2,&tail2,&headR,&tailR) == SUCCESS)
			{
				signR = sign1 ^ sign2;
				print_result(headR, signR);
			}
			break;
		default:
			printf("Invalid Input:-( Try again...\n");
	}

	free_list(&head1,&tail1);
	free_list(&head2,&tail2);
	free_list(&headR,&tailR);
	return 0;
}
