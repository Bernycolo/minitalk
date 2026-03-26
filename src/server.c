/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:42 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/26 17:19:22 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

static char	*g_buffer;

void	print_msg(void)
{
	int	i;

	i = 0;
	while (g_buffer[i])
	{
		write (1, &g_buffer[i], 1);
		i++;
	}
	write (1, "\n", 1);
	ft_bzero(g_buffer, BUFFER_SIZE);
}

void	sig_handler(int sign)
{
	static unsigned char	byte;
	static int				bit;
	static int				j;

	if (sign == SIGINT)
	{
		write (1, "\nAdios!\n", 8);
		free (g_buffer);
		exit (EXIT_SUCCESS);
	}
	if (sign == SIGUSR1)
		byte |= (1 << (7 - bit));
	bit++;
	if (bit == 8)
	{
		j = ft_strlen(g_buffer);
		if (j < BUFFER_SIZE - 2)
			g_buffer[j] = byte;
		if (byte == '\0')
			print_msg();
		bit = 0;
		byte = 0;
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
	printf("	********	MiniTalk by bconejo-	********\n");
	printf("		El PID del server es: %d\n", getpid());
	g_buffer = malloc(BUFFER_SIZE);
	ft_bzero(g_buffer, BUFFER_SIZE);
	if (sigaction(SIGUSR1, &act, NULL) == -1)
		printf("\nNo llegó SIGUSR1\n");
	if (sigaction(SIGUSR2, &act, NULL) == -1)
		printf("\nNo llegó SIGUSR2\n");
	sigaction(SIGINT, &act, NULL);
	while (1)
		pause();
	printf("\n");
	return (0);
}
