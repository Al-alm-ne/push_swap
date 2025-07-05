/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 12:22:30 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/12 11:54:49 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	parse_args(int ac, char **av, t_stack *a)
{
	char	**args;
	int		i;
	int		num;

	i = 0;
	if (ac == 2)
	{
		args = ft_split(av[1], ' ');
		if (!args)
			exit(1);
		while (args[i])
		{
			if (!is_valid_number(args[i]) || !is_within_int_range(args[i]))
				free_all(args, a);
			num = ft_atoi(args[i]);
			if (has_duplicates(a, num))
				free_all(args, a);
			add_to_stack(a, num);
			i++;
		}
		free_split(args);
	}
	else
		parse_args_no_quot(ac, av, a);
}

void	parse_args_no_quot(int ac, char **av, t_stack *a)
{
	int	i;
	int	num;

	i = 1;
	while (i < ac)
	{
		if (!is_valid_number(av[i]) || !is_within_int_range(av[i]))
		{
			free_stack(a);
			ft_printf("\033[32mError\033[0m\n");
			exit(1);
		}
		num = ft_atoi(av[i]);
		if (has_duplicates(a, num))
		{
			free_stack(a);
			ft_printf("\033[32mError\033[0m\n");
			exit(1);
		}
		add_to_stack(a, num);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_stack	a;
	t_stack	b;

	a.top = NULL;
	a.size = 0;
	b.top = NULL;
	b.size = 0;
	if (ac == 1 || (ac == 2 && !av[1][0]))
		return (1);
	parse_args(ac, av, &a);
	if (!is_sorted(&a))
	{
		if (a.size <= 3)
			sort_sm(&a);
		else if (a.size <= 5)
			sort_md(&a, &b);
		else
			sort_lg(&a, &b);
	}
	free_stack(&a);
	free_stack(&b);
	return (0);
}
