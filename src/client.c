/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:35 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/23 15:21:01 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

#define TIME 600

int	main(int argc, char **argv)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (argc == 3)
	{
		while (argv[2][j])
		{
			while (i < 8)
			{
				if ((argv[2][j] >> (7 - i)) & 1)
					kill(atoi(argv[1]), SIGUSR1);
				else
					kill(atoi(argv[1]), SIGUSR2);
				usleep(TIME);
				i++;
			}
			i = 0;
			j++;
		}
	}
	printf("\n");
	return (0);
}
