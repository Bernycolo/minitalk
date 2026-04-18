/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:35 by bconejo-          #+#    #+#             */
/*   Updated: 2026/04/18 19:39:37 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minitalk.h"

static volatile sig_atomic_t	g_ack;

void	ack_handler(int sig)
{
	(void)sig;
	g_ack = 1;
}

void	send_char(unsigned char c, int pid)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		g_ack = 0;
		if ((c >> (7 - i)) & 1)
		{
			if (kill(pid, SIGUSR1))
				exit (ft_printf ("Error: Could not send SIGUSR1\n"));
		}
		else if (kill(pid, SIGUSR2))
			exit (ft_printf ("Error: Could not send SIGUSR2\n"));
		while (!g_ack)
			usleep(TIME);
		i++;
	}
	return ;
}

void	send_msg(char *str, int pid)
{
	int	i;

	i = 0;
	while (str[i])
	{
		send_char((unsigned char) str[i], pid);
		i++;
	}
	g_ack = 0;
	send_char('\0', pid);
	return ;
}

int	validate_pid(int pid)
{
	if (pid > 0)
	{
		if (kill(pid, 0))
		{
			ft_printf ("PID not found, server is not running"
				" or invalid PID.\n");
			exit (EXIT_FAILURE);
		}
		return (1);
	}
	else
	{
		ft_printf ("Invalid PID!\n");
		exit (EXIT_FAILURE);
	}
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	int					pid;

	if (argc == 3)
	{
		pid = ft_atoi(argv[1]);
		sa.sa_handler = ack_handler;
		sigemptyset(&sa.sa_mask);
		sigaddset(&sa.sa_mask, SIGUSR1);
		sa.sa_flags = 0;
		sigaction(SIGUSR1, &sa, NULL);
		if (validate_pid(pid))
			send_msg(argv[2], pid);
	}
	else
	{
		ft_printf ("Invalid number of arguments!\n");
		ft_printf("Usage: ./client PID <text>\n");
		exit (EXIT_FAILURE);
	}
	exit (EXIT_SUCCESS);
}
