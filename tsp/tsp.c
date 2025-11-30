/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tsp.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jkarippa <jkarippa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 19:53:01 by jkarippa          #+#    #+#             */
/*   Updated: 2025/11/20 09:19:03 by jkarippa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <float.h>
#include <math.h>
#include <stdio.h>

#define MAX_POINTS 11

// ----------------------
// Step 1: Read coordinates from stdin
// Returns the number of cities read
// ----------------------
int	read_coordinates(float x[], float y[])
{
	int	count;

	count = 0;
	float a, b;
	// Read coordinates until end of input or max points reached
	while (count < MAX_POINTS && fscanf(stdin, "%f, %f", &a, &b) == 2)
	{
		x[count] = a;
		y[count] = b;
		count++;
	}
	return (count);
}

// ----------------------
// Step 2: Compute distance matrix
// dist[i][j] = distance from city i to city j
// ----------------------
void	compute_distance_matrix(int count, float x[], float y[],
		float dist[MAX_POINTS][MAX_POINTS])
{
	int		i;
	int		j;
	float	dx;
	float	dy;

	i = 0;
	// Loop over all cities for row
	while (i < count)
	{
		j = 0;
		// Loop over all cities for column
		while (j < count)
		{
			dx = x[i] - x[j];
			dy = y[i] - y[j];
			// Compute Euclidean distance
			dist[i][j] = sqrtf(dx * dx + dy * dy);
			j++;
		}
		i++;
	}
}

// ----------------------
// Step 3: Compute shortest TSP path using recursion
// depth = current position in permutation
// order[] = current city order
// dist[][] = distance matrix
// min_dist = pointer to minimum distance found
// ----------------------
void	tsp_simple(int depth, int n, int order[],
		float dist[MAX_POINTS][MAX_POINTS], float *min_dist)
{
	float	total;
	int		i;
	int		tmp;

	// Base case: full permutation
	if (depth == n)
	{
		total = 0;
		i = 0;
		// Compute total distance of this permutation
		while (i < n - 1)
		{
			total += dist[order[i]][order[i + 1]];
			i++;
		}
		// Add distance to return to starting city
		total += dist[order[n - 1]][order[0]];
		// Update minimum distance if smaller
		if (total < *min_dist)
		{
			*min_dist = total;
		}
		return ;
	}
	i = depth;
	// Loop over remaining cities to swap into current position
	while (i < n)
	{
		// Swap city into current position
		tmp = order[depth];
		order[depth] = order[i];
		order[i] = tmp;
		// Recurse to fill next position
		tsp_simple(depth + 1, n, order, dist, min_dist);
		// Swap back (backtracking)
		tmp = order[depth];
		order[depth] = order[i];
		order[i] = tmp;
		i++;
	}
}

// ----------------------
// Step 4: Print final shortest path
// ----------------------
void	print_shortest_path(float min_dist)
{
	printf("%.2f\n", min_dist);
}

// ----------------------
// Main function
// ----------------------
int	main(void)
{
	float	x[MAX_POINTS];
	float	y[MAX_POINTS];
	int		count;
	float	dist[MAX_POINTS][MAX_POINTS];
	int		order[MAX_POINTS];
	float	min_distance;
	int		i;

	i = 0;
	// Step 1: Read coordinates
	count = read_coordinates(x, y);
	// Step 2: Compute distance matrix
	compute_distance_matrix(count, x, y, dist);
	// Step 3: Initialize order array
	while (i < count)
	{
		order[i] = i;
		i++;
	}
	// Step 3: Find shortest TSP path
	min_distance = FLT_MAX;
	tsp_simple(1, count, order, dist, &min_distance);
	// Step 4: Print the shortest path length
	print_shortest_path(min_distance);
	return (0);
}
