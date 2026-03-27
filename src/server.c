/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:42 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/27 17:40:51 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

static char	*g_buffer;

int	print_msg(void)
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
	return (0);
}

void	sig_handler(int sign)
{
	static unsigned char	byte;
	static int				bit;
	static int				j;

	if (sign == SIGINT || sign == SIGTERM)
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
		if (!g_buffer[0])
			j = 0;
		if ((j < BUFFER_SIZE - 2) && byte)
			g_buffer[j++] = byte;
		if (!byte)
			j = print_msg();
		bit = 0;
		byte = 0;
	}
}

int	init_signals(void)
{
	struct sigaction	act;
	sigset_t			sigset;

	sigemptyset(&sigset);
	sigaddset(&sigset, SIGUSR1);
	sigaddset(&sigset, SIGUSR2);
	sigaddset(&sigset, SIGINT);
	sigaddset(&sigset, SIGTERM);
	act.sa_handler = &sig_handler;
	act.sa_mask = sigset;
	if ((sigaction(SIGUSR1, &act, NULL) == -1)
		|| (sigaction(SIGUSR2, &act, NULL) == -1)
		|| (sigaction(SIGINT, &act, NULL) == -1)
		|| (sigaction(SIGTERM, &act, NULL) == -1))
		return (-1);
	return (0);
}

int	main(void)
{
	ft_printf("	********	MiniTalk by bconejo-	********\n");
	ft_printf("		El PID del server es: %d\n", getpid());
	if (init_signals() == -1)
	{
		ft_printf("Error en la comunicación de señales!");
		exit (EXIT_FAILURE);
	}
	g_buffer = malloc(BUFFER_SIZE);
	if (!g_buffer)
		exit (EXIT_FAILURE);
	ft_bzero(g_buffer, BUFFER_SIZE);
	while (1)
		pause();
	return (0);
}
