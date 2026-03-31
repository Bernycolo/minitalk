/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:35 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/31 16:16:01 by bconejo-         ###   ########.fr       */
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
		if ((c >> (7 - i)) & 1)
		{
			if (kill(pid, SIGUSR1))
			{
				ft_printf ("Error: No se pudo enviar SIGUSR1\n");
				exit (EXIT_FAILURE);
			}
		}
		else
		{
			if (kill(pid, SIGUSR2))
			{
				ft_printf ("Error: No se pudo enviar SIGUSR2\n");
				exit (EXIT_FAILURE);
			}
		}
		usleep(TIME);
		i++;
	}
}

void	send_msg(char *str, int pid)
{
	int	i;

	i = 0;
	while (str[i])
	{
		g_ack = 0;
		send_char((unsigned char) str[i], pid);
		while (!g_ack)
			usleep(TIME);
		i++;
	}
	g_ack = 0;
	send_char('\0', pid);
	while (!g_ack)
		usleep(TIME);
	return ;
}

int	validate_pid(int pid)
{
	if (pid > 0)
	{
		if (kill(pid, 0))
		{
			ft_printf ("PID no encontrado");
			ft_printf (", el servidor no se está ejecutando o PID erróneo\n");
			exit (EXIT_FAILURE);
		}
		return (1);
	}
	else
	{
		ft_printf ("PID Inválido!\n");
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
		ft_printf ("Número de argumentos inválido!\n");
		ft_printf("client PID <texto>\n");
		exit (EXIT_FAILURE);
	}
	exit (EXIT_SUCCESS);
}
