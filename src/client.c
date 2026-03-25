/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:51:35 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/25 18:45:24 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../includes/libft/libft.h"

#define TIME 50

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
				printf ("No se pudo enviar SIGUSR1\n");
				exit (EXIT_FAILURE);
			}
		}
		else
		{
			if (kill(pid, SIGUSR2))
			{
				printf ("No se pudo enviar SIGUSR2\n");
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
		send_char((unsigned char) str[i++], pid);
	send_char('\0', pid);
}

static int	validate_pid(int pid)
{
	if (pid > 0)
	{
		if (kill(pid, 0))
		{
			printf ("PID no encontrado!\n");
			exit (EXIT_FAILURE);
		}
		return (1);
	}
	else
	{
		printf ("PID Inválido!\n");
		exit (EXIT_FAILURE);
	}
}

int	main(int argc, char **argv)
{
	int	pid;

	if (argc == 3)
	{
		pid = ft_atoi(argv[1]);
		if (validate_pid(pid))
			send_msg(argv[2], pid);
	}
	else
	{
		printf ("Números de argumentos inválido!\n");
		exit (EXIT_FAILURE);
	}
	exit (EXIT_SUCCESS);
}
