/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 12:23:08 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/12 09:44:50 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
// Verifica se a string contém apenas um número válido
bool	is_valid_number(char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (false);
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (false);
		str++;
	}
	return (true);
}

// Verifica se o número já está na pilha
bool	has_duplicates(t_stack *stack, int num)
{
	t_node	*current;

	current = stack->top;
	while (current)
	{
		if (current->value == num)
			return (true);
		current = current->next;
	}
	return (false);
}

void	add_to_stack(t_stack *stack, int num)
{
	t_node	*new_node;
	t_node	*current;

	new_node = malloc(sizeof(t_node));
	if (!new_node)
		exit(1);
	new_node->value = num;
	new_node->next = NULL;
	if (stack->top == NULL)
		stack->top = new_node;
	else
	{
		current = stack->top;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
	stack->size++;
}

int	is_within_int_range(const char *str)
{
	long	num;
	int		len;

	len = ft_strlen(str);
	num = ft_atoi(str);
	if (num >= INT_MIN && num <= INT_MAX && len <= 20)
		return (1);
	return (0);
}

void	free_all(char **av, t_stack *stack)
{
	free_split(av);
	free_stack(stack);
	ft_printf("\033[32mError\033[0m\n");
	exit(1);
}
