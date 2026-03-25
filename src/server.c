/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:42 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/25 18:45:03 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>	// signal, sigemptyset, sigaddset, sigaction, kill
#include <stdlib.h>	// malloc, free, exit
#include <unistd.h>	// getpid, pause, sleep, usleep, write, 
#include <stdio.h>
#include "../includes/libft/libft.h"

#define BUFFER_SIZE 16384

static char	*buffer;

static void	print_msg(void)
{
	int	i;

	i = 0;
	while (buffer[i])
	{
		write (1, &buffer[i], 1);
		i++;
	}
	write (1, "\n", 1);
	ft_bzero(buffer, BUFFER_SIZE);
}

static void	sig_handler(int sign)
{
	static unsigned char	result;
	static int				i;
	static int				j;

	if (sign == SIGUSR1)
		result |= (1 << (7 - i));
	i++;
	if (i == 8)
	{
		j = 0;
		while (buffer[j] && j < BUFFER_SIZE - 2)
			j++;
		if (j < BUFFER_SIZE - 2)
			buffer[j] = result;
		if (result == '\0')
			print_msg();
		i = 0;
		result = 0;
	}
}

int	main(void)
{
	struct sigaction	act;
	sigset_t			sigset;

	sigemptyset(&sigset);
	sigaddset(&sigset, SIGUSR1);
	sigaddset(&sigset, SIGUSR2);
	act.sa_handler = &sig_handler;
	act.sa_mask = sigset;
	act.sa_flags = 0;
	printf("El PID del server es: %d\n", getpid());
	buffer = malloc(BUFFER_SIZE);
	ft_bzero(buffer, BUFFER_SIZE);
	if (sigaction(SIGUSR1, &act, NULL) == -1)
		printf("\nNo llegó SIGUSR1\n");
	if (sigaction(SIGUSR2, &act, NULL) == -1)
		printf("\nNo llegó SIGUSR2\n");
	while (1)
		pause();
	printf("\n");
	return (0);
}
