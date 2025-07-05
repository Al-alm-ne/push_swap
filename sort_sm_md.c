/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_sm_md.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/14 14:41:11 by alde-alm          #+#    #+#             */
/*   Updated: 2025/02/14 16:31:12 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_sm(t_stack *a)
{
	int	t;
	int	tn;
	int	tnn;

	t = a->top->value;
	tn = a->top->next->value;
	tnn = a->top->next->next->value;
	if (a->size == 2 && t > tn)
		sa(a);
	else if (a->size == 3)
	{
		if (t > tn && tn < tnn && t < tnn)
			sa(a);
		else if (t > tn && tn > tnn)
			(sa(a), rra(a));
		else if (t > tn && t > tnn && tn < tnn)
			ra(a);
		else if (t < tn && t < tnn && tn > tnn)
			(sa(a), ra(a));
		else if (t < tn && t > tnn)
			rra(a);
	}
}

static void	move_min_to_top(t_stack *a, t_stack *b, int min_index)
{
	int	i;

	i = 0;
	if (min_index <= a->size / 2)
	{
		while (i++ < min_index)
			ra(a);
	}
	else
	{
		while (i++ < a->size - min_index)
			rra(a);
	}
	pb(a, b);
}

static void	move_to_a(t_stack *a, t_stack *b)
{
	while (b->size > 0)
		pa(b, a);
}

void	sort_md(t_stack *a, t_stack *b)
{
	t_node	*temp;
	int		min;
	int		min_index;
	int		index;

	while (a->size > 3)
	{
		temp = a->top;
		min = a->top->value;
		min_index = 0;
		index = 0;
		while (temp)
		{
			if (temp->value < min)
			{
				min = temp->value;
				min_index = index;
			}
			temp = temp->next;
			index++;
		}
		move_min_to_top(a, b, min_index);
	}
	sort_sm(a);
	move_to_a(a, b);
}
