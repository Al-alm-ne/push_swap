/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/04 12:23:44 by alde-alm          #+#    #+#             */
/*   Updated: 2025/03/12 12:45:59 by alde-alm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <limits.h>
# include <ctype.h>
# include <stdio.h>
# include <stdbool.h>
# include <stddef.h>
# include <unistd.h>
# include <stdarg.h>

// Estrutura de um nó da lista encadeada
typedef struct s_node
{
	int				value;
	struct s_node	*next;
}	t_node;
// Estrutura do stack principal
typedef struct s_stack
{
	t_node	*top;// Topo da pilha
	int		size;// Número de elementos na pilha
}	t_stack;

int		ft_isdigit(int c);
int		ft_printf(const char *str, ...);
int		ft_print_int(int num);
int		ft_print_str(char *str);
int		is_within_int_range(const char *str);
long	ft_atoi(const char *str);
size_t	ft_strlen(const char *str);
size_t	ft_strlcpy(char *dest, const char *src, size_t size);
char	**ft_split(char const *s, char c);
bool	is_valid_number(char *str);
bool	is_sorted(t_stack *a);
bool	has_duplicates(t_stack *stack, int num);
void	add_to_stack(t_stack *stack, int num);
void	free_all(char **av, t_stack *stack);
void	free_stack(t_stack *stack);
void	free_split(char **split);
void	print_stack(t_stack *stack);
void	parse_args_no_quot(int ac, char **av, t_stack *a);
void	quick_sort(int *arr, int low, int high);
void	pa(t_stack *a, t_stack *b);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);
void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	sort_sm(t_stack *a);
void	sort_md(t_stack *a, t_stack *b);
void	sort_lg(t_stack *a, t_stack *b);

#endif
