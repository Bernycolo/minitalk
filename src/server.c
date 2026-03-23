/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:42 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/23 14:54:23 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>	// signal, sigemptyset, sigaddset, sigaction, kill
#include <stdlib.h>	// malloc, free, exit
#include <unistd.h>	// getpid, pause, sleep, usleep, write, 
#include <stdio.h>

static void	sig_handler(int sign)
{
	static unsigned char	result;
	static int				i;

	if (sign == SIGUSR1)
		result |= (1 << (7 - i));

	i++;
	if (i == 8)
	{
		write(1, &result, 1);
		i = 0;
		result = 0;
	}
	return ;
}

int	main(void)
{
	printf("El PID del server es: %d\n", getpid());
	if (signal(SIGUSR1, sig_handler) == SIG_ERR)
		printf("\nNo llegó SIGUSR1\n");
	if (signal(SIGUSR2, sig_handler) == SIG_ERR)
		printf("\nNo llegó SIGUSR2\n");
	while (1)
	{
		pause();
//		printf("\033[2K\r Segundos: %d", i++);
//		fflush(stdout);
	}
	printf("\n");
	return (0);
}
