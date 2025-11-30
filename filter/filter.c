/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkarippa <jkarippa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 09:19:23 by jkarippa          #+#    #+#             */
/*   Updated: 2025/11/20 09:19:53 by jkarippa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// filter

// filter.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 4096
#endif

static void	filter(char *s, const char *pat)
{
	int	plen;
	int	i;
	int	j;

	plen = strlen(pat);
	i = 0;
	while (s[i])
	{
		j = 0;
		while (pat[j] && s[i + j] && s[i + j] == pat[j])
			j++;
		if (j == plen)
		{
			for (int k = 0; k < plen; k++)
				write(1, "*", 1);
			i += plen;
		}
		else
		{
			write(1, s + i, 1);
			i++;
		}
	}
}
int	main(int ac, char **av)
{
	char	buf[BUFFER_SIZE];
	ssize_t	r;

	if (ac != 2)
		return (1);
	r = read(0, buf, BUFFER_SIZE);
	if (r <= 0)
		return (0);
	buf[r] = '\0';
	filter(buf, av[1]);
	return (0);
}

// TEST ok !!!

// int main(int ac, char **av)
// {
//     char buf[BUFFER_SIZE];
//     char *res = NULL;
//     ssize_t r;
//     size_t total = 0;

//     if (ac != 2) return (1);
//     while ((r = read(0, buf, BUFFER_SIZE)) > 0)
//     {
//         char *tmp = realloc(res, total + r + 1);
//         if (!tmp) { free(res); return (1); }
//         res = tmp;
//         memcpy(res + total, buf, r);
//         total += r;
//         res[total] = '\0';
//     }
//     if (!res) return (0);
//     filter(res, av[1]);
//     free(res);
//     return (0);
// }
// TEST ok !!!