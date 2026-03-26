/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 17:10:39 by bconejo-          #+#    #+#             */
/*   Updated: 2026/03/26 17:17:38 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <stdlib.h>		// For malloc, free, exit
# include <unistd.h>		// For getpid, pause, sleep, usleep, write, 
# include <signal.h>		// For signal, sigemptyset, sigaddset,
							// sigaction, kill
# include "libft/libft.h"
# include <stdio.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 16384
# endif

# ifndef TIME
#  define TIME 10
# endif

//				Client
void	build_char(unsigned char c, int pid);
void	send_msg(char *str, int pid);
int		validate_pid(int pid);

//				Server
void	print_msg(void);
void	sig_handler(int sign);

#endif