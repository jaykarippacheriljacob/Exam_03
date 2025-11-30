/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   permutations.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkarippa <jkarippa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 21:02:05 by jkarippa          #+#    #+#             */
/*   Updated: 2025/11/20 09:15:25 by jkarippa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ----------------------
// Step 1: Simple bubble sort to sort string alphabetically
// ----------------------
void	sort_string(char *str, int len)
{
	char	tmp;

	for (int i = 0; i < len - 1; i++)
	{
		for (int j = 0; j < len - i - 1; j++)
			if (str[j] > str[j + 1])
			{
				tmp = str[j];
				str[j] = str[j + 1];
				str[j + 1] = tmp;
			}
	}
}

// ----------------------
// Step 2: Recursive function to generate all permutations in lex order
// str: sorted input string
// perm: current permutation being built
// used: array marking which characters are used
// depth: current index in perm
// len: length of str
// ----------------------
void	permutations(char *str, char *perm, int *used, int depth, int len)
{
	if (depth == len)
	{
		perm[depth] = '\0';
		printf("%s\n", perm);
		return ;
	}
	for (int i = 0; i < len; i++)
	{
		if (!used[i])
		{
			used[i] = 1;
			perm[depth] = str[i];
			permutations(str, perm, used, depth + 1, len);
			used[i] = 0;
		}
	}
}

// ----------------------
// Step 3: Main function
// Reads input string, sorts it, allocates memory, and prints permutations
// ----------------------
int	main(int argc, char **argv)
{
	int		len;
	char	*str;
	char	*perm;
	int		*used;

	if (argc != 2)
		return (1);
	len = strlen(argv[1]);
	str = malloc(len + 1);
	perm = malloc(len + 1);
	used = malloc(sizeof(int) * len);
	if (!str || !perm || !used)
		return (1);
	strcpy(str, argv[1]);
	sort_string(str, len);
	for (int i = 0; i < len; i++)
		used[i] = 0;
	permutations(str, perm, used, 0, len);
	free(str);
	free(perm);
	free(used);
	return (0);
}
