/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 10:16:36 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/12 13:33:02 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_max_num(t_stack *stack)
{
	int		max_num;
	t_node	*current;

	max_num = INT_MIN;
	current = stack->top;
	while (current)
	{
		if (current->value > max_num)
			max_num = current->value;
		current = current->next;
	}
	return (max_num);
}

static int	*fill_array(t_stack *a)
{
	int		*arr;
	int		i;
	t_node	*current;

	arr = malloc(a->size * sizeof(int));
	if (!arr)
		return (NULL);
	i = 0;
	current = a->top;
	while (current)
	{
		arr[i++] = current->value;
		current = current->next;
	}
	return (arr);
}

static	void	normalize_ind(t_stack *a)
{
	t_node	*current;
	int		*arr;
	int		i;

	arr = fill_array(a);
	if (!arr)
		return ;
	quick_sort(arr, 0, a->size - 1);
	current = a->top;
	while (current)
	{
		i = -1;
		while (++i < a->size)
		{
			if (current->value == arr[i])
			{
				current->value = i;
				break ;
			}
		}
		current = current->next;
	}
	free(arr);
}

static int	distribute(t_stack *a, t_stack *b, int size, int bit_position)
{
	int	count_pb;
	int	j;

	count_pb = 0;
	j = 0;
	while (j < size)
	{
		if (((a->top->value >> bit_position) & 1) == 0)
		{
			pb(a, b);
			count_pb++;
		}
		else
			ra(a);
		j++;
	}
	return (count_pb);
}

void	sort_lg(t_stack *a, t_stack *b)
{
	int	size;
	int	max_num;
	int	max_bits;
	int	i;
	int	count_pb;

	normalize_ind(a);
	size = a->size;
	max_num = find_max_num(a);
	max_bits = 0;
	while ((max_num >> max_bits) != 0)
		max_bits++;
	i = 0;
	while (i < max_bits)
	{
		count_pb = distribute(a, b, size, i);
		while (count_pb--)
			pa(b, a);
		i++;
	}
}
