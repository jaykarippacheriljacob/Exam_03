/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   powerset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkarippa <jkarippa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 09:16:45 by jkarippa          #+#    #+#             */
/*   Updated: 2025/11/20 09:16:51 by jkarippa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ----------------------
// Step 1: Parse command-line arguments
// Converts argv into target sum and integer array
// Returns the number of elements in the set
// Allocates memory for the set dynamically
// ----------------------
int	parse_arguments(int argc, char **argv, int *target, int **set)
{
	int	n;

	if (argc < 3)
		return (0);
	*target = atoi(argv[1]);
	n = argc - 2;
	*set = malloc(sizeof(int) * n);
	if (!*set)
		exit(1);
	for (int i = 0; i < n; i++)
		(*set)[i] = atoi(argv[i + 2]);
	return (n);
}

// ----------------------
// Step 2: Print a subset represented by a bitmask
// Iterates over the set and prints elements included in the subset
// Preserves the original order of elements
// Prints an empty line if the subset is empty
// ----------------------
void	print_subset(int *s, int n, unsigned int mask)
{
	int	first;

	first = 1;
	for (int i = 0; i < n; i++)
	{
		if (mask & (1U << i))
		{
			if (!first)
				printf(" ");
			printf("%d", s[i]);
			first = 0;
		}
	}
	printf("\n");
}

// ----------------------
// Step 3: Generate all subsets and print those whose sum equals target
// Uses bitmasking to iterate through all 2^n subsets
// Computes the sum of each subset
// Prints immediately if the sum equals the target
// Starts from mask = 0 to include the empty subset if target = 0
// ----------------------
void	generate_powerset(int *s, int n, int target)
{
	unsigned int	total;
	int				sum;

	total = 1U << n;
	for (unsigned int mask = 0; mask < total; mask++)
	{
		sum = 0;
		for (int i = 0; i < n; i++)
		{
			if (mask & (1U << i))
				sum += s[i];
		}
		if (sum == target)
			print_subset(s, n, mask);
	}
}

// ----------------------
// Step 4: Main function
// Parses input, generates powerset, and frees memory
// ----------------------
int	main(int argc, char **argv)
{
	int	*set;
	int	target;
	int	n;

	n = parse_arguments(argc, argv, &target, &set);
	if (n == 0)
		return (0);
	generate_powerset(set, n, target);
	free(set);
	return (0);
}
