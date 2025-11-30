/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   n_queens.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkarippa <jkarippa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 09:20:20 by jkarippa          #+#    #+#             */
/*   Updated: 2025/11/20 09:22:32 by jkarippa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> #include <stdlib.h> #include <unistd.h>

/* ----------------------
Step 1: Check if placing a queen is safe
- board: current placement of queens - col: current column
- row: candidate row for this column - returns 1 if safe,
0 if conflict
---------------------- */
int	is_safe(int *board, int col, int row)
{
	int	diff;

	for (int i = 0; i < col; i++)
	{
		diff = board[i] - row;
		if (diff < 0)
			diff = -diff;
		if (diff == col - i || board[i] == row)
			return (0);
	}
	return (1);
}

/* ----------------------
Step 2: Print a solution
---------------------- */
void	print_solution(int *board, int n)
{
	char	buf[12];
	int		len;

	for (int i = 0; i < n; i++)
	{
		len = snprintf(buf, sizeof(buf), "%d", board[i]);
		write(1, buf, len);
		if (i < n - 1)
			write(1, " ", 1);
	}
	write(1, "\n", 1);
}

/* ---------------------- Step 3: Recursive backtracking
- col: current column
- board: array storing row indices of queens
---------------------- */
void	solve(int *board, int n, int col)
{
	if (col == n)
	{
		print_solution(board, n);
		return ;
	}
	for (int row = 0; row < n; row++)
	{
		if (is_safe(board, col, row))
		{
			board[col] = row;
			solve(board, n, col + 1);
		}
	}
}

/* ---------------------- 
Step 4: Main function - Read n from argv
- Allocate board array
- Start backtracking
---------------------- */
int	main(int argc, char **argv)
{
	int	n;
	int	*board;

	if (argc != 2)
		return (1);
	n = atoi(argv[1]);
	if (n <= 0)
		return (1);
	board = malloc(sizeof(int) * n);
	if (!board)
		return (1);
	solve(board, n, 0);
	free(board);
	return (0);
}
