/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:42 by bconejo-          #+#    #+#             */
/*   Updated: 2026/04/20 11:36:28 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

void	handler_byte(unsigned char *byte, int *bit, int *j,
	unsigned char *buffer)
{
	if (!buffer[0])
		*j = 0;
	if ((*j < BUFFER_SIZE - 2) && *byte)
		buffer[(*j)++] = *byte;
	if (!*byte)
	{
		ft_printf("%s\n", buffer);
		ft_bzero(buffer, BUFFER_SIZE);
		*j = 0;
	}
	*bit = 0;
	*byte = 0;
}

void	sig_handler(int sign, siginfo_t *info, void *context)
{
	static unsigned char	byte;
	static int				bit;
	static int				j;
	static unsigned char	buffer[BUFFER_SIZE];

	(void)context;
	if (sign == SIGINT || sign == SIGTERM)
	{
		write (1, "\nGoodbye!\n", 10);
		exit (EXIT_SUCCESS);
	}
	if (sign == SIGUSR1)
		byte |= (1 << (7 - bit));
	kill(info->si_pid, SIGUSR1);
	bit++;
	if (bit == 8)
		handler_byte(&byte, &bit, &j, buffer);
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
	act.sa_sigaction = sig_handler;
	act.sa_mask = sigset;
	act.sa_flags = SA_SIGINFO;
	if ((sigaction(SIGUSR1, &act, NULL) == -1)
		|| (sigaction(SIGUSR2, &act, NULL) == -1)
		|| (sigaction(SIGINT, &act, NULL) == -1)
		|| (sigaction(SIGTERM, &act, NULL) == -1))
		return (-1);
	return (0);
}

int	main(void)
{
	ft_printf("\033[2J\033[H");
	ft_printf("	*************************************************\n");
	ft_printf("	*		MiniTalk by bconejo-		*\n");
	ft_printf("	*************************************************\n");
	ft_printf("			 Server PID is: %d\n\n", getpid());
	if (init_signals() == -1)
	{
		ft_printf("Error in the initialization of signal communication!\n");
		exit (EXIT_FAILURE);
	}
	while (1)
		pause();
	return (EXIT_SUCCESS);
}
